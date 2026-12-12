#ifndef IDLE_H
#define IDLE_H

#include "Controller.h"



class TAIIdleControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIIdleControllerInfo>
{
public:
	TAIIdleControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
};

class TAIIdle : public TAIController
{
public:
	TAIIdle(TAI* pAI, TAIBaseControllerInfo* pInfo);
};

#endif
