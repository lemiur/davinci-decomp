#include "IBehaviorEnabler.h"
#include "InstanceManager.h"
#include "ICharacterDaVinci.h"








IMPLEMENT_INSTANCE(IBehaviorEnabler, "ITriggerBound")

IBehaviorEnabler::IBehaviorEnabler()
{
	managerFlags |= 0x40;
	m_behaviorFlags = 0;
}
bool IBehaviorEnabler::Init()
{
	m_behaviorOptions[0] = !(m_behaviorFlags & 0x1);
	m_behaviorOptions[1] = !(m_behaviorFlags & 0x2);
	m_behaviorOptions[2] = !(m_behaviorFlags & 0x4);
	m_behaviorOptions[3] = !(m_behaviorFlags & 0x8);
	m_behaviorOptions[4] = !(m_behaviorFlags & 0x10);
	m_behaviorOptions[5] = !(m_behaviorFlags & 0x20);
	m_behaviorOptions[6] = !(m_behaviorFlags & 0x40);
	return ITriggerBound::Init();
}

void IBehaviorEnabler::Prop_Serialize()
{
	ITriggerBound::Prop_Serialize();
	__s_IBehaviorEnablerScriptDef._fl_Prop_AddFlg_Begin("Behavior Options", m_behaviorFlags, 0, "IBehaviorEnabler.cpp", __LINE__);
	__s_IBehaviorEnablerScriptDef.Prop_AddFlgBit("Disable Sneak?", m_behaviorFlags, 0, 0x1);
	__s_IBehaviorEnablerScriptDef.Prop_AddFlgBit("Disable Attack?", m_behaviorFlags, 0, 0x2);
	__s_IBehaviorEnablerScriptDef.Prop_AddFlgBit("Disable Run?", m_behaviorFlags, 0, 0x4);
	__s_IBehaviorEnablerScriptDef.Prop_AddFlgBit("Disable go into First Person?", m_behaviorFlags, 0, 0x8);
	__s_IBehaviorEnablerScriptDef.Prop_AddFlgBit("Disable open Inventory?", m_behaviorFlags, 0, 0x10);
	__s_IBehaviorEnablerScriptDef.Prop_AddFlgBit("Disable open Visual Database?", m_behaviorFlags, 0, 0x20);
	__s_IBehaviorEnablerScriptDef.Prop_AddFlgBit("Disable Stealth Tap?", m_behaviorFlags, 0, 0x40);
	__s_IBehaviorEnablerScriptDef.Prop_AddFlg_End();

}






void IBehaviorEnabler::Event_Touch(const TEventParams_Touch& params)
{
	ITriggerBound::Event_Touch(params);
	ICharacterDaVinci* pPlayer = rtti_cast<ICharacterDaVinci>(TGO::GetPlayer());
	if (params.m_pObject == pPlayer)
	{
		pPlayer->m_behaviorTriggers.Add(this);
	}
}

void IBehaviorEnabler::Event_UnTouch(const TEventParams_UnTouch& params)
{
	ITriggerBound::Event_UnTouch(params);
	ICharacterDaVinci* pPlayer = rtti_cast<ICharacterDaVinci>(TGO::GetPlayer());
	if (params.m_pObject == pPlayer)
	{
		pPlayer->m_behaviorTriggers.Remove(pPlayer->m_behaviorTriggers.Idx(this));
	}
}
