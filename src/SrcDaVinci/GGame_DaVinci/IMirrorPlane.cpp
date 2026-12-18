#include "IMirrorPlane.h"
#include "InstanceManager.h"


IMPLEMENT_INSTANCE(IMirrorPlane, "IEntity")

IMirrorPlane::IMirrorPlane()
{




	Ghost();

	m_mirrorHeight = 100.0f;
	m_mirrorWidth = 100.0f;
}

// UNWRITTEN: unsigned char IMirrorPlane::Init()
// {
//   TVector mirrorRadius;






// }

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
