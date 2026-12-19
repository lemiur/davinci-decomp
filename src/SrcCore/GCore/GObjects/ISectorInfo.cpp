#include "ISectorInfo.h"
#include "InstanceManager.h"
#include "GO.h"

#include <limits.h>

// The sound room types, in the order of the audio library's room environments; the editor lists them by name.
char* pSoundDesc[] =
{
	"ROOM_ENVIRONMENT_GENERIC", "ROOM_ENVIRONMENT_PADDEDCELL", "ROOM_ENVIRONMENT_ROOM", "ROOM_ENVIRONMENT_BATHROOM",
	"ROOM_ENVIRONMENT_LIVINGROOM", "ROOM_ENVIRONMENT_STONEROOM", "ROOM_ENVIRONMENT_AUDITORIUM", "ROOM_ENVIRONMENT_CONCERTHALL",
	"ROOM_ENVIRONMENT_CAVE", "ROOM_ENVIRONMENT_ARENA", "ROOM_ENVIRONMENT_HANGAR", "ROOM_ENVIRONMENT_CARPETEDHALLWAY",
	"ROOM_ENVIRONMENT_HALLWAY", "ROOM_ENVIRONMENT_STONECORRIDOR", "ROOM_ENVIRONMENT_ALLEY", "ROOM_ENVIRONMENT_FOREST",
	"ROOM_ENVIRONMENT_CITY", "ROOM_ENVIRONMENT_MOUNTAINS", "ROOM_ENVIRONMENT_QUARRY", "ROOM_ENVIRONMENT_PLAIN",
	"ROOM_ENVIRONMENT_PARKINGLOT", "ROOM_ENVIRONMENT_SEWERPIPE", "ROOM_ENVIRONMENT_UNDERWATER", "ROOM_ENVIRONMENT_DRUGGED",
	"ROOM_ENVIRONMENT_DIZZY", "ROOM_ENVIRONMENT_PSYCHOTIC",
	0
};
























































































































































IMPLEMENT_INSTANCE(ISectorInfo, "IEntity")


// UNWRITTEN: ISectorInfo::ISectorInfo()
// {


















// }
ISectorInfo::~ISectorInfo()
{
}
bool ISectorInfo::Init()
{
	m_sleepData.inSector = indexSector;
	return IEntity::Init();
}
void ISectorInfo::Trigger()
{
	IObject::Trigger();

	if (m_becomesSkyboxUponTrigger)
	{
		TArray<IObject*> dObject;
		TGO::List_GetNearObject(dObject, TProximity(), &__s_ISectorSkyboxScriptDef, true, -1, false);
		if (dObject.Length())
		{
			static_cast<ISectorSkybox*>(dObject[0])->m_pSubstituteRender = this;
		}
	}
}







// UNWRITTEN: unsigned char ISectorInfo::QueryReactionClassify(TArray<TString>& dList) const
// {


// }

void ISectorInfo::Prop_Serialize()
{
	IEntity::Prop_Serialize();

	__s_ISectorInfoScriptDef.Prop_AddStr("Use Skybox", descOfSkybox, 0);
	__s_ISectorInfoScriptDef.Prop_AddFlt("Scroll U", scrollSpeedU, 0, -10000, 10000);
	__s_ISectorInfoScriptDef.Prop_AddFlt("Scroll V", scrollSpeedV, 0, -10000, 10000);

	m_aEnvAttack.Prop_Serialize(&__s_ISectorInfoScriptDef);




	__s_ISectorInfoScriptDef.Prop_AddInstList("Trigger when player enters", m_dTriggerWhenPlayerEnters, 256, 0);
	__s_ISectorInfoScriptDef.Prop_AddBool("Trigger once only?", m_triggerOnceOnly, 0);

	__s_ISectorInfoScriptDef.Prop_AddDrp("Sound Room Type", sound_typeRoom, 0, pSoundDesc);
	__s_ISectorInfoScriptDef.Prop_AddFlt("Sound Effect Factor", sound_effectFactor, 0, 0.0f, 1.0f);

	__s_ISectorInfoScriptDef.Prop_AddInt("__indexSector", indexSector, 2, INT_MIN, INT_MAX);
	__s_ISectorInfoScriptDef.Prop_AddInt("__indexSegment", indexSegment, 2, INT_MIN, INT_MAX);

	__s_ISectorInfoScriptDef.Prop_AddBool("Becomes skybox upon trigger?", m_becomesSkyboxUponTrigger, 0);

	__s_ISectorInfoScriptDef._fl_Prop_AddGrp("Sector fog", m_sectorFog, 0, __FILE__, __LINE__);

	__s_ISectorInfoScriptDef.Prop_AddBool("Enable Bloom?", m_EnableBloom, 0);


	m_bloomProps.Prop_Serialize(&__s_ISectorInfoScriptDef);

}
// UNWRITTEN: void ISectorInfo::Event_ObjectEntered(IObject* pObject, const ISectorInfo*)
// {
//   int i;






















// }





IMPLEMENT_INSTANCE(ISectorSkybox, "ISectorInfo")


ISectorSkybox::ISectorSkybox()
{
	m_pSubstituteRender = 0;
	desc = "Main";
	disableFog = true;
	applyRenderRotation = false;
}
ISectorSkybox::~ISectorSkybox()
{
}

bool ISectorSkybox::Init()
{
	if (m_RotationVelocity.m_nTrait)
	{
		SetManagerFlags(managerFlags | 8);
	}

	return ISectorInfo::Init();
}


// UNWRITTEN: void ISectorSkybox::HandleObjectRotation()
// {
//   TRotation rX;
//   TRotation rY;
//   TRotation rZ;
//   TMatrix3 tResult;
//   TMatrix3 tRotMat;
//   TMatrix4 tFinalMat;



















































// }

void ISectorSkybox::Tick(const TGTickParams& params)
{
	ISectorInfo::Tick(params);


	if (m_RotationVelocity.m_nTrait)
		HandleObjectRotation();
}







void ISectorSkybox::Prop_Serialize()
{
	ISectorInfo::Prop_Serialize();

	__s_ISectorSkyboxScriptDef.Prop_AddBool("Apply render rotation?", applyRenderRotation, 0);
	__s_ISectorSkyboxScriptDef.Prop_AddStr("Skybox Name", desc, 0);
	__s_ISectorSkyboxScriptDef.Prop_Show(&descOfSkybox, true);


	m_RotationVelocity.Prop_Serialize(&__s_ISectorSkyboxScriptDef);
}
