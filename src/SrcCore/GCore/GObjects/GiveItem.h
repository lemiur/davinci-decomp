#ifndef GIVEITEM_H
#define GIVEITEM_H

#include "Controller.h"

class IPickup;































class TAIGiveItemControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIGiveItemControllerInfo>
{
public:
	PROPERTY_RTTI(TAIGiveItemControllerInfo, TAIBaseControllerInfo)
	TAIGiveItemControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);

	TArray<TTypeInfoPrim> m_dItems;
	TArray<IPickup*> m_dSpecificItems;
	float m_range;
};

#endif
