#include "idle.h"
#include "InstanceManager.h"














TAIIdle::TAIIdle(TAI* pAI, TAIBaseControllerInfo* pInfo) : TAIController(pAI, pInfo)
{
	m_defaultWeight = 10;
	m_movementSpeed = 0.6f;
}

// UNWRITTEN: float TAIIdle::MovementSpeed()
// Needs TAIController's virtual functions declared (it overrides one; Tick calls slots 60 and 61).






// UNWRITTEN: void TAIIdle::Tick(float elapsed)





























TAIIdleControllerInfo::TAIIdleControllerInfo()
{
	m_weight = 10;
}



void TAIIdleControllerInfo::Prop_Serialize(TScriptDef* pScriptDef) { TAIBaseControllerInfo::Prop_Serialize(pScriptDef); }
