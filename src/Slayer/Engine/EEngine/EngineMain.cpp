// Line table: EngineMain.h, StdAnimation.h, SceneRes.h, StdGlobalSubtitleRenderer.h, StdGlobalRenderExt.h, GameAPI.h, stdcollision.h, RenderSubtitles.h, StdDynArray.h, StdGlobalCinematicSubtitleInstance.h, EGlobalSound.h, EGInterface.h, ShellInclude.h, ESessionStorageManager.h
// flags: -O0
// Pause spills both arguments to the stack and ProcessRemoteInput retains an empty stack frame.
#include "EngineMain.h"
#include "GameAPIScene.h"
#include "ps2Sound.h"
#include "StdGlobalSubtitleRenderer.h"

unsigned int g_ulKey;
char g_rgcKeys[256];

bool TGameManagerImplementation::s_movieSkipped;
float TGameManagerImplementation::s_movieElapsed;
unsigned int TGameManagerImplementation::s_movieTimeMarker;
#include "StdTimer.h"
#include "input.h"
#include "PS2_SessionTypes.h"
void SelectScreen();
#include "EGlobalInterfaceTexture.h"
void ShellRestoreFocus();
#include "ESessionStorageManager.h"
#include "StdGlobalProfile.h"
#include "StdFuncProfiler.h"
#include "StdFileIOPS2.h"
#include "GameAPI.h"
#include "SceneMeshModelInstance.h"
#include "StdSimpleMemoryImageManager.h"
#include "StdGlobalParams.h"
#include "EGlobalConsoleInterface.h"
void StdCollide_HedronCylinder_Term();
#include "stdMemory.h"
#include "StdTextReader.h"
#include "StdMapSequencer.h"



























































































TGameManager* CreateGameManager(int argc, const char** argv, const char* pForcedRoot)
{
	return new TGameManagerImplementation(argc, argv, pForcedRoot);
}

void L_ParseAndAssignStreamingMemory() // NONMATCHING: scale reset spills to a different slot and map scan registers differ
{


	TString mapname = IStandard->base.pIF->pStaticParams->strLevelName;
	mapname.Path_GetName();

	for (int i = 0, n = IStandard->base.pIF->lpConsole->CustomCommand_GetCount(); i < n; ++i)
	{
		const char* pString = IStandard->base.pIF->lpConsole->CustomCommand_Get(i);
		const char* pScan = StrIStr(pString, "STREAM ");
		if (pScan)
		{
			char buffer[256];


			pScan += StrLen("STREAM ");
			StrCpy(buffer, pScan); // BUG: the original copies the command without a 256-byte length check.
			for (int idx = 0; buffer[idx]; ++idx)
			{
				if (buffer[idx] == ' ')
				{
					buffer[idx] = 0;
					break;
				}
			}

			float scale = AToF(buffer);
			if (scale <= 0.0f || scale >= 10.0f)
			{
				IStandard->base.pAbort(*TString("Custom-streaming scale value %6.3f (default.cfg, look for %s) not in range of 0 to 10.", scale, pString));
				scale = 0.0f; // QUIRK: the zero assignment before continue survives at 004c74ec.
				continue;
			}

			const char* pMap = StrIStr(pScan, " ");
			++pMap;
			StrCpy(buffer, pMap);
			char* pEnd = StrIStr(buffer, "]");
			if (pEnd)
				*pEnd = 0;
			if (!StrICmp(buffer, *mapname))
			{

				IStandard->base.pIF->pStaticParams->streamingMemoryScale = scale;
				return;
			}

		}
	}
}

