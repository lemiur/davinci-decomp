#include "ISectorInfo.h"
#include "InstanceManager.h"
#include "GO.h"







































































































































































IMPLEMENT_INSTANCE(ISectorInfo, "IEntity")


// UNWRITTEN: ISectorInfo::ISectorInfo()
// {


















// }
ISectorInfo::~ISectorInfo() // NONMATCHING: needs out-of-line IEntity::~IEntity in IEntity.cpp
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

// UNWRITTEN: void ISectorInfo::Prop_Serialize()
// {





























// }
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
ISectorSkybox::~ISectorSkybox() // NONMATCHING: needs out-of-line IEntity::~IEntity in IEntity.cpp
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
