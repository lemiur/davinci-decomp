#include "ITriggerExaminePickup.h"
#include "InstanceManager.h"
IMPLEMENT_OBJECT(ITriggerExaminePickup, ITrigger)

ITriggerExaminePickup::ITriggerExaminePickup()
{
	m_pickupId = 0;
	m_triggerOnOpen = false;
}

bool ITriggerExaminePickup::Init()
{
	return ITrigger::Init();
}

void ITriggerExaminePickup::Trigger()
{
	ITrigger::Trigger();
}


void ITriggerExaminePickup::UnTrigger()
{
	ITrigger::UnTrigger();
}

// UNWRITTEN: void ITriggerExaminePickup::Prop_Serialize()
// {




// }







void ITriggerExaminePickup::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }
