#include "ITriggerHealth.h"
#include "InstanceManager.h"
#include "ICharacterDaVinci.h"
IMPLEMENT_INSTANCE(ITriggerHealth, "IEntity")

ITriggerHealth::ITriggerHealth()
{
	m_player = false;
	m_character = 0;
	m_amount = 100.0f;
}

void ITriggerHealth::Prop_Serialize()
{
	IObject::Prop_Serialize();
	__s_ITriggerHealthScriptDef.Prop_AddBool("Player?", m_player, 0)->nSlayEdPropType = 2;
	__s_ITriggerHealthScriptDef.Prop_AddInst<ICharacterDaVinci>("Character", m_character, 0)->nSlayEdPropType = 2;
	__s_ITriggerHealthScriptDef.Prop_AddFlt("Trigger Health", m_amount, 0, 0.0f, 1.0e38f)->nSlayEdPropType = 2;
}







void ITriggerHealth::Trigger() // NONMATCHING: needs ICharacter::Health_Change virtual declaration (slot 197) in ICharacter.h
{

	if (m_player)
	{
		ICharacterDaVinci* pCharacter = rtti_cast<ICharacterDaVinci>(TGO::GetPlayer());
		pCharacter->Health_Change(m_amount, false, 0);
	}
	else if (m_character)
	{
		m_character->Health_Change(m_amount, false, 0);
	}
}
