#ifndef MANAGER_TIME_H
#define MANAGER_TIME_H

#include "Manager_Base.h"

class TManager_Time : public TManager_Base
{
public:
	TManager_Time(TGameStatus* pStatus);
	virtual ~TManager_Time();
	virtual void Frame_Enter(float& elapsed);
	virtual void Frame_PostRender();
	virtual void Frame_Tick(float elapsed);
	void ScaleTime(float scale, int rampUpTicks, int holdTicks, int rampDownTicks);
	void ClearTimedTimeScale();
	void Advance_GameElapsed(float t);
	void ResetTimeScale();
	float QueryModifyTimescale();
	float GetTrueElapsed() const { return trueElapsedTime; }

	float GetModifiedElapsed() const { return modifiedElapsedTime; }
	void TimeScaleSetOneTick(float scale)
	{
		m_bOneTickSet = true;
		m_fOneTickScale = scale;
	}

	void TimeScalePush(int ticks, float scale)
	{
		if (m_timeToPop > 0.0f)
			ClearTimedTimeScale();
		isTimeModified = true;
		m_dScales.Add(m_scaleDynamicTarget);
		m_scaleDynamicTarget = scale;
		m_scaleDynamicTicks = ticks;
		if (!ticks)
			m_scaleDynamicCur = scale;
	}

	void TimeScalePop(int ticks)
	{
		if (isTimeModified)
		{
			m_scaleDynamicTarget = m_dScales.Pop();
			if (ticks)
			{
				m_scaleDynamicTicks = ticks;
				if (m_scaleDynamicCur == 0.0f)
					m_scaleDynamicCur = 0.1f;
			}
			else
			{
				m_scaleDynamicTicks = 0;
				m_scaleDynamicCur = m_scaleDynamicTarget;
			}
			if (!m_dScales.Length())
				isTimeModified = false;
		}
		else
		{
			isTimeModified = false;
			m_scaleDynamicCur = m_scaleDynamicTarget = 1.0f;
			m_scaleDynamicTicks = 0;
		}
	}

	bool inTimeFreezeMode;
	float totalElapsedGameTime;
	float totalElapsedGameTimeWithPause;
	bool isTimeModified;
	float trueElapsedTime;
	float modifiedElapsedTime;
	float m_timeToPop;
	int m_lastInterpTicks;
	float m_scaleDynamicCur;
	float m_scaleDynamicTarget;
	int m_scaleDynamicTicks;
	TArray<float> m_dScales;
	bool m_stopwatchRunning;
	unsigned int m_stopwatchStart;
	float m_stopwatchLast;
	bool m_bOneTickSet;
	float m_fOneTickScale;
	float m_timeScale;
	int m_rampUpTicks;
	int m_rampDownTicks;
	int m_holdTicks;
	float m_targetTimeScale;
};

#endif
