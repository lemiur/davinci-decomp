#include "ITriggerObjective.h"
#include "InstanceManager.h"
















IMPLEMENT_INSTANCE(ITriggerObjective, "ITrigger")




ITriggerObjective::ITriggerObjective()
{
	m_requiresTriggerToActivate = true;
	m_freezesGameWhileRendering = false;
	m_displayTime = 10.0f;
}


// UNWRITTEN: unsigned char ITriggerObjective::Init()
// {


















// }


// UNWRITTEN: void ITriggerObjective::Prop_Serialize()
// {






// }


// UNWRITTEN: void ITriggerObjective::Trigger()
// {
























// }

// UNWRITTEN: void ITriggerObjective::UnTrigger()
// {










// }





IMPLEMENT_SINGLETON(IObjectiveManager, IObject)



IObjectiveManager::IObjectiveManager()
{
	managerFlags |= MANAGER_SINGLETON;
	m_autoCheckpointSave = true;
}


// UNWRITTEN: IObjectiveManager::~IObjectiveManager()
// {
// }


// UNWRITTEN: unsigned char IObjectiveManager::Init()
// {
//   TString mapname;
//   char buffer[256];
//   int len;
//   int i;
//   TText pString;
//   TObjective data;






















// }


// UNWRITTEN: void IObjectiveManager::InitInLevel()
// {
//   TString msg;
//   int i;














// }





























// UNWRITTEN: unsigned char IObjectiveManager::SerializeSaveGame(TArchive& archive)
// {
//   int i;









// }




void IObjectiveManager::PostSerializeSaveGame() { }
