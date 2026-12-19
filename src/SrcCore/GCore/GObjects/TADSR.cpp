#include "TADSR.h"

















TADSR::TADSR()
{
	m_totalDuration = m_attackTime = m_decayTime = m_releaseTime = 0;

	m_sustainLevel = 1.0f;
	m_sustainTime = 0;
	m_attackSmooth = 0;
	m_decaySmooth = 0;
	m_releaseSmooth = 0;
	m_curLevel = 0;
	m_levelAtRelease = 0;
	m_totalElapsed = 0;
	m_state = 5;
	m_loop = false;
	m_minLoopPause = 0;
	m_maxLoopPause = 0;
	m_pauseCount = 0;
	m_hasBeenTriggered = false;
	m_hasBeenUnTriggered = false;
}
