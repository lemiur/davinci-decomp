#include "ITriggerCharacterSwitch.h"
#include "InstanceManager.h"



IMPLEMENT_INSTANCE(ITriggerCharacterSwitch, "ITrigger")

ITriggerCharacterSwitch::ITriggerCharacterSwitch()
{
}

void ITriggerCharacterSwitch::Prop_Serialize()
{
	ITrigger::Prop_Serialize();
}







// UNWRITTEN: void ITriggerCharacterSwitch::Trigger()
// {


// }

void ITriggerCharacterSwitch::UnTrigger()
{
	ITrigger::UnTrigger();
}