void L_LoadMapSequencer() // NONMATCHING: shared TString array destruction and console accessor emission
{


	TTextReaderParams textParams("", "'\"", " \t", "#");
	textParams.bReturnSeparators = textParams.bReturnDelimiters = false;

	TString strFile;
	strFile.Set("%s\\MissionList", "GameInfo");




	TTextReader* pTextReader = IStandard->base.pIF->pRes->TextFileLock(strFile, 16, textParams, 0);

	TMapSequencer* pSeq = 0;
	if (pTextReader)
	{
		IStandard->base.pIF->pMapSequencer = pSeq = new TMapSequencer(pTextReader);
		IStandard->base.pIF->pRes->Unlock(pTextReader);
	}

	if (pSeq && IStandard->base.pIF->pStaticParams->strLevelName.Length())
	{
		TString mapName = IStandard->base.pIF->pStaticParams->strLevelName;
		mapName.Path_GetName();
		if (pSeq->SetCurrentMap(mapName, IStandard->base.pIF->pStaticParams->spawnIndex))
		{
			TArray<TString> dList;
			pSeq->dEntry[pSeq->GetIndexOfCurrentMap()].mapParams.GetDelimited(dList, ' ', false);
			if (dList.Length())
			{










				IStandard->base.pIF->lpConsole->ParseCommandLine(dList);
			}
		}
	}
	else
	{
		for (int i = 0; i < pSeq->dEntry.Length(); ++i) // BUG: a failed text lock leaves pSeq null here.
		{
			if (pSeq->dEntry[i].shell)
			{
				TArray<TString> dList;
				pSeq->dEntry[i].mapParams.GetDelimited(dList, ' ', false);
				if (dList.Length())
					IStandard->base.pIF->lpConsole->ParseCommandLine(dList);
				break;
			}
		}
	}
}





TGameManagerImplementation::TGameManagerImplementation(int argc, const char** argv, const char* pForcedRoot) // NONMATCHING: needs TGameManager(argc, argv) in ShellInclude.h and TString emptiness helper in StdString.h
{
	m_batchWarnings = true;
	IStandard->base.pIF = gI = new TEInterface;
	gI->pGame = this;
	m_argc = argc;
	killPlayingMovie = false;
	m_argv = const_cast<char**>(argv);
	clearBackBufferAtTransition = true;





	gI->pTimer = new TTimerManager;







	gI->pFunctionProfilers = new TFunctionProfilers(gI->pTimer);
	gI->pProfile = TDebugProfile::Init();



























	TPortalize::Init();





	m_lpConsole = CreateConsole();



	gI->lpConsole = m_lpConsole;

	gI->pStaticParams = new TStaticParams;





	AddConstants();

	for (int i = 0; i < argc; ++i)
		dParameters.Add(argv[i]);







	initModeWidth = 640;
	initModeHeight = 480;

	startConsole = false;

	preferredWindowRes = 0;
	preferredWindowRes_height = 0;
	preferredFullscreenRes = 0;

	frameNumber = 0;

	previousFrameMiliseconds = 0;
	timerFrameElapsed = 0.0f;

	inWireframe = false;

	timerFramePrevElapsedInput = 0.0f;

	gI->pStaticParams->version_major = 22;
	gI->pStaticParams->version_minor = 0;
	gI->pStaticParams->pVersion_Name = "System";

	gI->pStaticParams->pVersion_SubString = "";


	active = false;
	paused = true;

























	Dir_SetRoot("");


	m_lpConsole->LoadConstants("default_ps2.cfg");

	m_lpConsole->ParseCommandLine(dParameters);

	Dir_SetRoot(*gI->pStaticParams->rootDir);










































































	IStandard->base.pIF->pDynamicParams = new TDynamicParams;
	IStandard->base.pIF->pDynamicParams->InitConsole();

	gI->pStaticParams->strPlayerName.ReplaceCharacter('_', ' ');


	ShellSetLogName(TString("%s", "Message.log"), !gI->pStaticParams->preserveLogFile, gI->pStaticParams->noLog);




	ShellSetTitle(gI->pStaticParams->gameName);



	if (*gI->pStaticParams->strLevelName && gI->pStaticParams->strLevelName.Length())
		gI->pStaticParams->strLevelName.Path_StripExt();


	TString strTmp;
	strTmp = gI->pStaticParams->strRenderDriver;
	gI->pStaticParams->strRenderDriver.Set("R_%s.dll", *strTmp);


	preferredWindowRes = 640;
	preferredWindowRes_height = 0;
	preferredFullscreenRes = 640;
	preferredBitDepth = 32;


	firstFrame = true;

	int sizex = gI->pStaticParams->vidRes ? gI->pStaticParams->vidRes : preferredWindowRes;
	int sizey = gI->pStaticParams->useWidescreen ? sizex * 9 / 16 : sizex * 3 / 4;
	if (preferredWindowRes_height)
		sizey = preferredWindowRes_height;
	ShellSetWindowSize(sizex, sizey);


	if (gI->pStaticParams->profile.Length())
		gI->pTimer->SetProfileTimerName(*gI->pStaticParams->profile);





}

