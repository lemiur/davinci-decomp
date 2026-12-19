#ifndef ICINEMATICSMANAGER_H
#define ICINEMATICSMANAGER_H

#include "IEntity.h"
#include "bindstrings.h"

class ICutscene;
class TCinematicInfo;
class TCineEventInfo;
template <class T, class K> class TArraySorted;

// CM_FADESTATE -- Which way the cutscene fade is running.
enum CM_FADESTATE
{
	FS_None = 0,
	FS_Out = 1,
	FS_In = 2
};

// ICinematicsManager -- Tracks the objects playing cinematics and runs cutscenes.
class ICinematicsManager : public IEntity
{
public:
	static ICinematicsManager* GetSingleton();

	virtual void AddObject(IObject* pNew);
	virtual void RemoveObject(IObject* pObject);
	virtual void RegisterCutscene(ICutscene* pCutscene);
	virtual bool GetCutsceneList(TArray<ICutscene*>& dCutscene);
	virtual void GetCinematicsInfo(TArraySorted<TCinematicInfo, IObject*>& dInfo);
	virtual void GetActiveCinematicObjects(TArray<IObject*>& dObjects);
	virtual void AddCutsceneUntriggerItems(TArray<IObject*>& dObjects);
	virtual void Event_CutsceneStart(ICutscene* pCutscene);
	virtual void Event_CutsceneStop(ICutscene* pCutscene);
	virtual bool Pause(bool bPause);
	virtual bool IsPaused();
	virtual bool IsPaused(IObject* pObject);
	virtual void _LogEvent();
	virtual void _LogObjEvent();
	virtual void GetEventList(const TArray<TCineEventInfo>*& pdEvent);
	virtual bool DoesUserWantToSkip();
	virtual bool IsSkipCommandOn();
	virtual COMMAND GetSkipCommand();
	virtual CM_FADESTATE GetFadeState();
	virtual void AddEvent(TCineEventInfo& aEvent);
	// Instance members not yet reconstructed.
};

#endif
