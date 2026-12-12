#include "StdTimer.h"
#include "StdFile.h"
#include "stdMemory.h"

void StrCpy(char*, const char*);
template<class Array> void ClearAndDelete(Array& list);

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





TTimer::TTimer() // NONMATCHING: description literal relocation and reset scheduling differ
{
	pChild = pSibling = 0;
	StrCpy(desc, "?");
	results.Reset();
	allocCount = freeCount = 0;
	loadByteCount = loadCallCount = 0;
	ownedInfo.Reset();
	enabled = true;
	group = TIMER_UNCAT;
	depth = 0;
}



















TTimer::~TTimer()
{
}

void TTimer::Update() // NONMATCHING: recursive timer traversal inlines extra levels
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

void TTimer::Clear() // NONMATCHING: recursive clear inlines extra levels
{
	ownedInfo.Reset();

	for (TTimer* pScan = pChild; pScan; pScan = pScan->pSibling)
		pScan->Clear();
}














































TTimerManager::TTimerManager() // NONMATCHING: timer group initialization and literal references differ
{
	trackLoadStats = true;
	currentGroup = TIMER_UNCAT;
	pCurrent = &dDefaultChild[currentGroup];
	timerMark = 0;
	suspend = 0;
	groupLocked = false;

	StrCpy(root.desc, "ROOT");

	for (int i = 0; i < TIMER_GROUP_COUNT; i++)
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

TTimerManager::~TTimerManager() // NONMATCHING: needs ClearAndDelete and array destruction in StdDynArray.h
{
	s_pManager = 0;
	ClearAndDelete(dAllocatedList);
}

const char* TTimerManager::CategoryEnumName(ETimerGroup group) // NONMATCHING: needs TString temporary for pAbort in StdString.h
{
	switch (group)
	{
	case TIMER_UNCAT:
		return "Uncat";
	case TIMER_SYSTEM:
		return "System";
	case TIMER_GAMEPLAY:
		return "Gameplay";
	case TIMER_RENDERING:
		return "Rendering";
	case TIMER_CHARACTER:
		return "Character";
	case TIMER_FX:
		return "FX";
	case TIMER_SCRIPT:
		return "Script";
	case TIMER_DEBUG:
		return "Debug";
	case TIMER_INIT:
		return "Init";
	case TIMER_ANIMENGINE:
		return "AnimEngine";

	default:
		IStandard->base.pAbort("Name not defined!!!");
		return "";
	}
}











































































































































































TTimer* TTimerManager::CacheTimer(ETimerGroup, const char*) { return 0; }


void TTimerManager::DisableGroup(ETimerGroup group)
{
	dGroup[group].enabled = false;
}





















static unsigned int TimerHash(const char* text)
{
	unsigned int hash = 0;
	while (*text)
	{
		char c = *text++;
		if (c >= 'A' && c <= 'Z')
			c += 'a' - 'A';
		hash = ((hash << 5) + c) % 101;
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
















































void TTimerManager::Update() // NONMATCHING: ActivateTimer and recursive Update inline too deeply
{
	ActivateTimer(pCurrent, true);
	root.Update();
}

void TTimerManager::Clear() // NONMATCHING: root.Clear inlines instead of a tail call
{
	root.Clear();
}

bool TTimerManager::SetProfileTimerName(const char* pName) // NONMATCHING: timer lookup and profiling branch differ
{
	TTimer* pTimer = FindTimer(pName);
	if (pProfileTimer == pTimer)
		return pProfileTimer != 0;

	pProfileTimer = pTimer;
	if (isProfiling)
		isProfiling = false;

	return pProfileTimer != 0;
}

float TTimerManager::ConvertClocksToMs(unsigned int clocks)
{
	return clocks / cpuClocksPerMillisecond;
}

static inline unsigned int ReadCount() // MATCH-PENDING: R18, EE Count register helper needs config/rules.tsv evidence
{
	unsigned int clocks;
	asm { mfc0 clocks, $9 }
	return clocks;
}






float TTimerManager::GetClocksDeltaAndConvertMs(unsigned int clocksStart) // NONMATCHING: Count subtraction and conversion scheduling differ
{
	unsigned long clocksDelta = (unsigned long)ReadCount() - clocksStart;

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

unsigned long TTimerManager::GetClocks() // MATCH-PENDING: R18, ReadCount needs config/rules.tsv evidence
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