void TGameManagerImplementation::RemoteKey(char cKey)
{


	if (g_ulKey < sizeof(g_rgcKeys))
	{ g_rgcKeys[g_ulKey] = cKey; ++g_ulKey; }
}

void TGameManagerImplementation::ProcessRemoteInput()
{
























}

TGameManagerImplementation::~TGameManagerImplementation() // NONMATCHING: TArray<TString> destructor iterator spills differ in StdDynArray.hpp
{
	TMemoryImageAsset_Base::s_pAllList = 0;

	delete gI->pDynamicParams;
	gI->pDynamicParams = 0;





	delete gI->pStaticParams;
	delete gI->pShellInterface;
	delete gI;
	gI = 0;

	TRDefVertex::FreeTempMemory();
	TRDefIndex::FreeTempMemory();

	DestroyConsole(m_lpConsole);
	m_lpConsole = 0;

	TSceneLights::SceneLightsShutdown();
	TPortalize::Term();
	StdCollide_HedronCylinder_Term();
}
bool TGameManagerImplementation::Activate(bool pActive)
{
	if (gI->pRender)
		gI->pRender->Mgr_Active(pActive);
	if (gI->pSound)
		gI->pSound->FreezeAll(!pActive, true);

	active = pActive;
	return true;
}
bool TGameManagerImplementation::Pause(bool pEnterMode)
{
	paused = pEnterMode;
	return true;
}


void TGameManagerImplementation::PlayMovieCallbackInit()
{
	s_movieSkipped = false;
	s_movieElapsed = 0.0f;
	s_movieTimeMarker = 0;
}
bool TGameManagerImplementation::PlayMovieSubtitlesCallback(int frame)
{
	gI->pSubtitleRenderer->Update(frame);
	return true;
}

// bool TGameManagerImplementation::PlayMovieCallback() // NONMATCHING: needs TIF_Input::GetDevice in input.h and nonstatic GetClocks in StdTimer.h
// {
// 	if (static_cast<TGameManagerImplementation*>(gI->pGame)->killPlayingMovie)
// 	{
// 		static_cast<TGameManagerImplementation*>(gI->pGame)->killPlayingMovie = false;
// 		return false;
// 	}






// 	if (!gI->pStaticParams->allowUserSkipMovie && !gI->pStaticParams->allowGameSkipMovie && gI->pStaticParams->movie_firstTime)
// 		return true;


// 	gI->pInput->Update(1);

// 	if (!s_movieTimeMarker)
// 		s_movieTimeMarker = IStandard->base.pIF->pTimer->GetClocks();

// 	unsigned int getTime = IStandard->base.pIF->pTimer->GetClocks();
// 	s_movieElapsed += IStandard->base.pIF->pTimer->ConvertClocksToSec(getTime - s_movieTimeMarker);
// 	s_movieTimeMarker = getTime;
// 	if (s_movieElapsed < 0.5f)
// 		return true;

// 	if (gI->pStaticParams->autoSkipMovies && s_movieElapsed >= 0.5f)
// 		return false;
















// 	for (int i = 0; i < 2; ++i)
// 	{





// 		TInputDevice* pDevice = gI->pInput->GetDevice(INPUT_DEVICE_CONTROLLER, i);

// 		if (pDevice)
// 		{

// 			if (pDevice->GetObjectState(INPUT_OBJECT_POV, 14)->m_lOn)
// 			{
// 				if (!s_movieSkipped)
// 				{
// 					s_movieSkipped = true;
// 					return false;
// 				}

// 				return true;
// 			}

// 			if (pDevice->GetObjectState(INPUT_OBJECT_POV, 3)->m_lOn)
// 			{
// 				if (!s_movieSkipped)
// 				{
// 					s_movieSkipped = true;
// 					return false;
// 				}

// 				return true;
// 			}
// 		}























// 	}

// 	s_movieSkipped = false;
// 	return true;
// }


void L_ClearScreen() // NONMATCHING: the compiler folds the first loop test at 004c5814
{

	for (unsigned int i = 0; i < 2; ++i)
	{
		gI->pRender->Buffer_Clear(true, true, TColor(255, 0, 0, 0), false);
		gI->pRender->Buffer_FrameBegin(true);
		gI->pRender->Buffer_FrameEnd(0, true);
		gI->pRender->Buffer_Swap();
	}
}


// void SelectScreen() // NONMATCHING: needs TIF_Input::GetDevice in input.h
// {









// 	Font_LoadSelectDefault(gI->pRenderExt);


// 	unsigned int bInScreen = 0;
// 	char selectLevel[32];
// 	int lastState[2] = { 0 };


// 	while (!bInScreen)
// 	{

// 		gI->pInput->Update(1);

// 		unsigned int SelectState = 0;

// 		unsigned int inputState = 0;

// 		for (int i = 0; i < 4; ++i)
// 		{


// 			TInputDevice* pDevice = gI->pInput->GetDevice(INPUT_DEVICE_CONTROLLER, i);

// 			if (pDevice)
// 			{
// 				if (pDevice->GetObjectState(INPUT_OBJECT_POV, 6)->m_lOn)
// 				{
// 					inputState = 1;
// 					if (!lastState[0])
// 						SelectState = 1;
// 				}

// 				if (pDevice->GetObjectState(INPUT_OBJECT_POV, 4)->m_lOn)
// 				{
// 					inputState = 2;
// 					if (!lastState[1])
// 						SelectState = 2;
// 				}

// 				if (pDevice->GetObjectState(INPUT_OBJECT_POV, 14)->m_lOn)
// 					SelectState = 3;

// 				if (pDevice->GetObjectState(INPUT_OBJECT_POV, 3)->m_lOn)
// 					SelectState = 4;
// 			}
// 		}









// 		bInScreen = SelectScreen_Update(gI->pRenderExt, selectLevel, SelectState);

// 		if (bInScreen && SelectState == 3)
// 		{
// 			gI->pStaticParams->strLevelName.Set(selectLevel);
// 		}


// 		switch (inputState)
// 		{
// 		case 1:
// 			lastState[1] = 0;
// 			if (lastState[0])
// 			{
// 				--lastState[0];
// 				if (lastState[0] < 0)
// 					lastState[0] = 0;
// 			}
// 			else
// 				lastState[0] = 5;
// 			break;
// 		case 2:
// 			lastState[0] = 0;
// 			if (lastState[1])
// 			{
// 				--lastState[1];
// 				if (lastState[1] < 0)
// 					lastState[1] = 0;
// 			}
// 			else
// 				lastState[1] = 5;
// 			break;
// 		default:
// 			lastState[0] = lastState[1] = 0;
// 		}
// 	}


// 	Font_DestroyDefault();

// }









void VideoSetup(bool, bool firstTimeLoad, int, int preferredFullscreenRes) // NONMATCHING: targetWidth assignments share one register
{
	int targetWidth = 640; // QUIRK: retail computes this preference but selects the first video mode.
	if (preferredFullscreenRes) targetWidth = preferredFullscreenRes;
	if (gI->pStaticParams->vidRes) targetWidth = gI->pStaticParams->vidRes;

	gI->pScene->ToFullScreen(gI->pRender->pInfo->datVideoMode[0], firstTimeLoad);

	if (gI->pStaticParams->useSelectScreen) SelectScreen();
}





































































































































































