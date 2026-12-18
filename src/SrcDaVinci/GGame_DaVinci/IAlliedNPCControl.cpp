#include "IAlliedNPCControl.h"
#include "InstanceManager.h"
#include "ICharacterDaVinci.h"
IMPLEMENT_INSTANCE(IAlliedNPCControl, "ITrigger")

IAlliedNPCControl::IAlliedNPCControl()
{
	m_pCharacter = 0;
	m_bAllowStayAbility = true;
	m_bAllowFollowAbility = true;
	m_bAllowCharacterSwitching = true;
}












void IAlliedNPCControl::Prop_Serialize()
{
	ITrigger::Prop_Serialize();

	__s_IAlliedNPCControlScriptDef.Prop_AddInst<ICharacterDaVinci>("Ally", m_pCharacter, 0);
	__s_IAlliedNPCControlScriptDef.Prop_AddBool("Allow stay ability", m_bAllowStayAbility, 0);
	__s_IAlliedNPCControlScriptDef.Prop_AddBool("Allow follow ability", m_bAllowFollowAbility, 0);
	__s_IAlliedNPCControlScriptDef.Prop_AddBool("Allow character switching", m_bAllowCharacterSwitching, 0);
}

// UNWRITTEN: void IAlliedNPCControl::Trigger() (needs ICharacterDaVinci::m_AIDataDaVinci, whose base ICharacter.h is incomplete: it copies the three bools into the ally at +0xdc0..+0xdc2)
// {











// }



void IAlliedNPCControl::SerializeProperties(TArchive& aArchive) { IObject::SerializeProperties(aArchive); }

