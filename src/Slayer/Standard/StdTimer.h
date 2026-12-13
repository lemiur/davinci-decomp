#ifndef STDTIMER_H
#define STDTIMER_H

#include "StdDynArray.h"

enum ETimerGroup
{
	TIMERCAT_UNCATEGORIZED,
	TIMERCAT_SYSTEM,
	TIMERCAT_RENDERING,
	TIMERCAT_CHARACTER,
	TIMERCAT_SCRIPT,
	TIMERCAT_GAMEPLAY,
	TIMERCAT_FX,
	TIMERCAT_ANIMENGINE,
	TIMERCAT_DEBUG,
	TIMERCAT_INIT,
	TIMERCAT_COUNT
};

class TTimerInfo
{
public:
	TTimerInfo() : time(0), aveTime(0), peakTime(0), peakFallOff(0), displayTime(0), count(0) {}

	float time;
	float aveTime;
	float peakTime;
	float peakFallOff;
	float displayTime;
	int count;
	void Reset();
	void Accumulate(TTimerInfo& other, bool accumCounter);
};

class TTimer
{
public:
	TTimer* pChild;
	TTimer* pSibling;
	unsigned int hash;
	ETimerGroup group;
	bool enabled;
	unsigned char depth;
	char desc[64];
	int allocCount;
	int freeCount;
	int loadByteCount;
	int loadCallCount;
	TTimerInfo results;
	TTimerInfo ownedInfo;
	void Clear();
	void Update();
	~TTimer();
	TTimer();
};

class TTimerManager
{
public:
	TTimer root;
	TTimer dGroup[TIMERCAT_COUNT];
	TTimer dDefaultChild[TIMERCAT_COUNT];
	unsigned int timerStart;
	bool enabled;
	bool groupLocked;
	TArray<TTimer*> dAllocatedList;
	ETimerGroup currentGroup;
	TTimer* pCurrent;
	TArray<TTimer*> dStack;
	TArray<ETimerGroup> dGroupStack;
	TArray<const char*> dStack_File;
	TArray<int> dStack_Line;
	TTimer* pProfileTimer;
	bool isProfiling;
	bool trackLoadStats;
	unsigned long timerMark;
	unsigned long suspend;
	float cpuClocksPerSecond;
	float cpuClocksPerMillisecond;
	float cpuClocksPerMillisecondRcp;
	TTimer* FindTimer(const char* pName);
	void SetClockRate(int rate)
	{
		cpuClocksPerMillisecond = rate / 1000;
		cpuClocksPerSecond = rate;
		cpuClocksPerMillisecondRcp = 1.0f / cpuClocksPerMillisecond;
	}

	void ActivateTimer(TTimer* pTimer, bool incCounter);
	unsigned long GetClocks();
	void StopProfiling() { if (isProfiling) isProfiling = false; }
	float ConvertDeltaClocksToSec(unsigned int endTime, unsigned int startTime);
	float ConvertClocksToSec(unsigned int clocks);
	float GetClocksDeltaAndConvertMs(unsigned int clocksStart);
	float ConvertClocksToMs(unsigned int clocks);
	bool SetProfileTimerName(const char* pName);
	void Clear();
	void Update();
	void DisableGroup(ETimerGroup group);
	static TTimer* CacheTimer(ETimerGroup, const char*);
	static const char* CategoryEnumName(ETimerGroup group);
	~TTimerManager();
	TTimerManager();
};

#endif
