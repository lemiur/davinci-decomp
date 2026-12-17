#include "ITriggerAlertness.h"
#include "InstanceManager.h"
#include "ICharacter.h"


IMPLEMENT_INSTANCE(ITriggerAlertness, "IEntity")
ITriggerAlertness::ITriggerAlertness()
	: m_DesiredAlertness(0)
{
}

ITriggerAlertness::~ITriggerAlertness() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}

void ITriggerAlertness::Prop_Serialize()
{
	IObject::Prop_Serialize();


	char* pDescAlertness[8] = { "None", "Look", "Inquire", "Inquire Area", "Defensive", "Threaten", "Attack", 0 };











	__s_ITriggerAlertnessScriptDef.Prop_AddInstList("Characters", m_TargetCharacters, 8, 0);
	__s_ITriggerAlertnessScriptDef.Prop_AddDrp("Alertness Level", m_DesiredAlertness, 0, pDescAlertness);
}

void ITriggerAlertness::Trigger()
{
	IObject::Trigger();
	int i;
	for (i = 0; i < m_TargetCharacters.Length(); i++)
	{
		m_TargetCharacters[i]->SetAlertLevel(m_DesiredAlertness);
	}
}

void ITriggerAlertness::UnTrigger()
{
	IEntity::UnTrigger();
}
