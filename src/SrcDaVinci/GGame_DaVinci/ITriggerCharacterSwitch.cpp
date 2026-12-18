#include "ITriggerCharacterSwitch.h"
#include "InstanceManager.h"
#include "ICharacterDaVinci.h"


IMPLEMENT_INSTANCE(ITriggerCharacterSwitch, "ITrigger")

ITriggerCharacterSwitch::ITriggerCharacterSwitch()
{
}

void ITriggerCharacterSwitch::Prop_Serialize()
{
	ITrigger::Prop_Serialize();
}







void ITriggerCharacterSwitch::Trigger()
{
	ITrigger::Trigger();
	static_cast<IDaVinciCharacterManager*>(IDaVinciCharacterManager::GetSingleton())->SwitchToAllyCharacter();
}

void ITriggerCharacterSwitch::UnTrigger()
{
	ITrigger::UnTrigger();
}
