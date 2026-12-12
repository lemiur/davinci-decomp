#ifndef ENGINEMAIN_H
#define ENGINEMAIN_H

#include "StdString.h"
#include "StdFileName.h"
#include "StdDynArray.h"
#include "ShellInclude.h"

class TConsoleInterface;
class TImage;

class TEngineGameDataShare
{
public:
	TArray<TString> dBug;
};

class TGameManagerImplementation : public TGameManager
{
public:
	void AddConstants();
	TGameManagerImplementation(int argc, const char** argv, const char* pForcedRoot);
	virtual ~TGameManagerImplementation();
	virtual bool Load(bool firstTime, bool firstTimeLoad);
	virtual bool Unload(bool done);
	virtual bool Activate(bool pActive);
	virtual bool Pause(bool pEnterMode);
	virtual bool Frame();
	virtual bool ReportBug(const char* pMessage);
	virtual void RemoteKey(char cKey);
	virtual bool Fullscreen();
	virtual TString GetParameterList();
	virtual bool MapSet(const TFileName& name);

	static bool PlayMovieCallback();
	static bool PlayMovieSubtitlesCallback(int frame);
	static void PlayMovieCallbackInit();
	void ProcessRemoteInput();
	static bool s_movieSkipped;
	static float s_movieElapsed;
	static unsigned int s_movieTimeMarker;


















	virtual float GetElapsed() { return timerFrameElapsed; }




	virtual TArray<TString>& GetCurrentParameterList() { return dParameters; }

	TEngineGameDataShare dataShare;
	unsigned int frameNumber;
	unsigned char killPlayingMovie;
	unsigned char clearBackBufferAtTransition;
	unsigned char active;
	unsigned char paused;
	unsigned char inWireframe;
	unsigned char startConsole;
	TString mapLogName;
	TImage* pImageSplash;
	void* imageSplash;
	TConsoleInterface* m_lpConsole;
	int preferredWindowRes;
	int preferredWindowRes_height;
	int preferredFullscreenRes;
	int preferredBitDepth;
	int initModeWidth;
	int initModeHeight;
	unsigned int previousFrameMiliseconds;
	float timerFrameElapsed;
	float timerFramePrevElapsedInput;
	unsigned char firstFrame;
	TFileName dirExe;
	TArray<TString> dParameters;
};

#include "EGInterface.h"


