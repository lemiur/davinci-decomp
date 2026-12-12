#ifndef COVERPOINT_H
#define COVERPOINT_H

#include "Controller.h"



class TAICoverPointControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAICoverPointControllerInfo>
{
public:
	TAICoverPointControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
};

#endif
