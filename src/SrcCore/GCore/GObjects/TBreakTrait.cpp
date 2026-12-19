#include "TBreakTrait.h"
#include "InstanceManager.h"
#include "TGCoreInterface.h"














TBreakChunkTrait::TBreakChunkTrait()
{
	TGlobalSettings_Chunks& aChunkSettings = TGCoreInterface::GetGCoreInterface()->GetGlobalSettings_Chunks();
	m_aGMMeshSpec.m_file.SetPath("");
	m_nChunks = 0;
	m_extraGMMeshSpec.m_file.SetPath("");
	m_eChunks = 0;
	m_fLifespan = aChunkSettings.m_fDefaultLifespan;
	m_fLifespanDeviation = aChunkSettings.m_fDefaultLifespanDeviation;
	m_fRandomSpeed = aChunkSettings.m_fChunkTraitRandomVelocityAmount;
	m_bCollideWithScene = true;
	m_bUseOverrideColor = false;
	m_aOverrideColor.Set(0, 0, 0);
	m_bDistributeChunksThroughoutVolume = false;
	m_bLandBeforeFade = aChunkSettings.m_bLandBeforeFade;











}

void TBreakChunkTrait::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddMesh("Mesh", "", m_aGMMeshSpec, 0);
	pScriptDef->Prop_AddInt("Multiply Chunks", m_nChunks, 0, 0, 1000);
	pScriptDef->Prop_AddMesh("Extra Chunks Mesh", "", m_extraGMMeshSpec, 0);
	pScriptDef->Prop_AddInt("Multiply Extra Chunks", m_eChunks, 0, 0, 1000);
	pScriptDef->Prop_AddFlt("Lifespan", m_fLifespan, 0, 0, 100);
	pScriptDef->Prop_AddFlt("Lifespan Deviation", m_fLifespanDeviation, 0, 0, 100);
	pScriptDef->Prop_AddBool("Land Before Fade", m_bLandBeforeFade, 0);
	pScriptDef->Prop_AddBool("Collide With Scene", m_bCollideWithScene, 4);
	pScriptDef->Prop_AddBool("Override lighting", m_bUseOverrideColor, 4);
	pScriptDef->Prop_AddClr("Override color", m_aOverrideColor, 4);
	m_fxDataController.Prop_Serialize(pScriptDef);









}





















































































































































































































































TBreakVanishTrait::TBreakVanishTrait()
{
}



void TBreakVanishTrait::Prop_Serialize(TScriptDef* pScriptDef)
{ pScriptDef->Prop_AddBool("Dummy Field", m_bDummy, 2); }
