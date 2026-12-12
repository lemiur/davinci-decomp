#ifndef ROAM_H
#define ROAM_H

#include "Controller.h"



class TAIRoamControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIRoamControllerInfo>
{
public:
	TAIRoamControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);

	float m_range;
	float m_pauseTime;
	float m_percentChancePause;
};

#endif
