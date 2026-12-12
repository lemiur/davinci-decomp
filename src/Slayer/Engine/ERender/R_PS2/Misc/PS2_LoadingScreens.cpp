#include "ps2Interrupt.h"
#include "PS2GlobalVSync.h"
#include "EngineMain.h"
#include "StdGlobalSubtitleRenderer.h"

int gLoadingScreenVsyncID = -1;
volatile int g_LoadingScnThreadID; // volatile: also read by the vertical blank callback
#include "LoadingScreens_Interface.h"
#include "RenderInterface.h"
#include "ps2_immediaterender.h"
#include "GameAPIScene.h"
#include "StdMoviePS2.h"
#include "StdTimer.h"

unsigned int g_ulTime;
float g_rTotal;

TLoadingProcess* GetLoadingProcess(TIF_Render_Implement* render);


















































// UNWRITTEN: unsigned char TIF_Render_Implement::Movie_SetLoadingScreenMovieCallback(bool (*InputCallBack)())
// {


// }





int LoadingScnVsyncHandler()
{

	TThreadManager::WakeupOurThread(g_LoadingScnThreadID, 1);

	return g_LoadingScnThreadID == -1 ? -1 : 0;
}



void ThreadMainLoop(void*) // NONMATCHING: needs TIF_Render_Implement::m_pLoading in StdMoviePS2.h and ExitThread in kernel.h
{

	while (true)
	{

		TPS2Interrupt::m_Flags |= 1;




		if (IStandard->base.pIF->pRes->IsLoadComplete())
			break;

		bool fContinue = false;




		g_HardwareDevice.LoadingScnPresent(false);

		if (GetLoadingProcess(pRender))
		{
			if (!GetLoadingProcess(pRender)->m_fDelete)
			{

				float rDelta = IStandard->base.pIF->pTimer->GetClocksDeltaAndConvertMs(g_ulTime) / 1000.0f;
				g_ulTime = IStandard->base.pIF->pTimer->GetClocks();
				g_rTotal += rDelta;


				gI->pRender->Buffer_FrameBegin(false);
				fContinue = GetLoadingProcess(pRender)->Render(pRender, g_rTotal, rDelta);
				TIMMRenderManager::m_numImmVertsCount = 0;
				gI->pRender->Buffer_FrameEnd(0, false);
			}


			if (!fContinue)
			{
				GetLoadingProcess(pRender)->m_fDelete = true;
				break;
			}
		}

		TPS2Interrupt::m_Flags &= ~1;
		TThreadManager::SleepOurThread(g_LoadingScnThreadID, 0);
	}

	TPS2Interrupt::m_Flags &= ~1;
	ExitThread();
}


void ShutDownLoadingScreenThread()
{

	if (gLoadingScreenVsyncID != -1)
	{
		PS2VSyncMgr::RemoveCallback(gLoadingScreenVsyncID);
		gLoadingScreenVsyncID = -1;
	}


	if (g_LoadingScnThreadID != -1)
	{
		TerminateThread(g_LoadingScnThreadID);
		DeleteThread(g_LoadingScnThreadID);
		g_LoadingScnThreadID = -1;
	}
}



















































































// UNWRITTEN: unsigned char TIF_Render_Implement::LoadingSequenceInProgress()
// {

// }

// UNWRITTEN: void TIF_Render_Implement::LoadingSequenceCriticalMemory()
// {


// }

// UNWRITTEN: void TIF_Render_Implement::LoadingSequenceEnd()
// {




















// }












































































































































































































bool SubtitleCallback(int frame)
{
	gI->pSubtitleRenderer->Update(frame);
	return true;
}



// UNWRITTEN: void TIF_Render_Implement::LoadingSequenceBegin(const TString& strLoadParams)
// {
//   int lType;
//   TString strParams;
//   TArray dstrArgs;
//   float soundVolume;
//   char* pScan;
//   char* pNextMovie;
//   int i;
//   char* pBuffer;
//   TString movie;
//   TFileName fn;
//   TMovieCallbacks callbacks;




































































































































// }








// UNWRITTEN: void TIF_Render_Implement::PlayLicenseMovie(bool (*controlCallback)())
// {
//   char* licenseMovie[7];
//   TMovieCallbacks callbacks;
//   int i;


























// }













// UNWRITTEN: void TIF_Render_Implement::PlayAttractMovie(bool (*)()) { }
