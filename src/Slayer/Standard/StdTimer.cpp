#include "StdTimer.h"
#include "StdFile.h"
#include "stdMemory.h"
// flags: -inline deferred,auto,level=8,bottomup
#include "StdString.h"
// Update and Clear call the recursive timer traversals out of line.

static TTimerManager* s_pManager;
static const int EE_CLOCK_RATE = 294912000;



















































































void TTimerInfo::Accumulate(TTimerInfo& other, bool accumCounter)
{
	time += other.time;
	if (accumCounter) count += other.count;
}

void TTimerInfo::Reset()
{
	time = 0;
	count = 0;
}





TTimer::TTimer()
{
	pChild = pSibling = 0;
	StrCpy(desc, "?");
	results.Reset();
	allocCount = freeCount = 0;
	loadByteCount = loadCallCount = 0;
	ownedInfo.Reset();
	enabled = true;
	group = TIMERCAT_UNCATEGORIZED;
	depth = 0;
}



















TTimer::~TTimer()
{
}

void TTimer::Update()
{
	results.Reset();

	if (!enabled)
	{
		ownedInfo.Reset();
		return;
	}

	TTimer* pScan = pChild;
	while (pScan)
	{
		pScan->Update();
		results.Accumulate(pScan->results, false);
		pScan = pScan->pSibling;
	}

	results.Accumulate(ownedInfo, true);
	results.aveTime = 0.95f * results.aveTime + 0.05f * results.time;
}

void TTimer::Clear()
{
	ownedInfo.Reset();

	for (TTimer* pScan = pChild; pScan; pScan = pScan->pSibling)
		pScan->Clear();
}














































TTimerManager::TTimerManager()
{
	trackLoadStats = true;
	currentGroup = TIMERCAT_UNCATEGORIZED;
	pCurrent = &dDefaultChild[TIMERCAT_UNCATEGORIZED];
	timerMark = 0;
	suspend = 0;
	groupLocked = false;

	StrCpy(root.desc, "ROOT");

	for (int i = 0; i < TIMERCAT_COUNT; i++)
	{
		if (i)
			dGroup[i - 1].pSibling = &dGroup[i];
		else
			root.pChild = &dGroup[i];

		dGroup[i].depth = 1;
		StrCpy(dGroup[i].desc, CategoryEnumName((ETimerGroup)i));
		dGroup[i].pChild = &dDefaultChild[i];
		dGroup[i].group = (ETimerGroup)i;
		StrCpy(dDefaultChild[i].desc, "[Uncategorized]");
	}

	isProfiling = false;
	pProfileTimer = 0;

	SetClockRate(EE_CLOCK_RATE);
	s_pManager = this;




}

TTimerManager::~TTimerManager()
{
	s_pManager = 0;
	ClearAndDelete(dAllocatedList);
}

const char* TTimerManager::CategoryEnumName(ETimerGroup group)
{
	switch (group)
	{
	case TIMERCAT_UNCATEGORIZED:
		return "Uncat";
	case TIMERCAT_SYSTEM:
		return "System";
	case TIMERCAT_GAMEPLAY:
		return "Gameplay";
	case TIMERCAT_RENDERING:
		return "Rendering";
	case TIMERCAT_CHARACTER:
		return "Character";
	case TIMERCAT_FX:
		return "FX";
	case TIMERCAT_SCRIPT:
		return "Script";
	case TIMERCAT_DEBUG:
		return "Debug";
	case TIMERCAT_INIT:
		return "Init";
	case TIMERCAT_ANIMENGINE:
		return "AnimEngine";

	default:
		IStandard->base.pAbort(*TString("Name not defined!!!"));
		return "";
	}
}











































































































































































TTimer* TTimerManager::CacheTimer(ETimerGroup, const char*) { return 0; }


void TTimerManager::DisableGroup(ETimerGroup group)
{
	dGroup[group].enabled = false;
}

















