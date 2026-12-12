#include "Manager_Time.h"
#include "GameExec.h"
#include "Manager_Object.h"






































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




// float TManager_Time::QueryModifyTimescale() // NONMATCHING: needs TEInterface::pDynamicParams in EGInterface.h
// {
// 	float timeScale = TGame::QueryTimeScale();

// 	if (IStandard->base.pIF->pDynamicParams->timeScale_fast < 1.0f) IStandard->base.pIF->pDynamicParams->timeScale_fast = 1.0f;
// 	if (IStandard->base.pIF->pDynamicParams->timeScale_fast > 10.0f) IStandard->base.pIF->pDynamicParams->timeScale_fast = 10.0f;

// 	if (IStandard->base.pIF->pDynamicParams->timeScale_slow < 0.0f) IStandard->base.pIF->pDynamicParams->timeScale_slow = 0.0f;
// 	if (IStandard->base.pIF->pDynamicParams->timeScale_slow > 1.0f) IStandard->base.pIF->pDynamicParams->timeScale_slow = 1.0f;











// 	return timeScale;
// }














void TManager_Time::ResetTimeScale()
{
	m_rampDownTicks = 0;
	m_holdTicks = 0;
	m_rampDownTicks = 0; // QUIRK: Clears ramp-down twice, leaving ramp-up unchanged.
}

// UNWRITTEN: void TManager_Time::Frame_Enter(float& elapsed)
// {
//   float timeScale;
//   float accumulatedElapse;
//   float remainingElapse;
//   float tToTick;
//   float scaleRcp;
//   float t;
//   unsigned char bFirstFrame;



















































































































































































// }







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

// void TManager_Time::Frame_PostRender() // NONMATCHING: needs TEInterface::pTimer and pEngine in EGInterface.h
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
