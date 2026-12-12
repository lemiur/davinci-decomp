// flags: -O0
// AddConstants reloads both interface pointers for each option and keeps unused return values.
#include "EngineMain.h"
#include "StdSimple.h"
#include "EGlobalConsoleInterface.h"

#define SET_CONSTANT(name, member, value) \
	gI->pStaticParams->member = value; \
	IStandard->base.pIF->lpConsole->Constants().AddConstant(name, &gI->pStaticParams->member)

#define SET_INT_CONSTANT(name, member, value) \
	gI->pStaticParams->member = value; \
	IStandard->base.pIF->lpConsole->Constants().AddConstant(name, (int*)&gI->pStaticParams->member, -2147483646, 2147483647)

#define SET_FLOAT_CONSTANT(name, member, value) \
	gI->pStaticParams->member = value; \
	IStandard->base.pIF->lpConsole->Constants().AddConstant(name, &gI->pStaticParams->member, -1e38f, 1e38f)























































void TGameManagerImplementation::AddConstants()
{





	SET_CONSTANT("map", strLevelName, "");




	SET_CONSTANT("player", strPlayerName, "");




	SET_INT_CONSTANT("playerMesh", playerMesh, -1);




	gI->pStaticParams->fullScreen = false;




	gI->pStaticParams->vidRes = 640;




	gI->pStaticParams->useWidescreen = false;




	gI->pStaticParams->cheatsEnabled = 0;




	gI->pStaticParams->logXML = false;





	gI->pStaticParams->logMaterialDescriptors = false;




	SET_CONSTANT("logframerate", logFramerate, false);






	SET_INT_CONSTANT("nextmap", nextmap, 0);




	gI->pStaticParams->logBones = false;




	gI->pStaticParams->logMemory = false;




	gI->pStaticParams->logStaticManagerMeshes = false;




	SET_CONSTANT("loadparams", strLoadingParams, "");




	SET_CONSTANT("loadScreenPrefix", loadScreenPrefix, "");




	gI->pStaticParams->disableMoviePlayer = false;




	gI->pStaticParams->killMovieWhenLoadingDone = false;




	SET_CONSTANT("allowskipmovie", allowUserSkipMovie, true);




	SET_CONSTANT("allowgameskipmovie", allowGameSkipMovie, false);




	SET_CONSTANT("alreadyPlayedMovieList", movie_listPlayed, "");




	SET_CONSTANT("allowenglishaudio", allowEnglishAudioOption, true);




	SET_CONSTANT("allowhighestresolution", allowHighestResolutionSettings, true);




	SET_CONSTANT("language", strLanguage_text, "english");




	SET_CONSTANT("languageText", strLanguage_text, "english");




	SET_CONSTANT("languageAudio", strLanguage_audio, "");




	SET_INT_CONSTANT("pack", setPackMode, 0);




	SET_CONSTANT("packlist", packList, false);




	SET_CONSTANT("vsync", vsync, true);




	SET_INT_CONSTANT("vsyncInterval", vsyncInterval, 1);




	SET_CONSTANT("sound", soundEnabled, true);




	gI->pStaticParams->audioDiagnosticsEnabled = false;




	SET_CONSTANT("Dialogue", dialogueEnabled, true);




	gI->pStaticParams->minimizeWarnings = false;




	SET_CONSTANT("preservebackbuffer", preserveBackBuffer, false);




	gI->pStaticParams->logLock = false;




	gI->pStaticParams->logMusic = false;




	gI->pStaticParams->logMusicPerLevel = false;




	SET_CONSTANT("soundCompensation", soundCompensation, true);




	gI->pStaticParams->logAnims = false;




	gI->pStaticParams->logTransitions = false;




	gI->pStaticParams->logSounds = false;




	gI->pStaticParams->logLoad = false;




	SET_INT_CONSTANT("variations", variations, 0);




	gI->pStaticParams->startPaused = false;





	gI->pStaticParams->restrictorGroup = -1;




	gI->pStaticParams->restrictorSeed = 0;





	gI->pStaticParams->milesSound = false;




	gI->pStaticParams->pSound3DDevice = "";




	SET_CONSTANT("execParams", execParams, "");




	gI->pStaticParams->cutScene = true;




	gI->pStaticParams->disableNPC = false;




	SET_CONSTANT("useSelectScreen", useSelectScreen, false);




	gI->pStaticParams->assertScriptErrors = false;




	gI->pStaticParams->logClassUsage = false;




	gI->pStaticParams->noControl = false;




	SET_CONSTANT("cinematicCapture", cinematicCaptureMode, false);




	SET_FLOAT_CONSTANT("cinematicCaptureTime", cinematicCaptureFrameTime, 0.033333f);




	SET_INT_CONSTANT("cinematicCaptureScreenHeight", cinematicCaptureScreenHeight, 0);




	SET_CONSTANT("enablestreaming", enableStreaming, true);




	SET_CONSTANT("enableCineStreaming", enableCineStreaming, true);




	SET_CONSTANT("emulatestreaming", emulateStreaming, false);




	SET_FLOAT_CONSTANT("streamingglobalbudget", streamingGlobalBudget, 0.0f);




	SET_CONSTANT("measurestreaming", measureStreamingUsage, false);




	SET_CONSTANT("skipIntroMovie", skipIntroMovie, false);




	SET_CONSTANT("playlicensemovie", playLicenseMovie, false);




	SET_CONSTANT("detectDirectLaunch", detectDirectLaunch, false);





	SET_CONSTANT("root", rootDir, "");




	SET_CONSTANT("game", gameName, "");




	SET_CONSTANT("allanims", bindAllAnims, false);




	SET_CONSTANT("screenfadeexitcolor", screenFadeColor, "");




	SET_FLOAT_CONSTANT("screenfadeexittime", screenFadeTime, 0.0f);






	SET_CONSTANT("optionalanims", optionalSequences, false);




	SET_INT_CONSTANT("antiAlias", antiAlias, 0);




	SET_CONSTANT("rpecopy", rpeCopyDir, "");




	gI->pStaticParams->noLog = false;




	gI->pStaticParams->strPreviousLevelName = "";




	SET_CONSTANT("executable", executableName, "");




	gI->pStaticParams->disableKatmai = false;




	gI->pStaticParams->quit = false;




	SET_CONSTANT("resmgrload", resourceManagerLoad, "");




	SET_CONSTANT("packfilename", packfileName, "");




	SET_CONSTANT("loadInventory", bLoadInventory, false);




	SET_INT_CONSTANT("memoryunit", idxMemoryUnit, 0);




	SET_INT_CONSTANT("controller", idxController, -1);




	SET_INT_CONSTANT("spawnindex", spawnIndex, -1);




	gI->pStaticParams->preserveLogFile = false;




	SET_CONSTANT("session", sessionName, "");




	SET_CONSTANT("sessionload", sessionLoad, true);




	SET_INT_CONSTANT("precachecharacters", precacheCharacters, 0);




	SET_CONSTANT("delayInit", delayInit, true);




	SET_CONSTANT("makePrecacheItemsList", makePrecacheItemsList, false);




	SET_CONSTANT("usePrecacheItemsList", usePrecacheItemsList, true);




	SET_CONSTANT("dumpStrings", dumpStrings, false);

	SET_CONSTANT("subtitles", subTitles, false);
	SET_FLOAT_CONSTANT("movievolume", movieVolume, 0.8f);


	gI->pStaticParams->dumpStrings = true;





	SET_INT_CONSTANT("checkpoint", checkpoint, 0);




	SET_INT_CONSTANT("stream1", debugInputStream1, -2);




	SET_INT_CONSTANT("stream2", debugInputStream2, -2);




	SET_CONSTANT("spawn", spawnEntities, "");




	gI->pStaticParams->remoteDebug = false;




	SET_CONSTANT("resetHealth", bResetHealth, false);




	SET_CONSTANT("allowSkippableLevelIntroMovies", allowSkippableLevelIntroMovies, true);




	SET_CONSTANT("forcebumpmapping", forceBumpMapping, false);




	SET_CONSTANT("forcevolumetextures", forceVolumeTextures, false);




	SET_CONSTANT("dumpData", dumpData, true);




	gI->pStaticParams->logPS2emissionMesh = false;




	SET_INT_CONSTANT("resurrected", resurrected, 0);




	SET_CONSTANT("profile", profile, "");




	SET_CONSTANT("precachepickups", precachePickups, false);




	SET_CONSTANT("logPrecachePickups", logPrecachePickups, false);





	SET_FLOAT_CONSTANT("demoTimeout", demoTimeout, 31536000);




	SET_FLOAT_CONSTANT("attractTriggerTime", attractTriggerTime, 60.0f);




	SET_FLOAT_CONSTANT("timesinceinput", timeSinceInput, 0.0f);




	SET_FLOAT_CONSTANT("demoTimeTotal", demoTimeTotal, 0.0f);




	SET_CONSTANT("autosave", autoSave, true);




	SET_CONSTANT("precachemusic", precacheMusic, "");




	SET_CONSTANT("debuganims", debugAnims, false);




	SET_CONSTANT("transtoshell", toShellWhenDone, false);




	SET_INT_CONSTANT("maxactivechar", maxActiveCharacter, 6);




	SET_CONSTANT("funcTimer", funcTimer, false);




	SET_INT_CONSTANT("funcTimerFrames", funcTimerFrames, 0);




	SET_INT_CONSTANT("preferredWindowRes", preferredWindowRes, 0);




	SET_INT_CONSTANT("preferredFullscreenRes", preferredFullscreenRes, 0);




	SET_INT_CONSTANT("preferredBitDepth", preferredBitDepth, 16);




	SET_CONSTANT("inToolMode", inToolMode, false);




	SET_CONSTANT("bindAllAnims", bindAllAnims, false);




	SET_CONSTANT("toShellWhenDone", toShellWhenDone, false);




	SET_FLOAT_CONSTANT("objRampLow", objRampLow, 0.0f);




	SET_FLOAT_CONSTANT("objRampHigh", objRampHigh, 0.3f);




	SET_FLOAT_CONSTANT("tileRampLow", tileRampLow, 0.0f);




	SET_FLOAT_CONSTANT("tileRampHigh", tileRampHigh, 0.9f);




	SET_FLOAT_CONSTANT("objLightFactor", objLightFactor, 2.0f);




	SET_FLOAT_CONSTANT("tileLightFactor", tileLightFactor, 0.6f);




	gI->pStaticParams->logResourceLocks = false;




	SET_CONSTANT("autoskipmovies", autoSkipMovies, false);


}
