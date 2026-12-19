#include "Interaction.h"
#include "InstanceManager.h"

























TAIInteractionControllerInfo::TAIInteractionControllerInfo()
{
	m_weight = 47;
}



void TAIInteractionControllerInfo::Prop_Serialize(TScriptDef* pScriptDef) { TAIBaseControllerInfo::Prop_Serialize(pScriptDef); }