class TStaticParams
{
public:
	TStaticParams()
	{
		pMathLib = 0;
		pDataShare = 0;
		pVersion_Name = 0;
		pVersion_SubString = 0;
		version_major = 1;
		version_minor = 0;
		movie_firstTime = false;
		for (int i = 0; i < 11; ++i)
			warnCategories[i] = true;
		strRenderDriver.Set("D3D");
		streamingMemoryScale = 2.4f;
	}
	TString rootDir;
	TString rpeCopyDir;
	TString strRenderDriver;
	TString strLevelName;
	TString strLoadingParams;
	TString pSound3DDevice;
	TString executableName;
	TString profile;
	TString execParams;
	bool remoteDebug;
	bool disableMoviePlayer;
	bool killMovieWhenLoadingDone;
	bool allowUserSkipMovie;
	bool allowGameSkipMovie;
	TString movie_listPlayed;
	unsigned char movie_firstTime;
	bool skipIntroMovie;
	bool playLicenseMovie;
	bool detectDirectLaunch;
	bool logStaticManagerMeshes;
	bool disableKatmai;
	bool fullScreen;
	bool soundEnabled;
	bool audioDiagnosticsEnabled;
	bool dialogueEnabled;
	int antiAlias;
	bool quit;
	bool vsync;
	bool logBones;
	bool forceBumpMapping;
	bool forceVolumeTextures;
	bool noLog;
	bool logLock;
	bool logAnims;
	bool logResourceLocks;
	bool logSounds;
	bool packList;
	bool debugAnims;
	bool enableStreaming;
	bool enableCineStreaming;
	bool emulateStreaming;
	bool measureStreamingUsage;
	float streamingMemoryScale;
	float streamingGlobalBudget;
	int vidRes;
	bool useWidescreen;
	TString screenFadeColor;
	float screenFadeTime;
	TString gameName;
	int spawnIndex;
	int playerMesh;
	int preferredWindowRes;
	int preferredFullscreenRes;
	int preferredBitDepth;
	int idxMemoryUnit;
	int idxController;
	int variations;
	int cheatsEnabled;
	int resurrected;
	int maxActiveCharacter;
	unsigned int checkpoint;
	float timeSinceInput;
	TString levelName;
	TString toolDesc;
	TString toolData;
	TString strPlayerName;
	TString sessionName;
	TString objective;
	TString strPreviousLevelName;
	TString resourceManagerLoad;
	TString packfileName;
	bool sessionLoad;
	bool bLoadInventory;
	bool bResetHealth;
	bool inToolMode;
	bool disableNPC;
	bool cutScene;
	bool minimizeWarnings;
	unsigned char warnCategories[11];
	bool logLoad;
	bool logClassUsage;
	int precacheCharacters;
	bool delayInit;
	bool assertScriptErrors;
	bool dumpStrings;
	bool makePrecacheItemsList;
	bool usePrecacheItemsList;
	bool dumpData;
	bool logTransitions;
	bool bindAllAnims;
	bool optionalSequences;
	bool logMemory;
	bool logFramerate;
	bool logPS2emissionMesh;
	bool logXML;
	bool logMaterialDescriptors;
	bool preserveLogFile;
	bool precachePickups;
	bool logPrecachePickups;
	bool noControl;
	bool cinematicCaptureMode;
	float cinematicCaptureFrameTime;
	int cinematicCaptureScreenHeight;
	int nextmap;
	TIF_Math* pMathLib;
	TEngineGameDataShare* pDataShare;
	bool preserveBackBuffer;
	bool allowSkippableLevelIntroMovies;
	bool useSelectScreen;
	bool logMusic;
	bool logMusicPerLevel;
	bool allowEnglishAudioOption;
	bool allowHighestResolutionSettings;
	bool subTitles;
	TString spawnEntities;
	TString strLanguage_text;
	TString strLanguage_audio;
	int debugInputStream1;
	int debugInputStream2;
	int setPackMode;
	char* pVersion_Name;
	char* pVersion_SubString;
	int version_major;
	int version_minor;
	float attractTriggerTime;
	float demoTimeout;
	float movieVolume;
	float demoTimeTotal;
	bool autoSave;
	bool toShellWhenDone;
	unsigned int restrictorSeed;
	TString loadScreenPrefix;
	float objRampLow;
	float objRampHigh;
	float tileRampLow;
	float tileRampHigh;
	float objLightFactor;
	float tileLightFactor;
	bool soundCompensation;
	int vsyncInterval;
	bool startPaused;
	TString precacheMusic;
	int restrictorGroup;
	bool milesSound;
	bool funcTimer;
	int funcTimerFrames;
	bool autoSkipMovies;
};

class TMovieCallbacks
{
public:
	bool (*m_pSubtitles)(int);
	bool (*m_pMusic)(int);
	bool (*m_pInput)();

	TMovieCallbacks() : m_pSubtitles(0), m_pMusic(0), m_pInput(0) {}
};

// EngineScript.cpp
void ScriptInit(const TString& scriptName);
void ScriptTerm();
bool ScriptUpdate(float elapsed, bool isActive);

// ps2main.cpp
bool ShellPasteToClipboard(const TString&);
char* ShellGetAttractModeMoviePath();
void ShellQuit();
void ShellSetLogName(const TString&, bool, bool);
void ShellSetTitle(const TString&);
void ShellSetWindowSize(int, int);
void Dir_SetRoot(const char*);
void ShellSetLaunchParameterList(const TString& params);
void ShellChangedResolution();
void ShellGetWindowRectangle(TRectangle&);
bool ShellGetMemory(int&, int&);
void ShellAddPanicCondition(const TString&);

namespace StdMoviePlayer
{
	void SetVolume(float volume);
}

extern bool rootLocked;
bool RenderDisconnectLibrary(TIF_Render*);
void* ShellGetWindowHandle();
#endif