static inline int TimerLower(int c)
{
	if (c < 'A' || c > 'Z') return c;
	return c + ('a' - 'A');
}
static unsigned int TimerHash(const char* text)
{
	unsigned int hash = 0;
	for (int c; (c = *text) != 0; ++text)
	{
		hash = ((hash << 5) + (unsigned char)c) % 101;
		hash = ((hash << 5) + (unsigned char)c) % 101;
	}
	return hash;
}


inline TTimer* TTimerManager::FindTimer(const char* pName)
{
	TTimer* pScan = dGroup[currentGroup].pChild;
	TTimer* pPrevious = 0;
	unsigned int hash = TimerHash(pName);
	while (pScan)
	{
		if (pScan->hash == hash && !StrCmp(pScan->desc, pName))
		{
			if (pPrevious)
			{
				pPrevious->pSibling = pScan->pSibling;
				pScan->pSibling = dGroup[currentGroup].pChild;
				dGroup[currentGroup].pChild = pScan;
			}
			return pScan;
		}
		pPrevious = pScan;
		pScan = pScan->pSibling;
	}
	return 0;
}
















































void TTimerManager::Update()
{
	ActivateTimer(pCurrent, true);
	root.Update();
}

void TTimerManager::Clear()
{
	root.Clear();
}

bool TTimerManager::SetProfileTimerName(const char* pName) // NONMATCHING: hash loop allocates the folded character separately from its input
{
	TTimer* pTimer = FindTimer(pName);
	if (pProfileTimer == pTimer)
		return pProfileTimer != 0;

	pProfileTimer = pTimer;
	if (isProfiling)
		StopProfiling();

	return pProfileTimer != 0;
}

float TTimerManager::ConvertClocksToMs(unsigned int clocks)
{
	return clocks / cpuClocksPerMillisecond;
}

static inline unsigned int ReadCount()
{
	unsigned int clocks;
	asm { mfc0 clocks, $9 }
	return clocks;
}






float TTimerManager::GetClocksDeltaAndConvertMs(unsigned int clocksStart) // NONMATCHING: Count subtraction and conversion scheduling differ
{
	unsigned long clocksDelta = GetClocks() - clocksStart;

	return ConvertClocksToMs(clocksDelta);
}


float TTimerManager::ConvertClocksToSec(unsigned int clocks)
{
	return clocks / cpuClocksPerSecond;
}














float TTimerManager::ConvertDeltaClocksToSec(unsigned int endTime, unsigned int startTime)
{
	return ConvertClocksToSec(endTime - startTime);
}

unsigned long TTimerManager::GetClocks()
{
	return ReadCount();
}
























































































void TTimerManager::ActivateTimer(TTimer* pTimer, bool incCounter) // NONMATCHING: clock delta and counter update scheduling differ
{
	if (trackLoadStats && pCurrent)
	{
		pCurrent->allocCount += *IStandard->base.m_memAllocForTimers;
		pCurrent->freeCount += *IStandard->base.m_memFreeForTimers;
		pCurrent->loadByteCount += *IStandard->base.m_memBytesLoaded;
		pCurrent->loadCallCount += *IStandard->base.m_memAtomsLoaded;
		*IStandard->base.m_memAllocForTimers = 0;
		*IStandard->base.m_memFreeForTimers = 0;
		*IStandard->base.m_memBytesLoaded = 0;
		*IStandard->base.m_memAtomsLoaded = 0;
	}



	unsigned long mark = GetClocks();
	if (timerMark)
	{
		unsigned int delt;
		if (suspend)
		{
			delt = suspend - timerMark;
			suspend = 0;
		}
		else
			delt = mark - timerMark;

		if (pCurrent)
			pCurrent->ownedInfo.time += delt * cpuClocksPerMillisecondRcp;
	}
	timerMark = mark;
	pCurrent = pTimer;

	if (incCounter)
	{
		pCurrent->ownedInfo.count++;
	}






















}
