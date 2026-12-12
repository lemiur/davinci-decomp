#include "Manager_Time.h"
#include "GameExec.h"
#include "Manager_Object.h"
#include "EGInterface.h"
#include "StdGlobalParams.h"
#include "StdTimer.h"
#include "GameAPI.h"
#include "EngineMain.h"
#include "Standard.h"
































TManager_Time::TManager_Time(TGameStatus* pStatus)
	: TManager_Base(pStatus)
{
	inTimeFreezeMode = false;

	trueElapsedTime = 0.0f;
	modifiedElapsedTime = 0.0f;
	totalElapsedGameTimeWithPause = totalElapsedGameTime = 0.0f;

	m_stopwatchRunning = false;
	m_stopwatchStart = 0;
	m_stopwatchLast = 0.0f;

	m_scaleDynamicCur = m_scaleDynamicTarget = 1.0f;
	m_scaleDynamicTicks = 0;

	isTimeModified = false;
	m_bOneTickSet = false;

	m_timeScale = 1.0f;
	m_targetTimeScale = 1.0f;
	m_rampUpTicks = 0;
	m_rampDownTicks = 0;
	m_holdTicks = 0;
}
TManager_Time::~TManager_Time()
{
}




float TManager_Time::QueryModifyTimescale()
{
	float timeScale = TGame::QueryTimeScale();

	if (IStandard->base.pIF->pDynamicParams->timeScale_fast < 1.0f) IStandard->base.pIF->pDynamicParams->timeScale_fast = 1.0f;
	if (IStandard->base.pIF->pDynamicParams->timeScale_fast > 10.0f) IStandard->base.pIF->pDynamicParams->timeScale_fast = 10.0f;

	if (IStandard->base.pIF->pDynamicParams->timeScale_slow < 0.0f) IStandard->base.pIF->pDynamicParams->timeScale_slow = 0.0f;
	if (IStandard->base.pIF->pDynamicParams->timeScale_slow > 1.0f) IStandard->base.pIF->pDynamicParams->timeScale_slow = 1.0f;











	return timeScale;
}














void TManager_Time::ResetTimeScale()
{
	m_rampDownTicks = 0;
	m_holdTicks = 0;
	m_rampDownTicks = 0; // QUIRK: Clears ramp-down twice, leaving ramp-up unchanged.
}

void TManager_Time::Frame_Enter(float& elapsed) // NONMATCHING: frame timing calculation is one instruction short
{
	totalElapsedGameTimeWithPause += elapsed;

	if (m_rampUpTicks > 0)
	{
		m_timeScale += (m_targetTimeScale - m_timeScale) / (float)m_rampUpTicks;
		--m_rampUpTicks;
	}
	else if (m_holdTicks > 0)
	{
		--m_holdTicks;
		m_timeScale = m_targetTimeScale;
	}
	else if (m_rampDownTicks > 0)
	{
		m_timeScale += (1.0f - m_timeScale) / (float)m_rampDownTicks;
		--m_rampDownTicks;
	}
	else
	{
		m_timeScale = 1.0f;
	}
	float timeScale = QueryModifyTimescale() * m_timeScale;

	if (elapsed > 0.5f)
		elapsed = 0.5f;
	if (elapsed < 0.0f)
		elapsed = 0.0f;



	trueElapsedTime = elapsed;





	if (m_bOneTickSet && !inTimeFreezeMode)
	{
		timeScale = m_fOneTickScale;
		m_bOneTickSet = false;

	}
	else if (isTimeModified || m_scaleDynamicTicks)
	{
		float accumulatedElapse = 0.0f;


		float remainingElapse = elapsed;

		if (m_timeToPop > 0.0f)
		{
			m_timeToPop -= elapsed;
			if (m_timeToPop <= 0.0f)
				ClearTimedTimeScale();
		}

		float tToTick = gGame->m_pManagerObject->QueryTimeToTickSynch();
		float scaleRcp = 1.0f;
		if (m_scaleDynamicCur != 0.0f)
			scaleRcp /= m_scaleDynamicCur;
		else
			scaleRcp = 1e38f;

		while (remainingElapse != 0.0f)
		{
			if (remainingElapse >= tToTick * scaleRcp)
			{
				accumulatedElapse += tToTick;
				remainingElapse -= tToTick * scaleRcp;
			}
			else
			{
				accumulatedElapse += remainingElapse * m_scaleDynamicCur;
				break;

			}

			if (m_scaleDynamicTicks)
			{


				float t = 1.0f / (float)m_scaleDynamicTicks;
				m_scaleDynamicCur = m_scaleDynamicCur * (1.0f - t) + m_scaleDynamicTarget * t;
			}
			else
			{
				m_scaleDynamicCur = m_scaleDynamicTarget;
			}

			if (m_scaleDynamicTicks > 0)
				--m_scaleDynamicTicks;

			if (!isTimeModified && !m_scaleDynamicTicks)
			{
				accumulatedElapse += remainingElapse;
				remainingElapse = 0.0f;
			}

			tToTick = TTickTime::m_tickTime;
		}

		elapsed = accumulatedElapse;
	}

	if (elapsed > 0.5f)
		elapsed = 0.5f;

	elapsed *= timeScale;



	float freezeElapsed = 0.0f;



	static bool bFirstFrame = true;
	if (bFirstFrame)
	{
		if (g_pGInterface->pStaticParams->startPaused)
			inTimeFreezeMode = true;
		bFirstFrame = false;
	}















































	if (inTimeFreezeMode)
	{





		elapsed = freezeElapsed;
		if (elapsed < 0.0f)
			elapsed = 0.0f;
	}




	totalElapsedGameTime += elapsed;
	modifiedElapsedTime = elapsed;
}







void TManager_Time::Advance_GameElapsed(float t) { }

void TManager_Time::ClearTimedTimeScale()
{
	TimeScalePop(m_lastInterpTicks);
	m_timeToPop = 0.0f;
}

void TManager_Time::ScaleTime(float scale, int rampUpTicks, int holdTicks, int rampDownTicks)
{
	m_targetTimeScale = scale;
	m_rampUpTicks = rampUpTicks;
	m_holdTicks = holdTicks;
	m_rampDownTicks = rampDownTicks;
}

void TManager_Time::Frame_Tick(float elapsed)
{
	float additional = GetTrueElapsed() - elapsed;
	if (additional > 0.0f)
		gGame->m_pManagerObject->AdditionalGameObjectTick(additional);
























}

// void TManager_Time::Frame_PostRender() // NONMATCHING: needs TRectangle definition in engine headers
// {
// 	if (m_stopwatchRunning || m_stopwatchLast != 0.0f)
// 	{








// 		float time = m_stopwatchRunning ? g_pGInterface->pTimer->GetClocksDeltaAndConvertMs(m_stopwatchStart) : m_stopwatchLast;


// 		TString display("Time : %8.2f", time * 0.001f);

// 		int displayWidth = (int)IStandard->base.pIF->pEngine->Draw_ASCIITextGetStringWidth(*display, 0.5f);
// 		int displayHeight = (int)IStandard->base.pIF->pEngine->Draw_TextGetHeight(0.5f);

// 		IStandard->base.pIF->pEngine->Draw_Rectangle(TRectangle(10, 10, displayWidth + 10, displayHeight + 10), true, TRGBA(1, 0, 0, 0), false);
// 		IStandard->base.pIF->pEngine->Draw_ASCIIText(15.0f, 15.0f, *display, TColor(255, 255, 255, 255), 0.5f, 0.5f, 0.0f);
// 	}
// }