TSoundInterface* CreateSoundManager() // NONMATCHING: CodeWarrior reuses s1 for the initial pSound value instead of s5
{
	TSoundManager* pSound = 0;





	pSound = new TPS2SoundManager("..", gI->pStaticParams->soundEnabled, &gI->pStaticParams->pSound3DDevice, 32, ShellGetWindowHandle());










	if (!pSound->Init())
	{

		IStandard->base.pAbort(*TString("Couldn't load sound driver"));
	}






	return pSound;
}

void DestroySoundManager()
{
	delete gI->pSound;
	gI->pSound = 0;
}




























































// bool TGameManagerImplementation::Load(bool firstTime, bool firstTimeLoad) // NONMATCHING: needs script profiler access in StdFuncProfiler.h, THeap::s_bBestFit, resource manager, renderer and PS2 boot classes
// {







// 	gI->pSessionInterface = ShellCreateSessionStorageInterface(productID, "Da Vinci Code", 1, 13, 12, 10);






// 	bool bIsShell = false;








// 	if (!strcasecmp(*gI->pStaticParams->strLevelName, "m_davinci_shell") ||
// 		!IStandard->base.pIF->pStaticParams->strLevelName.Length())
// 		bIsShell = true;



// 	L_ParseAndAssignStreamingMemory();

// 	float musicVolume = 1.0f;






// 	gI->pInput = Input_ConstructInterface();

// 	gI->pInput->Init(ShellGetWindowHandle());





// 	gI->DisplayOnscreenText = TIF_EngineAPI_Implement::DisplayOnscreenText;



// 	if (firstTime)
// 	{
// 		gI->pRender = RenderConnectLibrary(gI->pStaticParams->strRenderDriver, ShellGetWindowHandle());
// 		TDeviceSettings settings;
// 		settings.multiSampling = gI->pStaticParams->antiAlias;
// 		settings.verticalSync = gI->pStaticParams->vsync;
// 		settings.verticalSyncInterval = gI->pStaticParams->vsyncInterval;
// 		settings.bForceBump = gI->pStaticParams->forceBumpMapping;
// 		settings.bForceVolume = gI->pStaticParams->forceVolumeTextures;
// 		settings.uniqueIdOffset = s_uniqueIdOffset++;
// 		gI->GetRender()->Mgr_SetupDevice(settings);
// 		gI->GetRender()->Mgr_SelectDevice(0, ShellGetWindowHandle(), ShellGetInstanceHandle());
// 	}

// 	gI->pRenderExt = new TIF_Render_Ext_Implement(gI->pRender);
// 	gI->pSubtitleRenderer = new TIF_SubtitleRenderer_Implement;




// 	TSoundInterface* pSound = CreateSoundManager();
// 	gI->pSound = pSound;




// 	gI->pScene = new TSceneManager;
// 	gI->pScene->logBones = gI->pStaticParams->logBones;



// 	TIF_Render_Implement::m_DMAPreSetMemory = 0;






// 	TArray<unsigned int> dummy;
// 	gI->pRes = new TResourceManager(dummy, false, gI->pStaticParams->setPackMode, gI->pStaticParams->packfileName.Length() ? gI->pStaticParams->packfileName : gI->pStaticParams->strLevelName, gI->pStaticParams->rpeCopyDir, true);
// 	if (gI->pStaticParams->logAnims)
// 		static_cast<TResourceManager*>(gI->pRes)->LogAnims();

// 	static_cast<TResourceManager*>(gI->pRes)->SystemMemorySetBase(ShellQueryBaseMemory());

// 	IStandard->base.pIF->pCinematicStreamer = new TMCINStreamer_Impl;








