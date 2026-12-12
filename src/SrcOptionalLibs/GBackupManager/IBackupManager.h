#ifndef IBACKUPMANAGER_H
#define IBACKUPMANAGER_H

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






// UNWRITTEN: /* static */ TTypeInfoPrim IBackupManager::GetRTTI() { } // NONMATCHING: needs IEntity in IEntity.h

#endif
