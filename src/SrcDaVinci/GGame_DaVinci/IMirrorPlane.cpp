#include "IMirrorPlane.h"
#include "InstanceManager.h"


IMPLEMENT_INSTANCE(IMirrorPlane, "IEntity")

IMirrorPlane::IMirrorPlane()
{




	Ghost();

	m_mirrorHeight = 100.0f;
	m_mirrorWidth = 100.0f;
}

bool IMirrorPlane::Init()
{
	TVector mirrorRadius(m_mirrorWidth, m_mirrorHeight, 0.0f);
	m_mirrorRadius = mirrorRadius.Length();
	m_mirrorMtx = Mtx_GetWorld();
	m_mirrorPlane.Set(m_mirrorMtx.rz, m_mirrorMtx.rl);
	m_reflectMtx.GenerateReflectionMatrix(m_mirrorPlane);

	return IEntity::Init();
}

// UNWRITTEN: void IMirrorPlane::Render(const TGRenderParams& params)
// {
//   TGRenderParams myParams;
//   int i;
//   ICharacterDaVinci* character;
//   TMatrix4 matrix;
//   int i;
//   IObject* obj;
//   TArray& objects;
//   int i;

































// }



void IMirrorPlane::Trigger() { UnGhost(); }




void IMirrorPlane::UnTrigger() { Ghost(); }


void IMirrorPlane::Prop_Serialize()
{
	IObject::Prop_Serialize();

	__s_IMirrorPlaneScriptDef.Prop_AddFlt("Mirror Width", m_mirrorWidth, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	__s_IMirrorPlaneScriptDef.Prop_AddFlt("Mirror Height", m_mirrorHeight, 0, -1.0e38f, 1.0e38f)->nSlayEdPropType = 2;
	__s_IMirrorPlaneScriptDef.Prop_AddInstList("Mirrored Objects", m_mirrorObjectList, 128, 0);
}






















void IMirrorPlane::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }
