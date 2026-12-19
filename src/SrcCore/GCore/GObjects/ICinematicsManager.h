#ifndef ICINEMATICSMANAGER_H
#define ICINEMATICSMANAGER_H

#include "IEntity.h"
#include "bindstrings.h"
#include "StdSortedArray.h"

class ICutscene;
class IStreamedCinematicManager;

// TCineEventInfo -- One entry in the cinematics event log.
struct TCineEventInfo
{
	enum EVENTTYPE
	{
		CE_Cutscene = 0,
		CE_Start = 1,
		CE_Stop = 2,
		CE_Event = 3,
		CE_Adjust = 4
	};

	EVENTTYPE nType;
	TString strDesc;
	float fTimeSince;

	TCineEventInfo() : fTimeSince(0.0f) {}
};

// TCinematicInfo -- What the manager keeps about each object playing a cinematic.
struct TCinematicInfo
{
	bool bRunningBeforeCurrentCutscene;

	TCinematicInfo() : bRunningBeforeCurrentCutscene(false) {}
};

// CM_FADESTATE -- Which way the cutscene fade is running.
enum CM_FADESTATE { FS_None, FS_Out, FS_In };

// ICinematicsManager -- Tracks the objects playing cinematics and runs cutscenes.


struct ICinematicsManager : public IEntity
{
	PROPERTY_RTTI(ICinematicsManager, IEntity) virtual bool IsEditorType() const { return false; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static IInstance* GetSingleton();

	ICinematicsManager();
	virtual bool Init();
	virtual void CleanupSingleton();
	virtual void Tick(const TGTickParams& params);

	virtual void AddObject(IObject* pNew);
	virtual void RemoveObject(IObject* pObject);
	void AddStreamedCinematic(IStreamedCinematicManager* pCine);
	void RemoveStreamedCinematic(IStreamedCinematicManager* pCine);

	virtual void RegisterCutscene(ICutscene* pCutscene);
	virtual bool GetCutsceneList(TArray<ICutscene*>& dCutscene);

	// The objects playing cinematics, with what is known about each.
	virtual void GetCinematicsInfo(TArraySorted<TCinematicInfo, IObject*>& dInfo) { dInfo.Add(m_dInfo); }
	virtual void GetActiveCinematicObjects(TArray<IObject*>& dObjects);
	virtual void AddCutsceneUntriggerItems(TArray<IObject*>& dObjects);

	virtual void Event_CutsceneStart(ICutscene* pCutscene);
	virtual void Event_CutsceneStop(ICutscene* pCutscene);

	// While paused, only the cinematics that were running before the current cutscene keep playing.
	virtual bool Pause(bool bPause);

	virtual bool IsPaused() { return m_bPaused; }
	virtual bool IsPaused(IObject* pObject);

	// Logging hooks, empty in this build.
	virtual void _LogEvent() {}
	virtual void _LogObjEvent() {}
	virtual void GetEventList(const TArray<TCineEventInfo>*& pdEvent);

	virtual bool DoesUserWantToSkip();
	virtual bool IsSkipCommandOn();
	virtual COMMAND GetSkipCommand();
	bool IsCutsceneSkippable() const;







	// The fade run after a skipped cutscene.
	virtual CM_FADESTATE GetFadeState() { return m_nFadeState; }

protected:
	virtual void AddEvent(TCineEventInfo& aEvent);

	bool m_drawScreenFilter;
	TArray<ICutscene*> m_dCutscene;
	TArray<IStreamedCinematicManager*> m_playingStreamedCinematics;
	TArraySorted<TCinematicInfo, IObject*> m_dInfo;
	bool m_bPaused;
	TArray<IObject*> m_dUntriggerAtEndOfCutscene;
	TArray<TCineEventInfo> m_dEvent;
	CM_FADESTATE m_nFadeState;
	float m_fCurrentCutsceneElapsed;
	float m_fFadeTimeLeft;
	bool m_bSkipCutsceneThisTick;
	bool m_bSkipCommandOnLastTick;
};

#endif
