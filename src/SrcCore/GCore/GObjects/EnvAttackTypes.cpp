#include "EnvAttackTypes.h"
#include "TGCoreInterface.h"
#include "InstanceManager.h"


const char* TEnvironmentalAttackProperty::GetEnvAttackTypeName(unsigned int nType)
{
	unsigned int nCount = TGCoreInterface::GetGCoreInterface()->GetEnvAttackCount();

	return nType >= nCount ? 0 : TGCoreInterface::GetGCoreInterface()->GetEnvAttackNames()[nType];


}

void TEnvironmentalAttackProperty::Prop_Serialize(TScriptDef* pDef)
{
	pDef->Prop_AddDrp("Attack Type", m_nType, 0, TGCoreInterface::GetGCoreInterface()->GetEnvAttackNames());
}