// 	ShellChangedResolution();

// 	L_LoadMapSequencer();

// 	bool disableLoad = false;

// 	if (gI->pStaticParams->disableMoviePlayer)
// 	{
// 		gI->pStaticParams->strLoadingParams.Set("");
// 		gI->pStaticParams->preserveBackBuffer = false;
// 	}











// 	VideoSetup(firstTime, firstTimeLoad, preferredBitDepth, preferredFullscreenRes);




// 	IStandard->base.pIF->pStaticParams->movie_firstTime = false;






// 	if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "english"))
// 		IStandard->base.pIF->pLanguageString_text = "";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "spanish"))
// 		IStandard->base.pIF->pLanguageString_text = "_SPA";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "french"))
// 		IStandard->base.pIF->pLanguageString_text = "_FRA";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "german"))
// 		IStandard->base.pIF->pLanguageString_text = "_GER";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "italian"))
// 		IStandard->base.pIF->pLanguageString_text = "_ITA";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "japanese"))
// 		IStandard->base.pIF->pLanguageString_text = "_JPN";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "chinese"))
// 		IStandard->base.pIF->pLanguageString_text = "_TCH";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "korean"))
// 		IStandard->base.pIF->pLanguageString_text = "_KOR";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "dutch"))
// 		IStandard->base.pIF->pLanguageString_text = "_DUT";

// 	if (!IStandard->base.pIF->pStaticParams->strLanguage_audio.Length())
// 		IStandard->base.pIF->pLanguageString_audio = IStandard->base.pIF->pLanguageString_text;
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_audio, "english"))
// 		IStandard->base.pIF->pLanguageString_audio = "";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_audio, "spanish"))
// 		IStandard->base.pIF->pLanguageString_audio = "_SPA";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_audio, "french"))
// 		IStandard->base.pIF->pLanguageString_audio = "_FRA";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_audio, "german"))
// 		IStandard->base.pIF->pLanguageString_audio = "_GER";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_audio, "italian"))
// 		IStandard->base.pIF->pLanguageString_audio = "_ITA";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_audio, "japanese"))
// 		IStandard->base.pIF->pLanguageString_audio = "_JPN";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_audio, "chinese"))
// 		IStandard->base.pIF->pLanguageString_audio = "_TCH";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_audio, "korean"))
// 		IStandard->base.pIF->pLanguageString_audio = "_KOR";
// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_audio, "dutch"))
// 		IStandard->base.pIF->pLanguageString_audio = "_DUT";


// 	if (!StrCmp(IStandard->base.pIF->pLanguageString_text, "_JPN"))
// 		gI->pStaticParams->subTitles = true;
// 	else if (!StrCmp(IStandard->base.pIF->pLanguageString_text, "_KOR"))
// 		gI->pStaticParams->subTitles = true;
// 	else if (!StrCmp(IStandard->base.pIF->pLanguageString_text, "_TCH"))
// 		gI->pStaticParams->subTitles = true;
// 	else if (!StrCmp(IStandard->base.pIF->pLanguageString_text, "_DUT"))
// 		gI->pStaticParams->subTitles = true;

// 	gI->pRenderExt->Font_Init();

// 	gI->pRes->LockDefaultImage();


// 	TStringTable::Init();


// 	TIF_Standard* pStandard = StdGetInterface();
// 	gI->pEngine = new TIF_EngineAPI_Implement;
// 	gI->pEngine->base = pStandard->base;




// 	if (bIsShell)
// 	{
// 		unsigned int numCardsToCheck = 1;
// 		TPS2BootTRCCheck* pTRCChecks = new TPS2BootTRCCheck(numCardsToCheck, productID, false);

// 		TPS2MemCard::MemCardBootError error = TPS2MemCard::MemCardBootError(0);
// 		int freeSpace = 0;

// 		if (firstTimeLoad)
// 		{
// 			pTRCChecks->RunProcess(error, freeSpace);

