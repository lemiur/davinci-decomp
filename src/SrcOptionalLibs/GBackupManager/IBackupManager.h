#ifndef IBACKUPMANAGER_H
#define IBACKUPMANAGER_H
#include "IEntity.h"
#include "StdDynArray.h"
#include "StdRtti.h"

class IBackupManager;
class ICharacter;
class IObject;
class IBackupPoint;
class IPatrolNode;
class IDoorOpener;
class ITrigger;
class TScriptDef;

class TBackupCharacter
{
public:
	TBackupCharacter();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void SerializeProperties(TArchive& aArchive);
	void Init();
	void Spawn();

	bool m_IsNotATemplate;
	int m_State;
	int m_SharedTemplateIndex;
	int m_TemplateSize;
	unsigned char* m_pTemplateData;
	int m_CharacterId;
	ICharacter* m_pCharacter;
	ICharacter* m_pTemplateCharacter;
	IObject* m_pActiveStartingPosition;
	IBackupPoint* m_pActiveGhostBackupPoint;
	IBackupPoint* m_pBackupPoint;
	IPatrolNode* m_pPatrolPoint;
	IDoorOpener* m_pDoorOpener;
	TArray<IObject*> m_dStartingPositions;
	TArray<IBackupPoint*> m_dGhostBackupPoints;
	TArray<ITrigger*> m_dTriggeredByList;
	TTypeInfoPrim m_TypeInfo;
	bool m_WasGhosted;
};


class IBackupManager : public IEntity
{
public:
	IBackupManager();
	PROPERTY_RTTI(IBackupManager, IEntity) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IBackupManager();
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);

	void RunDelayedCallForBackup();
	void CallForBackup(ICharacter* pCaller);
	void RecallBackup();
	void TickActive();
	void TickRecallBackup();
	void Deactivate();
	bool CanCallForBackup();

private:
	enum { ACTIVE = 8 };
	bool IsActive() const { return (managerFlags & ACTIVE) ? true : false; }

	bool m_OnlyOnce;
	bool m_BackupWasCalled;
	bool m_PlayersPositionIsKnown;
	bool m_DeleteAll;
	float m_TimeToSearch;
	float m_Timer;
	float m_DelayBeforeBackup;
	float m_DelayTimer;
	int m_NumberOfSearchingCharacters;
	int m_NumberOfLivingCharacters;
	int m_BackupManagerState;
	TArray<IObject*> m_dTriggerWhenBackupCalled;
	TArray<IObject*> m_dTriggerWhenBackupRecalled;
	TArray<TBackupCharacter> m_dBackupList;
	TArray<IBackupManager*> m_dBUMList;
	TArray<int> m_dCallForBackupCharacterList;
	bool m_bForceCallForBackup;
	TArray<IObject*> m_dTriggerWhenAllBackupDead;
	int m_TotalBackupCharsPerCall;
};

#endif
