#include "IEnvironmentalAmbush.h"
#include "InstanceManager.h"
#include "GO.h"
#include "IDirectorInteractive.h"
#include "ICharacterDaVinci.h"
IMPLEMENT_INSTANCE(IEnvironmentalAmbush, "IStatic")
IMPLEMENT_INSTANCE(ISingleAnimAmbushObject, "IEnvironmentalAmbush")

IEnvironmentalAmbush::IEnvironmentalAmbush()
{
	managerFlags |= 0x48;
	m_AmbushAngle[0] = true;
	m_AmbushAngle[1] = true;
	m_AmbushAngle[2] = true;
	m_AmbushAngle[3] = true;
	m_AmbushCine = 0;
	m_AmbushRadius = 25.0f;
	m_capsuleCollisionHandle = -1;
	m_envAttackName = "FallenObject";
	m_bCollideWithObjects = true;
	m_ambusher = 0;
	m_fTickDuringStreamedCinematic = true;
	m_enableGravity = false;
	m_ambushType = AMBUSH_Count;
	int i;
	for (i = 0; i < 4; i++)
		m_pivotPoints[i] = 0;
}

// UNWRITTEN: unsigned char IEnvironmentalAmbush::Init()
// {
//   TString meshFileName;
//   TBoundBox boundBox;
//   float yMinOffset;
//   float yMaxOffset;
//   float cRadius;
//   TCollisionParams_Capsules capsules;
//   TVector floorLoc;
//   TCollision output;
//   TMatrix4 world;














































































// }





void IEnvironmentalAmbush::PostRender(const TGRenderParams&) { }

void IEnvironmentalAmbush::Prop_Serialize()
{
	IStatic::Prop_Serialize();
	__s_IEnvironmentalAmbushScriptDef.Prop_AddBool("Enable Forward Angle", m_AmbushAngle[0], 0)->nSlayEdPropType = 2;
	__s_IEnvironmentalAmbushScriptDef.Prop_AddBool("Enable Backwards Angle", m_AmbushAngle[1], 0)->nSlayEdPropType = 2;
	__s_IEnvironmentalAmbushScriptDef.Prop_AddBool("Enable Right Angle", m_AmbushAngle[2], 0)->nSlayEdPropType = 2;
	__s_IEnvironmentalAmbushScriptDef.Prop_AddBool("Enable Left Angle", m_AmbushAngle[3], 0)->nSlayEdPropType = 2;
	__s_IEnvironmentalAmbushScriptDef.Prop_AddBool("Collides with Objects?", m_bCollideWithObjects, 0)->nSlayEdPropType = 2;
	__s_IEnvironmentalAmbushScriptDef.Prop_AddFlt("Ambush Proximity Radius", m_AmbushRadius, 0, 30.0f, 1.0e38f)->nSlayEdPropType = 2;
	__s_IEnvironmentalAmbushScriptDef.Prop_AddStr("Environment Attack Name", m_envAttackName, 0)->nSlayEdPropType = 2;
}

// UNWRITTEN: void IEnvironmentalAmbush::Tick(const TGTickParams& params)
// {















// }






// UNWRITTEN: void IEnvironmentalAmbush::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {
//   ICharacterDaVinci* hitChar;



















// }




















void IEnvironmentalAmbush::ActivateAmbush(ICharacterDaVinci* instigator)
{
	m_ambusher = instigator;
	TGO::Collision_Enable(this, true, m_capsuleCollisionHandle);
}

ISingleAnimAmbushObject::ISingleAnimAmbushObject() { }

bool ISingleAnimAmbushObject::Init()
{
	IEnvironmentalAmbush::Init();


	if ((m_AmbushCine = (IDirectorInteractive*)TGO::Object_SpawnBegin(IDirectorInteractive::GetClassScriptDef())) != 0)
	{
		m_AmbushCine->m_autoLoadUnfoundObjects = false;
		m_AmbushCine->m_StartTime = 1.0e38f;
		m_AmbushCine->m_EndTime = 1.0e38f;

		m_AmbushCine->m_strCinematicStream = m_cineName;
		m_AmbushCine->m_useOptionalTransform = true;

		if (!TGO::Object_SpawnEnd(m_AmbushCine, 0, m4Identity, true))
		{

			TGO::Object_Delete(m_AmbushCine);
			m_AmbushCine = 0;
			return false;
		}

		m_AmbushCine->ReserveMeshInstance(m_cineMesh);
	}
	if (!m_AmbushCine)
		return false;

	return true;

}
void ISingleAnimAmbushObject::ActivateAmbush(ICharacterDaVinci* instigator)
{
	IEnvironmentalAmbush::ActivateAmbush(instigator);

	float angle = 0.0f;
	switch (instigator->m_envAmbushDir)
	{
	case AMBUSH_ANGLE_Backwards: angle = 180.0f; break;
	case AMBUSH_ANGLE_Right: angle = 90.0f; break;
	case AMBUSH_ANGLE_Left: angle = 270.0f; break;
	}

	angle *= 0.0174532924f;

	TMatrix4 rot(true);
	rot.rx.x = MCos(angle);
	rot.rx.z = -MSin(angle);
	rot.rz.x = MSin(angle);
	rot.rz.z = MCos(angle);

	if (m_AmbushCine)
	{
		m_AmbushCine->m_optionalTransform = rot * Mtx_GetWorld();
		m_AmbushCine->AssignMeshInstance(m_cineMesh, this, false);
		m_AmbushCine->PlayStreamedCinematic();
	}

}

void ISingleAnimAmbushObject::Prop_Serialize()
{
	IEnvironmentalAmbush::Prop_Serialize();
	__s_ISingleAnimAmbushObjectScriptDef.Prop_AddStr("Cinematic Filename", m_cineName, 0)->nSlayEdPropType = 2;
	__s_ISingleAnimAmbushObjectScriptDef.Prop_AddIDStr("Cinematic Mesh Name", m_cineMesh, 0)->nSlayEdPropType = 2;
}
