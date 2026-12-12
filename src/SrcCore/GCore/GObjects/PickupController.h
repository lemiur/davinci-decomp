#ifndef PICKUPCONTROLLER_H
#define PICKUPCONTROLLER_H

#include "Controller.h"



class TAIPickupControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIPickupControllerInfo>
{
public:
	TAIPickupControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
};

class IPickup;
class TGCharInteraction;
class TAIPickup : public TAIController
{
public:
	TAIPickup(TAI* pAI, TAIBaseControllerInfo* pInfo);

	float m_updatePickupTimer;
	int m_targetPickupID;
	float m_pickupRadius;
	int m_bumped;
	bool m_bForcedItem;
	TArray<IPickup*> m_dpBadPickups;
	TGCharInteraction* m_pCurrentInteractionRule;
};

#endif
