#ifndef WALL_H
#define WALL_H

#include "Controller.h"

class IWallNode;














































class TAIWallControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIWallControllerInfo>
{
public:
	PROPERTY_RTTI(TAIWallControllerInfo, TAIBaseControllerInfo)
	TAIWallControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);

	float m_chanceUseWall;
	float m_crawlSpeed;
	IWallNode* m_pStartNode;
	bool m_bStartOnClosestWallNode;
};

#endif
