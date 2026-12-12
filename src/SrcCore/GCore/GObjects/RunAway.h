#ifndef RUNAWAY_H
#define RUNAWAY_H

#include "Controller.h"















































class TAIRunAwayControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIRunAwayControllerInfo>
{
public:
	PROPERTY_RTTI(TAIRunAwayControllerInfo, TAIBaseControllerInfo)
	TAIRunAwayControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);

	float m_runAwayDistance;
	float m_holdRunAwayForTime;
	TArray<ICharacter*> m_dRunFromCharacters;
};

#endif
