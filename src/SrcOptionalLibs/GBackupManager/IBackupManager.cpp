#include "IBackupManager.h"
#include "InstanceManager.h"
#include <algorithm>
// Stand in for the property list's AddItem.
template void detail::TArrayImpl<TBackupCharacter>::Add<const TBackupCharacter*>(const TBackupCharacter*, const TBackupCharacter*);














#define IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }



IMPLEMENT_SCRIPT(IBackupManager, IEntity)















class TBackupManagerInit
{
public:
	TBackupManagerInit(IBackupManager* manager, TArray<TBackupCharacter>& list) : m_pBackupManager(manager), m_dBackupList(list) {}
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


template<class T, class Predicate>
static inline void RemoveIf(TArray<T>& list, Predicate pred)
{
	list.Erase(std::remove_if(list.Begin(), list.End(), pred), list.End());
}






IBackupManager::IBackupManager() // NONMATCHING: needs out-of-line IEntity constructor in IEntity.h
	: m_OnlyOnce(true),
	  m_BackupWasCalled(false),
	  m_PlayersPositionIsKnown(false),
	  m_DeleteAll(false),
	  m_TimeToSearch(60.0f),
	  m_Timer(0.0f),
	  m_DelayBeforeBackup(0.0f),
	  m_DelayTimer(0.0f),
	  m_NumberOfSearchingCharacters(0),
	  m_NumberOfLivingCharacters(0),
	  m_BackupManagerState(1),
	  m_bForceCallForBackup(false),
	  m_TotalBackupCharsPerCall(0)
{

}





IBackupManager::~IBackupManager() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and backup array cleanup inlining
{
}

























































// UNWRITTEN: void IBackupManager::Prop_Serialize() // NONMATCHING: needs TScriptDef property registration in InstanceManager.h
// {




































// }





void IBackupManager::SerializeProperties(TArchive& aArchive)
{
	IEntity::SerializeProperties(aArchive);

	for (int i = 0, Count = m_dBackupList.Length(); i < Count; ++i)
		m_dBackupList[i].SerializeProperties(aArchive);
}





bool IBackupManager::Init()
{
	if (!IEntity::Init())
		return false;


	RemoveIf(m_dBackupList, TBackupManagerInit(this, m_dBackupList));

	return true;
}





// UNWRITTEN: void IBackupManager::Tick(const TGTickParams& params) // NONMATCHING: needs TGTickParams definition and IObject::SendTrigger in game core
// {
//   int i;
//   int Count;
















































// }





void IBackupManager::Trigger() // NONMATCHING: inlined CallForBackup needs IObject::SetManagerFlags in IObject.h
{
	if (!CanCallForBackup())
		return;

	m_DeleteAll = false;
	m_bForceCallForBackup = true;
	CallForBackup(0);
}





void IBackupManager::UnTrigger()
{
	m_dCallForBackupCharacterList.Clear();

	m_DeleteAll = true;
	RecallBackup();
}







// UNWRITTEN: void IBackupManager::RunDelayedCallForBackup() // NONMATCHING: needs TAI::Enemy and ITrigger::RemoveFromTriggeredByList in game core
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





// UNWRITTEN: void IBackupManager::CallForBackup(ICharacter* pCaller) // NONMATCHING: needs IObject::SetManagerFlags in IObject.h
// {












// }





// UNWRITTEN: void IBackupManager::RecallBackup() // NONMATCHING: needs ITrigger::RemoveFromTriggeredByList and IObject::SendTrigger in game core
// {
//   int id;
//   ICharacter* pCaller;
//   TBackupCharacter* ArrayIndex;
//   TBackupCharacter* ArrayEnd;
//   TBackupCharacter& BackupInfo;
//   int i;
//   int Count;


























































// }





// UNWRITTEN: void IBackupManager::TickActive() // NONMATCHING: needs ITrigger::RemoveFromTriggeredByList and TAI::Enemy in game core
// {
//   TEventParams_HearNoise params;
//   TBackupCharacter* ArrayIndex;
//   TBackupCharacter* ArrayEnd;
//   TBackupCharacter& BackupInfo;
//   TAI* pAI;















































































// }




// UNWRITTEN: void IBackupManager::TickRecallBackup() // NONMATCHING: needs ITrigger::RemoveFromTriggeredByList and ICharacter::GetPrimaryBoundHeight in game core
// {
//   TBackupCharacter* ArrayIndex;
//   TBackupCharacter* ArrayEnd;
//   int ActiveCount;
//   TBackupCharacter& BackupInfo;
//   TAI* pAI;





























































































// }





// UNWRITTEN: void IBackupManager::Deactivate() // NONMATCHING: needs ITrigger::RemoveFromTriggeredByList and IObject::SetManagerFlags in game core
// {
//   TBackupCharacter* ArrayIndex;
//   TBackupCharacter* ArrayEnd;
//   TBackupCharacter& BackupInfo;
//   ICharacter* pCharacter;
























// }

















bool IBackupManager::CanCallForBackup()
{
	if (m_OnlyOnce && m_BackupWasCalled)
		return false;


	IBackupManager** ArrayIndex = m_dBUMList.Begin(), **ArrayEnd = m_dBUMList.End();

	for (; ArrayIndex != ArrayEnd; ++ArrayIndex)
	{

		if ((*ArrayIndex)->IsActive())
			return false;
	}

	return true;
}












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





// UNWRITTEN: void TBackupCharacter::Init() // NONMATCHING: needs IBackupPoint and ICharacter members in game core
// {
//   int i;






















// }




// UNWRITTEN: void TBackupCharacter::Spawn() // NONMATCHING: needs ITrigger::AddToTriggeredByList and TGO spawn interfaces in game core
// {
//   IObject* pObject;






























// }
