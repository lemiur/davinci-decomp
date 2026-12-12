#ifndef RETREAT_H
#define RETREAT_H

#include "Controller.h"



class TAIRetreatControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIRetreatControllerInfo>
{
public:
	TAIRetreatControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);

	bool m_bAlwaysGrabMe;
};

#endif
