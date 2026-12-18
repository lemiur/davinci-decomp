#include "ITriggerAction.h"
#include "InstanceManager.h"
#include "ICharacterDaVinci.h"
IMPLEMENT_INSTANCE(ITriggerAction, "ITrigger")




ITriggerAction::ITriggerAction()
{
	m_character = 0;
	m_characterID = 0;
	m_actionType = 0;
}

bool ITriggerAction::Init()
{
	if (m_character)
		m_characterID = m_character->GetID();

	return ITrigger::Init();
}

void ITriggerAction::Trigger()
{
	if (m_actionType == m_curActionType && (!m_character || m_curCharacter->GetID() == m_characterID))
	{
		ITrigger::Trigger();
	}
}

void ITriggerAction::Prop_Serialize() // NONMATCHING: 81/83, the two IsPODTag<0> stack slots of the TArray destructors (sp+104, sp+108) are swapped
{
	ITrigger::Prop_Serialize();

	TArray<const char*> actionType;
	actionType.Add("Distract");
	actionType.Add("Begin Drag");
	actionType.Add("Knock Out");

	__s_ITriggerActionScriptDef.Prop_AddDrp("Action Type", m_actionType, 0, actionType)->nSlayEdPropType = 2;
	__s_ITriggerActionScriptDef.Prop_AddInst<ICharacterDaVinci>("Character", m_character, 0);
}










/* static */ void ITriggerAction::TriggerAll(ITriggerAction::ActionType actionType, int characterID)
{
	m_curCharacter = rtti_cast<ICharacterDaVinci>(TGO::GetObject(characterID));
	m_curActionType = actionType;
	TArray<IObject*> triggers;
	TGO::List_GetNearObject(triggers, TProximity(), &__s_ITriggerActionScriptDef, false, (unsigned int)-1, false);

	for (int i = 0; i < triggers.Length(); i++)
	{
		IObject::GlobalSendTrigger(triggers[i], false, 0, false, 0, false);
	}
}

ICharacterDaVinci* ITriggerAction::m_curCharacter = 0;
unsigned int ITriggerAction::m_curActionType = 0;
