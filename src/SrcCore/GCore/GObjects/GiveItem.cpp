#include "GiveItem.h"
#include "InstanceManager.h"
#include "IPickup.h"












































































































































TAIGiveItemControllerInfo::TAIGiveItemControllerInfo()
{
	m_weight = 55;
	m_range = 64.0f;
}

void TAIGiveItemControllerInfo::Prop_Serialize(TScriptDef* pScriptDef)
{
	TAIBaseControllerInfo::Prop_Serialize(pScriptDef);

	pScriptDef->Prop_AddClassList("Items", m_dItems, 256, 0, IPickup::GetRTTI());
	pScriptDef->Prop_AddInstList("Specific Items", m_dSpecificItems, 256, 0);
	pScriptDef->Prop_AddFlt("Minimum Range", m_range, 0, 0.0f, 1e38f);
}
