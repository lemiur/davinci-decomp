#ifndef TADSR_H
#define TADSR_H

#include "StdDynArray.h"

class IObject;

// TADSR -- An attack, decay, sustain and release envelope, as the screen shake uses.
class TADSR
{
public:
	TADSR();

	TArray<IObject*> m_dTriggerPassThroughs;
	TArray<IObject*> m_dUnTriggerPassThroughs;
	bool m_loop;
	float m_minLoopPause;
	float m_maxLoopPause;
	float m_attackTime;
	float m_decayTime;
	float m_sustainLevel;
	float m_releaseTime;
	float m_totalElapsed;
	unsigned int m_attackSmooth;
	unsigned int m_decaySmooth;
	unsigned int m_releaseSmooth;
	float m_sustainTime;
	bool m_hasBeenTriggered;
	bool m_hasBeenUnTriggered;
	float m_totalDuration;
	float m_pauseCount;
	unsigned char m_state;
	float m_curLevel;
	float m_levelAtRelease;
};

#endif