// 			TPS2MemCardManager::UpdateMemoryCardStatus(0, error, freeSpace);
// 		}

// 		delete pTRCChecks;
// 	}



// 	if (gI->pStaticParams->playLicenseMovie)
// 	{
// 		gI->GetRender()->PlayLicenseMovie(PlayMovieCallback);

// 		L_ClearScreen();
// 	}






// 	if (IStandard->base.pIF->pStaticParams->precacheCharacters)
// 	{
// 		gI->pStaticParams->strLoadingParams = "";
// 		gI->pStaticParams->preserveBackBuffer = false;
// 	}

// 	if (gI->pStaticParams->strLoadingParams.Length() && !gI->pStaticParams->disableMoviePlayer)
// 	{
// 		if (StrIStr(*gI->pStaticParams->strLoadingParams, "type;0"))
// 			TStreamManager::s_streamingAllowed = false;

// 		gI->pStaticParams->preserveBackBuffer = true;

// 		if (gI->pStaticParams->allowSkippableLevelIntroMovies)

// 			PlayMovieCallbackInit();



// 		gI->GetRender()->Movie_SetLoadingScreenMovieCallback(PlayMovieCallback);

// 		gI->GetRender()->LoadingSequenceBegin(gI->pStaticParams->strLoadingParams);
// 	}




// 	static_cast<TResourceManager*>(IStandard->base.pIF->pRes)->MemoryImageTransfer();











// 	gI->pCollisionStats = new TCollisionStats;





// 	gI->pBoneAnim = new TSceneBoneAnimImp;




// 	gI->pStaticParams->levelName = gI->pStaticParams->strLevelName;

// 	gI->pStaticParams->inToolMode = false;

// 	gI->pStaticParams->preferredWindowRes = preferredWindowRes;
// 	gI->pStaticParams->preferredFullscreenRes = preferredFullscreenRes;
// 	gI->pStaticParams->preferredBitDepth = preferredBitDepth;

// 	gI->pStaticParams->pDataShare = &dataShare;

// 	ScriptInit(TString("G_%s.sgl", *gI->pStaticParams->gameName));


// 	ShellSetFloatingPointState();

// 	if (gI->pStaticParams->quit)
// 	{
// 		gI->pStaticParams->minimizeWarnings = true;
// 	}

// 	m_batchWarnings = false;
// 	ShellDisplayQueuedWarnings();

// 	gI->GetRender()->State_SetVar(ERenderVariable(6), 15);


// 	IStandard->base.pIF->saveContext = IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), -1, "Call LoadingSequenceEnd");
// 	gI->GetRender()->LoadingSequenceEnd();


// 	while (gI->GetRender()->Movie_Playing())
// 		;
// 	IStandard->base.pIF->saveContext = IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), -1, "Done LoadingSequenceEnd");






// 	TStreamManager::s_streamingAllowed = true;




























































































































































// 	if (gI->pStaticParams->funcTimer)
// 	{
// 		gI->pFunctionProfilers->GetScriptFuncProfiler()->Start(gI->pStaticParams->funcTimerFrames);
// 	}

// 	IStandard->base.pIF->saveContext = IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), -1, "Font_SetFont");

// 	gI->pRenderExt->Font_SetFont(0);
// 	IStandard->base.pIF->saveContext = IStandard->base.pIF->context = TCrashDataContext(TCrashArea(5), -1, "DoneInitting?");




// 	THeap::s_bBestFit = true;



// 	return true;
// }

