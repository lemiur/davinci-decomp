#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "TProperty.h"
#include "condition.h"

class IObject;

#include "StdMathVector.h"
class TAIBaseControllerInfo;
class TScrSequence;


























class TAIController
{
public:
	virtual void Init() {}
	// The other virtual methods are not declared yet.
	TAIController(TAI* pAI, TAIBaseControllerInfo* pInfo);
	unsigned int m_type;
	const char* m_pName;
	ICharacter* m_pCharacter;
	TAI* m_pAI;
	int m_weight;
	int m_defaultWeight;
	TVector m_segmentDestination;
	float m_movementSpeed;
	TArray<int> m_dVisitedNodes;
	TString m_debugName;
	bool m_bCheckMovement;
	bool m_bPauseFromPlayerBump;
	bool m_bDisabled;
	float m_timedDisable;
	bool m_bKillWhenFinished;
	TString m_disableReason;
	bool m_bLDDisabled;
	TString m_lDDisableReason;
	TArray<IObject*> m_dTriggerObject;
	TArray<IObject*> m_dCommander;
	TAIConditions m_conditions;
	int m_useCount;
	float m_minActiveTime;
	float m_maxActiveTime;
	float m_minInactiveTime;
	float m_activeTime;
	float m_inactiveTime;
	float m_disableTickTime;
};




































































































































































































class TAIBaseControllerInfo : public TRTTI
{
public:
	PROPERTY_RTTI(TAIBaseControllerInfo, TRTTI)
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	TAIBaseControllerInfo();
	TArray<IObject*> m_dTriggerObject;
	TArray<IObject*> m_dCommander;
	TAIConditions m_conditions;
	int m_weight;
	float m_minActiveTime;
	float m_maxActiveTime;
	float m_minInactiveTime;
	int m_useCount;
	bool m_bKillWhenFinished;
	float m_movementSpeed;
	TString m_debugName;
	bool m_bLDDisabled;
};

#endif
