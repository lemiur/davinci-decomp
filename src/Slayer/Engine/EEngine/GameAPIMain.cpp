// GameAPIMain.cpp -- platform services for the game
#include "GameAPIImplement.h"
#include "EngineMain.h"
#include "RenderInterface.h"
#include "EGlobalConsoleInterface.h"
#include "GameAPIScene.h"
#include "StdFile.h"
#include "stdMemory.h"































// TIF_EngineAPI_Implement::TIF_EngineAPI_Implement() : pSceneWorld(0) // NONMATCHING: needs TXMLPropertyArchiveHandler.h, particle implementation and platform descriptor declarations
// {
// 	blockBufferSwap = false;




// 	m_pTimerList = 0;



// 	gI->pTexture = new TTextureImplementation;


// 	TFileName texPropFilename;
// 	texPropFilename.SetPath("GameInfo");
// 	texPropFilename.SetFile("scene.tpr");






// 	gI->pParticleSynth = new TParticleSynthSlayerInterface;



// 	gI->pXMLPropertySystem = new TXMLPropertyArchiveHandler;

// 	validRenderState = false;

// 	cacheFlags = 0;

// 	swapTimer = 0;

// 	cameraMatrix.forward.Identity();
// 	cameraMatrix.inverse.Identity();

// 	contextViewInfo.fov = 1.57079637f;
// 	contextViewInfo.gamma = 1.0f;
// 	Context_ViewParams(contextViewInfo);

// 	screenCaptureIndex = -1;

// 	IStandard->base.pIF->saveContext.m_crashArea = TCrashArea(0);
// 	IStandard->base.pIF->saveContext.m_crashId = 0;
// 	IStandard->base.pIF->saveContext.m_pCrashData = 0;

// 	gI->pRes->SetSceneLoadCallback(ReadScriptArchiveInfo);

// 	g_dbgDesc_minCount = 0;
// 	g_dbgDesc_maxCount = 52;

// 	for (int i = 0; i < 26; ++i)
// 	{
// 		{

// 			TMaterialDescriptor& desc = m_materialDescriptor[i];

// 			TPlatformRenderData::GenerateDescriptor(desc, EMaterialType(i));
// 			m_materialHandle[i] = IStandard->base.pIF->pRender->InitializeDescriptor(desc);
// 			IStandard->base.pIF->pRender->ValidateDescriptor(static_cast<TMaterialDescriptor*>(m_materialHandle[i]), true);
// 		}

// 		{
// 			TMaterialDescriptor& desc = m_materialDescriptorBlendable[i];



// 			TPlatformRenderData::GenerateDescriptor(desc, EMaterialType(i + 26));




// 			desc.m_dPass[0].m_flags |= 0x10;
// 			m_materialHandleBlendable[i] = IStandard->base.pIF->pRender->InitializeDescriptor(desc);
// 			IStandard->base.pIF->pRender->ValidateDescriptor(static_cast<TMaterialDescriptor*>(m_materialHandleBlendable[i]), true);
// 		}
// 	}


// 	for (int i = 0; i < 26; ++i)
// 	{
// 		switch (i)
// 		{

// 		case 0:
// 		case 4:
// 		case 5:
// 		case 6:
// 		case 7:
// 		case 8:
// 		case 9:
// 		case 10:
// 		case 13:
// 		case 23:
// 			m_materialHandleZClear[i] = m_materialHandle[23];
// 			break;

// 		case 1:
// 		case 2:
// 		case 11:
// 		case 14:
// 		case 15:
// 		case 16:
// 		case 17:
// 		case 21:
// 		case 22:
// 		case 24:
// 			m_materialHandleZClear[i] = m_materialHandle[24];
// 			break;


// 		case 3:
// 		case 12:
// 			m_materialHandleZClear[i] = m_materialHandle[25];
// 			break;



// 		}
// 	}

// 	g_dbgDesc_maxCount = 53;
// 	g_dbgDesc_minCount = -1;

// 	m_pCachedCollision = 0;

// 	m_pMovieFrameBuffer = 0;




// }
TIF_EngineAPI_Implement::~TIF_EngineAPI_Implement() // NONMATCHING: extra element destruction loops for the filter and clipping arrays
{
	if (m_dTGACaptureName.Length())
	{
		for (int i = 0; i < m_dTGACaptureName.Length(); ++i)
		{
			Image_TGA_Save(m_dTGACaptureName[i], m_dTGACaptureData[i], m_tgaCaptureWidth, m_tgaCaptureHeight, false);
		}
	}

	delete gI->pTexture;
	gI->pTexture = 0;

	delete gI->pParticleSynth;
	gI->pParticleSynth = 0;

	MeshModel_Timers(0, true);

	ClearAndDelete(dPlaneStack);
}

