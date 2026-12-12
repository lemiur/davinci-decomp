#include "ITriggerVDB.h"
#include "InstanceManager.h"
IMPLEMENT_INSTANCE(ITriggerVDB, "ITrigger")






bool ITriggerVDB::Init()
{
	return ITrigger::Init();
}




void ITriggerVDB::Trigger() { }

void ITriggerVDB::Prop_Serialize()
{
	ITrigger::Prop_Serialize();
}
