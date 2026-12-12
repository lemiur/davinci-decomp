#ifndef PATROL_H
#define PATROL_H

#include "Controller.h"

class IPatrolNode;









































































class TAIPatrolControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIPatrolControllerInfo>
{
public:
	PROPERTY_RTTI(TAIPatrolControllerInfo, TAIBaseControllerInfo)
	TAIPatrolControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);

	IPatrolNode* m_pPatrolNodeLink;
	float m_pauseTime;
};

class TAIPatrol : public TAIController
{
public:
	TAIPatrol(TAI* pAI, TAIBaseControllerInfo* pInfo);

	IPatrolNode* m_pPatrolNodeLink;
	IPatrolNode* m_pCurrentPatrolNode;
	IPatrolNode* m_pLastPatrolNode;
	float m_pauseTime;
	bool m_bForwardDirection;
	TArray<IPatrolNode*> m_dConnection;
	TArray<IPatrolNode*> m_dRecorded;
	bool m_bPlaySequence;
	bool m_bSendTrigger;
	int m_waitStates;
	bool m_bSendArrivedMessage;
};

#endif
