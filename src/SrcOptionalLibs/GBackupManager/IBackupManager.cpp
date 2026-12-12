#include "IBackupManager.h"

// Stand in for the property list's AddItem and the manager's backup array.
template class TArray<TBackupCharacter>;
template void detail::TArrayImpl<TBackupCharacter>::Add<const TBackupCharacter*>(const TBackupCharacter*, const TBackupCharacter*);






















// UNWRITTEN: char* IBackupManager::GetScriptName() const { } // NONMATCHING: needs IEntity in IEntity.h
















class TBackupManagerInit
{
public:
	IBackupManager* m_pBackupManager;
	TArray<TBackupCharacter>& m_dBackupList;
	bool operator()(TBackupCharacter& BackupInfo);
};
bool TBackupManagerInit::operator()(TBackupCharacter& BackupInfo)
{


	if (BackupInfo.m_SharedTemplateIndex >= 0)
	{
		TBackupCharacter& shared = m_dBackupList[BackupInfo.m_SharedTemplateIndex];
		BackupInfo.m_pTemplateCharacter = shared.m_pTemplateCharacter;
		BackupInfo.m_pTemplateData = shared.m_pTemplateData;
		BackupInfo.m_TemplateSize = shared.m_TemplateSize;
	}




	if (!BackupInfo.m_pTemplateCharacter)
	{




		return true;
	}



	if (!BackupInfo.m_IsNotATemplate && BackupInfo.m_dStartingPositions.IsEmpty())
	{

		return true;
	}

	BackupInfo.Init();

	return false;
}













// UNWRITTEN: IBackupManager::IBackupManager() // NONMATCHING: needs IEntity in IEntity.h
// {














// }





// UNWRITTEN: IBackupManager::~IBackupManager() // NONMATCHING: needs IEntity in IEntity.h
// {
// }

























































// UNWRITTEN: void IBackupManager::Prop_Serialize() // NONMATCHING: needs IEntity in IEntity.h
// {




































// }





// UNWRITTEN: void IBackupManager::SerializeProperties(TArchive& aArchive) // NONMATCHING: needs IEntity in IEntity.h
// {
//   int i;
//   int Count;


// }





// UNWRITTEN: unsigned char IBackupManager::Init() // NONMATCHING: needs IEntity in IEntity.h
// {







// }





// UNWRITTEN: void IBackupManager::Tick(const TGTickParams& params) // NONMATCHING: needs IEntity in IEntity.h
// {
//   int i;
//   int Count;
















































// }





// UNWRITTEN: void IBackupManager::Trigger() // NONMATCHING: needs IEntity in IEntity.h
// {






// }





// UNWRITTEN: void IBackupManager::UnTrigger() // NONMATCHING: needs IEntity in IEntity.h
// {




// }







// UNWRITTEN: void IBackupManager::RunDelayedCallForBackup() // NONMATCHING: needs IEntity in IEntity.h
// {
//   ICharacter* pCaller;
//   TEventParams_BackupCalled params;
//   TBackupCharacter* ArrayIndex;
//   TBackupCharacter* ArrayEnd;
//   int i;
//   TBackupCharacter& BackupInfo;
//   ICharacter* pCharacter;
//   int i;
//   int i;
//   int Count;











































































































































// }





// UNWRITTEN: void IBackupManager::CallForBackup(ICharacter* pCaller) // NONMATCHING: needs IEntity in IEntity.h
// {












// }





// UNWRITTEN: void IBackupManager::RecallBackup() // NONMATCHING: needs IEntity in IEntity.h
// {
//   int id;
//   ICharacter* pCaller;
//   TBackupCharacter* ArrayIndex;
//   TBackupCharacter* ArrayEnd;
//   TBackupCharacter& BackupInfo;
//   int i;
//   int Count;


























































// }





// UNWRITTEN: void IBackupManager::TickActive() // NONMATCHING: needs IEntity in IEntity.h
// {
//   TEventParams_HearNoise params;
//   TBackupCharacter* ArrayIndex;
//   TBackupCharacter* ArrayEnd;
//   TBackupCharacter& BackupInfo;
//   TAI* pAI;















































































// }




// UNWRITTEN: void IBackupManager::TickRecallBackup() // NONMATCHING: needs IEntity in IEntity.h
// {
//   TBackupCharacter* ArrayIndex;
//   TBackupCharacter* ArrayEnd;
//   int ActiveCount;
//   TBackupCharacter& BackupInfo;
//   TAI* pAI;





























































































// }





// UNWRITTEN: void IBackupManager::Deactivate() // NONMATCHING: needs IEntity in IEntity.h
// {
//   TBackupCharacter* ArrayIndex;
//   TBackupCharacter* ArrayEnd;
//   TBackupCharacter& BackupInfo;
//   ICharacter* pCharacter;
























// }

















// UNWRITTEN: unsigned char IBackupManager::CanCallForBackup() // NONMATCHING: needs IEntity in IEntity.h
// {
//   IBackupManager** ArrayIndex;
//   IBackupManager** ArrayEnd;












// }












TBackupCharacter::TBackupCharacter()
	: m_IsNotATemplate(false),
	  m_State(1),
	  m_SharedTemplateIndex(-1),
	  m_TemplateSize(0),
	  m_pTemplateData(0),
	  m_CharacterId(0),
	  m_pCharacter(0),
	  m_pTemplateCharacter(0),
	  m_pActiveStartingPosition(0),
	  m_pActiveGhostBackupPoint(0),
	  m_pBackupPoint(0),
	  m_pPatrolPoint(0),
	  m_pDoorOpener(0),
	  m_TypeInfo(TTypeInfoPrim()),
	  m_WasGhosted(false)
{

}











































// UNWRITTEN: void TBackupCharacter::Prop_Serialize(TScriptDef* pScriptDef) // NONMATCHING: needs TScriptDef property functions in InstanceManager.h
// {
//   TArray focusTypes;

































// }





// UNWRITTEN: void TBackupCharacter::SerializeProperties(TArchive& aArchive) // NONMATCHING: needs TInstanceManager::GetInstanceData in InstanceManager.h
// {







































// }





// UNWRITTEN: void TBackupCharacter::Init() // NONMATCHING: needs ICharacter in ICharacter.h and TGO spawn interfaces in game core
// {
//   int i;






















// }




// UNWRITTEN: void TBackupCharacter::Spawn() // NONMATCHING: needs ICharacter in ICharacter.h and TGO spawn interfaces in game core
// {
//   IObject* pObject;






























// }
