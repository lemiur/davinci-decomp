#include "ITriggerAlertness.h"
#include "InstanceManager.h"



IMPLEMENT_INSTANCE(ITriggerAlertness, "IEntity")
ITriggerAlertness::ITriggerAlertness()
	: m_DesiredAlertness(0)
{
}

ITriggerAlertness::~ITriggerAlertness() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}

// UNWRITTEN: void ITriggerAlertness::Prop_Serialize()
// {
//   char* pDescAlertness[8];
















// }

// UNWRITTEN: void ITriggerAlertness::Trigger()
// {
//   int i;





// }

void ITriggerAlertness::UnTrigger()
{
	IEntity::UnTrigger();
}
