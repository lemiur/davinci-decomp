#ifndef STDTIMER_H
#define STDTIMER_H

#include "StdDynArray.h"

enum ETimerGroup
{
	TIMER_UNCAT,
	TIMER_SYSTEM,
	TIMER_RENDERING,
	TIMER_CHARACTER,
	TIMER_SCRIPT,
	TIMER_GAMEPLAY,
	TIMER_FX,
	TIMER_ANIMENGINE,
	TIMER_DEBUG,
	TIMER_INIT,
	TIMER_GROUP_COUNT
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
	TTimer dGroup[TIMER_GROUP_COUNT];
	TTimer dDefaultChild[TIMER_GROUP_COUNT];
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
	static unsigned long GetClocks();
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
