#include "IEnvironmentalAmbush.h"
#include "InstanceManager.h"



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





// UNWRITTEN: void IEnvironmentalAmbush::PostRender(const TGRenderParams&) { }

// UNWRITTEN: void IEnvironmentalAmbush::Prop_Serialize()
// {








// }

// UNWRITTEN: void IEnvironmentalAmbush::Tick(const TGTickParams& params)
// {















// }






// UNWRITTEN: void IEnvironmentalAmbush::Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output)
// {
//   ICharacterDaVinci* hitChar;



















// }




















// UNWRITTEN: void IEnvironmentalAmbush::ActivateAmbush(ICharacterDaVinci* instigator)
// {

// }


// UNWRITTEN: ISingleAnimAmbushObject::ISingleAnimAmbushObject() { }

// UNWRITTEN: unsigned char ISingleAnimAmbushObject::Init()
// {



























// }
// UNWRITTEN: void ISingleAnimAmbushObject::ActivateAmbush(ICharacterDaVinci* instigator)
// {
//   float angle;
//   TMatrix4 rot;























// }

// UNWRITTEN: void ISingleAnimAmbushObject::Prop_Serialize()
// {



// }
