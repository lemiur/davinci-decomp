#ifndef INTERACTION_H
#define INTERACTION_H

#include "Controller.h"



class TAIInteractionControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIInteractionControllerInfo>
{
public:
	TAIInteractionControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
};

#endif