bool TIF_EngineAPI_Implement::Sys_DriverStats(bool mode)
{
	gI->pRender->Mgr_DriverStats(mode);
	return true;
}
bool TIF_EngineAPI_Implement::Sys_PasteToClipboard(const TString& text)
{
	return ShellPasteToClipboard(text);
}






static inline int ParameterNameLength(const char* param)
{
	const char* end = StrRChr(param, ':');
	if (!end)
		end = StrRChr(param, '=');
	return end ? end - param : StrLen(param);
}








void L_RemoveParams(TString& buffer, TArray<TString>& dNewParam)
{

	TArray<TString> dParameter;
	buffer.GetDelimited(dParameter, ' ', false);


	bool obsolete[256]; // BUG: parameter counts above 256 can overrun this array.
	MemSet(obsolete, 0, sizeof(obsolete));
	for (int i = 1; i < dParameter.Length(); ++i)
	{
		const char* pScan = StrIStr(*dParameter[i], ":");
		if (!pScan)
			continue;

		int length = pScan - *dParameter[i] + 1;
		for (int j = 0; j < i; ++j)
		{
			if (!StrNICmp(*dParameter[i], *dParameter[j], length))
				obsolete[j] = true;
		}
	}
	for (int i = dParameter.Length() - 1; i >= 0; --i)
	{
		if (obsolete[i])
			dParameter.Remove(i);
	}
	for (int i = dParameter.Length() - 1; i >= 0; --i)



	{
		TString compare1 = dParameter[i];
		compare1.SetLength(ParameterNameLength(*dParameter[i]));

		for (int j = 0; j < dNewParam.Length(); ++j)
		{
			TString compare2 = dNewParam[j];
			compare2.SetLength(ParameterNameLength(*dNewParam[j]));

			if (!StrICmp(*compare1, *compare2))
			{
				dParameter.Remove(i);
				break;
			}
		}
	}
	buffer = "";
	for (int i = 0; i < dParameter.Length(); ++i)
	{
		buffer.Append(dParameter[i]);
		buffer.Append(" ");
	}
}
bool TIF_EngineAPI_Implement::Sys_PlatformMapLoad(TArray<TString>& dParam, TArray<TString>& dRemoveParam)
{
	TString params = gI->pGame->GetParameterList();
	if (params.Length())
		params.Append(" ");

	L_RemoveParams(params, dParam);

	for (int i = 0; i < dParam.Length(); ++i)
		params.Append(TString(" %s", *dParam[i]));


	L_RemoveParams(params, dRemoveParam);

	ShellSetLaunchParameterList(*params);




	return true;
}
bool TIF_EngineAPI_Implement::Sys_PlatformAttractMode(bool (*)(void), bool)
{




	gI->pRender->Movie_QueueLocalizedAudioTrack();
	gI->pRender->Movie_Play(TFileName(ShellGetAttractModeMoviePath()), 0, 0, 0, 0, 0);
	return true;
}
bool TIF_EngineAPI_Implement::Sys_PlayMovie(const TString& strMovie, bool (*)(void), bool, bool, bool)
{




	gI->pRender->Movie_QueueLocalizedAudioTrack();
	gI->pRender->Movie_Play(TFileName(strMovie), 0, 0, 0, 0, 0);
	return true;
}

void TIF_EngineAPI_Implement::Sys_SetMovieVolume(float volume)
{
	StdMoviePlayer::SetVolume(volume);
}

bool TIF_EngineAPI_Implement::Sys_KillMovie()
{
	static_cast<TGameManagerImplementation*>(gI->pGame)->killPlayingMovie = true;
	return true;
}




bool TIF_EngineAPI_Implement::Sys_PrecacheMovie(const TString&) { return true; }





bool TIF_EngineAPI_Implement::Sys_DoesPlatformReboot() { return true; }
void TIF_EngineAPI_Implement::Sys_Quit()
{
	ShellQuit();
}



