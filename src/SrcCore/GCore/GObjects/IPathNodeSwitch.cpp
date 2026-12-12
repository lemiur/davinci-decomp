#include "IPathNodeSwitch.h"
#include "InstanceManager.h"
































IMPLEMENT_INSTANCE(IPathNodeSwitch, "IPathNodeBase")

IPathNodeSwitch::IPathNodeSwitch()
	: m_NavigationFlags(0)
{

	m_bConnected = true;
	m_pNodeA = 0;
	m_pNodeB = 0;
	m_indexAToB = -1;
	m_indexBToA = -1;
	m_mode = 0;

	m_bWalk = false;
	m_bJump = false;
	m_bFloat = false;
	m_bZipLine = false;
	m_bLadder = false;
	m_bCanPipe = false;
	m_bCanCrouch = false;
	m_bCanBalanceBeam = false;
	m_bCanSlipperySlopeUp = false;
	m_bCanSlipperySlopeDown = false;
	m_bCanSlipperySlope = false;
	m_bCanWallPaths = false;
	m_bCanVault = false;
	m_bCanFenceHole = false;
	m_bBreakThrough = false;
	m_bCanVineClimb = false;
	m_bCanWhipSwing = false;
	m_bCanRopeSwing = false;
	m_bCanWallHug = false;
	m_bCanWallJump = false;
	m_stepHeightAtoB = 0.0f;
	m_dropHeightAtoB = 0.0f;
	m_stepHeightBtoA = 0.0f;
	m_dropHeightBtoA = 0.0f;
	m_bPrecludeStepUp = false;
	m_bCanLedgeGrab = false;
	m_bCanWallClimb = false;
	m_bMonkeyBars = false;
}

IPathNodeSwitch::~IPathNodeSwitch()
{
}























// UNWRITTEN: void IPathNodeSwitch::Prop_Serialize()
// {
//   char* pPathNodeSwitchName;
//   char* pPathNodeSwitchDesc;
//   int i;






































































// }


// UNWRITTEN: unsigned char IPathNodeSwitch::Init()
// {













































// }


// UNWRITTEN: void IPathNodeSwitch::Trigger()
// {





// }


void IPathNodeSwitch::ApplyPathModify()
{
	IPathNodeBase::ApplyPathModify();
	UpdateConnections();
}


// UNWRITTEN: void IPathNodeSwitch::UpdateConnections()
// {



















// }


// UNWRITTEN: unsigned char IPathNodeSwitch::DoesConnectionAngleUp(int index)
// {
//   int nodeCount;
//   TPathNode& endNode;
//   int n;
//   TPathNode& startNode;
//   int q;





















// }



// UNWRITTEN: unsigned char IPathNodeSwitch::SetConnection(int index, bool bConnect)
// {
//   TPathNodeConnection& connection;































// }


// UNWRITTEN: void IPathNodeSwitch::SetConnectionFlags(unsigned int& ConnectionFlags)
// {



















































// }