bool TGameManagerImplementation::Unload(bool done) // NONMATCHING: needs TCollisionStats in stdcollision.h and TBoneAnimInterface destructor slot
{
	rootLocked = true;











	ScriptTerm();

	delete gI->pCollision;
	gI->pCollision = 0;
	delete gI->pEngine;
	gI->pEngine = 0;

	delete gI->pRenderExt;
	gI->pRenderExt = 0;
	delete gI->pSubtitleRenderer;
	gI->pSubtitleRenderer = 0;


	if (done)
		static_cast<TResourceManager*>(gI->pRes)->DoneAll();





	gI->pRes = 0;

	delete IStandard->base.pIF->pCinematicStreamer;
	IStandard->base.pIF->pCinematicStreamer = 0;


	delete gI->pSessionStorageManager;
	gI->pSessionStorageManager = 0;


	delete gI->pSessionInterface;
	gI->pSessionInterface = 0;



	delete gI->pBoneAnim;


	delete gI->pScene;
	gI->pScene = 0;


	DestroySoundManager();




	StdFileIO::Terminate();







	if (done)
		RenderDisconnectLibrary(gI->pRender);
	else
		gI->pRender->Reset(clearBackBufferAtTransition);
	gI->pRender = 0;




	gI->pInstantProfiler = 0;

	delete gI->pFunctionProfilers;
	gI->pFunctionProfilers = 0;


	delete gI->pTimer;
	gI->pTimer = 0;

	gI->pProfile->Close();
	delete gI->pProfile;
	gI->pProfile = 0;


	delete gI->pCollisionStats;
	gI->pCollisionStats = 0;


	delete gI->pInput;
	gI->pInput = 0;


	gI->pMath = 0;

	rootLocked = false;

	return true;
}
bool TGameManagerImplementation::Frame() // NONMATCHING: needs nonstatic GetClocks in StdTimer.h and service accessors
{

	CDMAMemManager::SetRenderingStatus(true);


	if (firstFrame)
	{
		ShellRestoreFocus();
		firstFrame = false;
	}












	float newTimerFrameElapsed = 1.0f / 60.0f;




	unsigned int mark = gI->pTimer->GetClocks();

	if (previousFrameMiliseconds)
		newTimerFrameElapsed = gI->pTimer->ConvertDeltaClocksToSec(mark, previousFrameMiliseconds);

	previousFrameMiliseconds = mark;

	newTimerFrameElapsed = newTimerFrameElapsed <= 1.0f / 15.0f ? newTimerFrameElapsed : 1.0f / 15.0f;










	timerFrameElapsed = newTimerFrameElapsed;




	float tickCompute = timerFramePrevElapsedInput + timerFrameElapsed;
	int tickCount = (int)(tickCompute / (1.0f / 60.0f));
	tickCompute -= (1.0f / 60.0f) * tickCount;




	gI->pInput->Update(tickCount);



	gI->pSessionInterface->m_ps2IF->PollMemoryCards();


	ProcessRemoteInput();



	timerFramePrevElapsedInput = tickCompute;

	static_cast<TResourceManager*>(IStandard->base.pIF->pRes)->Tick(timerFrameElapsed);

	IStandard->base.pIF->pTexture->Tick();

	if (!ScriptUpdate(timerFrameElapsed, active))
	{

		CDMAMemManager::DeletePending();

		return false;
	}

	++frameNumber;


	CDMAMemManager::DeletePending();


	return true;
}
bool TGameManagerImplementation::ReportBug(const char* pMessage)
{
	if (!mapLogName.Length())
		return false;

	dataShare.dBug.Add(TString(pMessage));








	return true;
}

bool TGameManagerImplementation::MapSet(const TFileName& name) // NONMATCHING: TArray<TString>::Clear iterator registers
{



	mapLogName.Set("Bug_%s.Log", name.GetFile());
	ReportBug("\n----------------------------------------- Initializing");
	dataShare.dBug.Clear();
	return true;
}

TString TGameManagerImplementation::GetParameterList()
{
	TString output;
	for (int i = 0; i < dParameters.Length(); ++i)
	{
		if (StrNICmp(*dParameters[i], "map:", 4) == 0)
			continue;
		if (i == 0)
			output = dParameters[i];
		else
			output.Append(TString(" %s", *dParameters[i]));

	}
	return output;
}






bool TGameManagerImplementation::Fullscreen()
{
	return !!(gI->pRender ? gI->GetRender()->pState->isFullScreen : false);
}
