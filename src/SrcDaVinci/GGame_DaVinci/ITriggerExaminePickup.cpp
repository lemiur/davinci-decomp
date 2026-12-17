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

void ITriggerExaminePickup::Prop_Serialize()
{
	ITrigger::Prop_Serialize();

	__s_ITriggerExaminePickupScriptDef.Prop_AddDrp("Pickup", m_pickupId, 0, TGCoreInterface::GetGCoreInterface()->GetEntityIDPickupNames());
	__s_ITriggerExaminePickupScriptDef.Prop_AddBool("Trigger on open?", m_triggerOnOpen, 0);
}







void ITriggerExaminePickup::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }
