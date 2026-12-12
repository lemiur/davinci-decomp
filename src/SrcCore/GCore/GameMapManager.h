#ifndef GAMEMAPMANAGER_H
#define GAMEMAPMANAGER_H

#include "StdDynArray.h"
#include "StdTimer.h"
#include "StdString.h"
#include "StdMathVector.h"
#include "GameAPIScene.h"

class TPerformanceTracker
{
public:
	struct TNode
	{
		unsigned short m_averageFPS;
		unsigned short m_charCount;
		float m_timerTimes[TIMER_GROUP_COUNT];
	};

	bool enabled;
	bool alreadyLogged;
	float dFrameTime[256];
	int nFrameTime;
	float accumulateElapsed;
	float timeUnderTarget;
	float timeAboveTarget;
	TArray<TNode> dNode;

	void Frame(float elapsed);
	TPerformanceTracker();
	void LogOutput();
};

class TSurfaceManager;
class TGame;
class ILevelProperties;

class ISectorInfo;
class IObject;
class TLoadTimer
{
public:
	IObject* pObject;
	float elapsed;
};
class TGameMapManager
{
public:
	bool Queue_MapChange(const TString& name, bool, bool, const TString& message, bool ignoreSequencer);
	TGameMapManager();
	~TGameMapManager();
	bool Queue_MainMenu();
	void Frame_Finalize(TGame*);
	bool QueryName(TString& dst) const
	{
		dst = m_name;
		return m_isValid;
	}

	ISectorInfo* GetSectorInfo(int index) const
	{
		if (index < 0 || index >= m_dSectorInfo.Length() || !m_dSectorInfo[index])
			return 0;
		return m_dSectorInfo[index];
	}

	TPerformanceTracker m_performanceTracker;
	TArray<ISectorInfo*> m_dSectorInfo;
	ILevelProperties* m_pLevelProperties;
	TGameSceneInfo resScene;
	bool m_fJustLoadedMap;
	bool m_sameMap;
	bool m_outroPlayed;
	bool m_isValid;
	TString m_name;
	bool m_queueMainMenu;
	bool m_queueMapChange;
	TString m_queueMapChangeName;
	TString m_loadMessage;
	bool m_debugNextmap;
	TArray<TLoadTimer> m_dLoadTimeMesh;
};

#endif
