#ifndef STDFUNCPROFILER_H
#define STDFUNCPROFILER_H

#include "StdHashString.h"

class TTimerManager;

class TFunctionProfiler
{
	class TEntry
	{
	public:
		char m_name[48];
		int m_count;
		unsigned int m_mark;
		float m_ms;
		float m_high;
		int m_frame;
		int m_frameCount;
		float m_frameMs;
	};

	bool m_active;
	bool m_frozen;
	unsigned int m_beginMs;
	unsigned int m_lastID;
	float m_totalTime;
	int m_frameStack;
	float m_totalFrameTime;
	THashString<int, 101> m_entryIDHash;
	TEntry m_entries[1];
	int m_curFrame;
	int m_maxTimedFrames;
	int m_nextEntry;
	float m_cpuClocksPerMillisecondRcp;
	const TTimerManager* m_pTimerMgr;
public:
	TFunctionProfiler(); void Start(int);
};

class TFunctionProfilers
{
	TFunctionProfiler* m_pScriptFuncProfiler;
	TFunctionProfiler* m_pGenericProfiler;
public:
	TFunctionProfilers(const TTimerManager*);
	~TFunctionProfilers();
	void AdvanceFrame();
};

#endif
