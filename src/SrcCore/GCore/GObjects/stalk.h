#ifndef STALK_H
#define STALK_H

#include "Controller.h"



class TAIStalkControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIStalkControllerInfo>
{
public:
	TAIStalkControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
};

class TAIStalk : public TAIController
{
public:
	TAIStalk(TAI* pAI, TAIBaseControllerInfo* pInfo);

	float m_stalkSpeed;
	float m_updateAttackZoneTimer;
	int m_allowedDirection;
	float m_timeOnThisDirection;
	float m_bThreatWatch;
	int stalkX;
	int stalkZ;
	float m_noAttackTime;
	float m_noLeftRightStalkTime;
	float m_timeSinceStalking;
};

#endif