TString* TIF_EngineAPI_Implement::SysInfo_GetString(unsigned int) { return 0; }
bool TIF_EngineAPI_Implement::Sys_QueryLightingStats(TString& desc)
{


	desc = TString("%dmb", 0);

	return true;
}
bool TIF_EngineAPI_Implement::SysInfo_Video(TArray<TShowVideoMode>& dList, bool* pSupportWindow)
{
	int nMode = gI->pRender->pInfo->nVideoMode;
	TRendVideoMode* pMode = gI->pRender->pInfo->datVideoMode;
	for (int i = 0; i < nMode; i++)
	{
		if (pMode[i].height == pMode[i].width * 3 / 4 && pMode[i].bppDepthBuffer)
		{
			TShowVideoMode mode;
			mode.width = pMode[i].width;
			mode.height = pMode[i].height;
			mode.bitsPerPixel = pMode[i].bpp;
			mode.handle = i;
			dList.Add(mode);
		}
	}
	if (pSupportWindow)
		*pSupportWindow = gI->pRender->pInfo->allowWindow;
	return true;
}
bool TIF_EngineAPI_Implement::SysInfo_IsWindowMode()
{
	return !gI->pRender->pState->isFullScreen;
}
bool TIF_EngineAPI_Implement::Sys_SetFullScreen(int index)
{





	gI->pRender->Mgr_SetFullScreen(index, true);
	ShellChangedResolution();
	return true;
}
bool TIF_EngineAPI_Implement::Sys_SetWindow(int width, int height)
{




	TRectangle rectangle;
	ShellGetWindowRectangle(rectangle);
	rectangle.width = width;
	rectangle.height = height;
	gI->pRender->Mgr_SetWindow(&rectangle, true);
	ShellChangedResolution();
	return true;
}
bool TIF_EngineAPI_Implement::Sys_BeginCriticalMemory()
{
	if (gI->pStaticParams->preserveBackBuffer)
	{





















		gI->pRender->LoadingSequenceCriticalMemory();
	}

	return true;
}
bool TIF_EngineAPI_Implement::Sys_GetMemory(int& bytesAllocated, int& bytesAvailable)
{
	return ShellGetMemory(bytesAllocated, bytesAvailable);
}
bool TIF_EngineAPI_Implement::Sys_UpdateParams(const TString& additionalParams)
{
	TArray<TString> dList;
	additionalParams.GetDelimited(dList, ' ', false);
	if (dList.Length())
	{
		gI->lpConsole->ParseCommandLine(dList);
	}
	return true;
}
bool TIF_EngineAPI_Implement::Sys_SetPanicCondition(const TString& message)
{
	ShellAddPanicCondition(message);
	return true;
}









bool TIF_EngineAPI_Implement::Sys_FastDynamicLighting() { return false; }




bool TIF_EngineAPI_Implement::Sys_ToggleBumpmapping() { return false; }
bool TIF_EngineAPI_Implement::Sys_ToggleTexelDensityIndicator()
{
	unsigned int value;
	IStandard->base.pIF->pRender->State_GetVar(RENDER_TEXEL_DENSITY, &value);
	IStandard->base.pIF->pRender->State_SetVar(RENDER_TEXEL_DENSITY, !value);
	return true;
}





















/* static */ void TIF_EngineAPI_Implement::ReadScriptArchiveInfo(TMeshWorld* pWorldSoFar, TArchiveReadFile& archive, void* pAppData)
{

	static_cast<TIF_EngineAPI_Implement*>(gI->pEngine)->pSceneWorld = pWorldSoFar;
	if (archive.version >= 0x10001 && gI->pScript)
	{
		gI->pScript->GetSceneArchiveInfo(archive, pAppData);
	}
}
void TIF_EngineAPI_Implement::InternalTick(float elapsed, bool)
{
	if (pSceneWorld)
	{

		pSceneWorld->Animate(elapsed);
	}



	if (IStandard->base.pIF->pScene)
		IStandard->base.pIF->pScene->FrameAnimate(elapsed);
}








bool TIF_EngineAPI_Implement::Sys_PlayMovie(const TFileName& movieFile, bool, bool, TMovieCallbacks* pCallback)
{
	TMovieCallbacks bodgeCallbacks;

	if (!pCallback)
	{




		TGameManagerImplementation::PlayMovieCallbackInit();

		bodgeCallbacks.m_pSubtitles = TGameManagerImplementation::PlayMovieSubtitlesCallback;
		bodgeCallbacks.m_pMusic = 0;
		bodgeCallbacks.m_pInput = TGameManagerImplementation::PlayMovieCallback;

		pCallback = &bodgeCallbacks;
	}
	else if (!pCallback->m_pSubtitles)
		pCallback->m_pSubtitles = TGameManagerImplementation::PlayMovieSubtitlesCallback;








	gI->pRender->Movie_QueueLocalizedAudioTrack();
	gI->pRender->Movie_Play(movieFile, 0, pCallback, 0, 0, 0);

	return true;
}






bool TIF_EngineAPI_Implement::Sys_StopMovie() { return true; }




bool TIF_EngineAPI_Implement::Sys_IsMoviePlaying() { return false; }




bool TIF_EngineAPI_Implement::Sys_IsMovieInSetup() { return false; }




bool TIF_EngineAPI_Implement::Sys_SetupBackgroundMovie(const TFileName&, int, int, int, int, bool, bool) { return false; }




bool TIF_EngineAPI_Implement::Sys_UpdateBackgroundMovie(float) { return false; }
