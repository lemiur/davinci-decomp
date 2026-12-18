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


void IWallAmbushPoint::Prop_Serialize()
{
	IObject::Prop_Serialize();

	static char* ambushDirectionNames[4] = { "Left", "Right", "Both", 0 };






	__s_IWallAmbushPointScriptDef.Prop_AddDrp("Ambush direction", (unsigned int&)m_ambushDirection, 0, ambushDirectionNames)->nSlayEdPropType = 2;

	m_collisionPoint.Prop_Serialize(&__s_IWallAmbushPointScriptDef);
}


















void IWallAmbushPoint::PostRender(const TGRenderParams&) { }
