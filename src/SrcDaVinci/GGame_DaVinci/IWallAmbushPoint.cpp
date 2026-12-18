#include "IWallAmbushPoint.h"
#include "InstanceManager.h"



IMPLEMENT_INSTANCE(IWallAmbushPoint, "IEntity")

IWallAmbushPoint::IWallAmbushPoint()
{
	managerFlags |= 0x48;
	m_bCollideWithObjects = false;
	m_ambushDirection = AMBUSH_Left;

}

bool IWallAmbushPoint::Init()
{
	if (!IObject::Init())
		return false;

	m_collisionPoint.Init(this, 0, 8, TVector(0.0f, 0.0f, 0.0f));

	return true;


}

// UNWRITTEN: void IWallAmbushPoint::Event_Touch(const TEventParams_Touch& params)
// {





// }

// UNWRITTEN: void IWallAmbushPoint::Event_UnTouch(const TEventParams_UnTouch& params)
// {







// }


// UNWRITTEN: void IWallAmbushPoint::Prop_Serialize()
// {
//   char* ambushDirectionNames[4];











// }


















// UNWRITTEN: void IWallAmbushPoint::PostRender(const TGRenderParams&) { }
