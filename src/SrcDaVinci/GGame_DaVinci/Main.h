#ifndef DAVINCI_MAIN_H
#define DAVINCI_MAIN_H

#include "Manager_Base.h"

class ICharacterDaVinci;

// Startup selects the shell map for mode zero. IDaVinciGameShell initializes in mode one.
enum EGameMode { GAMEMODE_Shell, GAMEMODE_Game };
enum TLevel { LEVEL_Unknown, LEVEL_M01, LEVEL_M02, LEVEL_M03, LEVEL_M04, LEVEL_M05, LEVEL_M06, LEVEL_M07, LEVEL_M08, LEVEL_M09, LEVEL_M10, LEVEL_M11, LEVEL_Count };
class TManager_DaVinci : public TManager_Base
{
public:
	TManager_DaVinci();
	static EGameMode m_gameMode;
	static void PlayOutroMovie(const char* outroMovie);
	void PauseGameplay(bool pause, ICharacterDaVinci* except);

	bool m_loadingCheckpoint;
	bool m_aiDisabledCache;
	int m_aiDisabledCounter;
	float m_timeElapsed;
	TArray<int> m_pausedObjects;
	static TManager_DaVinci* m_pInstance;
	static TLevel m_level;

































	virtual ~TManager_DaVinci();
	virtual void Startup(TStartupParameters& params);
	virtual void PreShutdown();
	virtual void Shutdown();
	virtual void Map_PreLoad();
	virtual void Map_ManageInstances(TMapSetParameters&);
	virtual void Map_InstancesSet(TMapSetParameters& params);
	virtual void Map_Loaded(TMapSetParameters&);
	virtual void Map_PreInitInLevel();
	virtual void Map_PostInitInLevel();
	virtual void Map_PostInit();
	virtual void Map_PreUnload() { }
	virtual void Map_Unloaded();
	virtual void Map_Completed();
	virtual void Map_Ended();
	virtual void Frame_Enter(float& elapsed);
	virtual void Frame_PreRender();
	virtual void Frame_Render();
	virtual void Frame_PostRender();
	virtual void Frame_Cleanup();
	virtual void Frame_Tick(float);
};

#endif
