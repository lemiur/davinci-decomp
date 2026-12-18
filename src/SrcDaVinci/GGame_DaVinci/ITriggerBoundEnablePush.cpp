#include "ITriggerBoundEnablePush.h"
#include "InstanceManager.h"




IMPLEMENT_INSTANCE(ITriggerBoundEnablePush, "ITriggerBound")
ITriggerBoundEnablePush::ITriggerBoundEnablePush()
	: m_bEnablePushOnEnter(true), m_bEnablePushOnExit(false)
{
}

void ITriggerBoundEnablePush::Prop_Serialize()
{
	ITriggerBound::Prop_Serialize();

	__s_ITriggerBoundEnablePushScriptDef.Prop_AddBool("Enable Push on Enter", m_bEnablePushOnEnter, 0);
	__s_ITriggerBoundEnablePushScriptDef.Prop_AddBool("Enable Push on Exit", m_bEnablePushOnExit, 0);
}

// void ITriggerBoundEnablePush::Event_Touch(const TEventParams_Touch& params) // NONMATCHING: needs ICharacter::m_bCharacterPushEnabled and complete ICharacter virtual layout in ICharacter.h
// {
//   ICharacter* pPlayer;











// }

// void ITriggerBoundEnablePush::Event_UnTouch(const TEventParams_UnTouch& params) // NONMATCHING: needs ICharacter::m_bCharacterPushEnabled and complete ICharacter virtual layout in ICharacter.h
// {
//   ICharacter* pPlayer;











// }
