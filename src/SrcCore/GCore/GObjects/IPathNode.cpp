#include "IPathNode.h"
#include "InstanceManager.h"


























IMPLEMENT_INSTANCE(IPathNodeBase, "IEntity")

IPathNodeBase::IPathNodeBase()
{
}
IPathNodeBase::~IPathNodeBase() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}
void IPathNodeBase::Prop_Serialize()
{
	IEntity::Prop_Serialize();

	__s_IPathNodeBaseScriptDef.Prop_Show(&m_tieToSector, false);
	__s_IPathNodeBaseScriptDef.Prop_Show(&m_triggerFlags, false);
	__s_IPathNodeBaseScriptDef.Prop_Show(&m_pEnabler, false);
	__s_IPathNodeBaseScriptDef.Prop_Show(&m_health, false);
}





IMPLEMENT_INSTANCE(IPathNode, "IPathNodeBase")

IPathNode::IPathNode()
{

	m_bWalk = true;
	m_bFloat = false;
	m_pSpecialLink = 0;
	m_specialLinkConnectionFlags = 0;
	m_pPathController = 0;
	m_bDynamicNode = false;
	m_pszSpriteName = "AINodes1";
	m_wallHugMode = 0;
	m_bEnabled = true;

}
IPathNode::~IPathNode() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}
// UNWRITTEN: void IPathNode::Prop_Serialize()
// {
//   char* g_dWallHugModeDesc[4];
















// }



















































IMPLEMENT_OBJECT(IPatrolNode, IPathNodeBase)


IPatrolNode::IPatrolNode() // NONMATCHING: needs TSequenceController default trait initialization in GotoPt.h
{
	m_minPauseTime = m_maxPauseTime = 0.0f;
	m_kill = false;
	m_bUseDirection = false;
	m_pTriggerObject = 0;
	m_bTurnInPlace = false;
}

IPatrolNode::~IPatrolNode() // NONMATCHING: needs out-of-line IEntity destructor in IEntity.h and matching base inlining
{
}

// UNWRITTEN: void IPatrolNode::SerializeProperties(TArchive& aArchive)
// {


// }

// UNWRITTEN: TString IPatrolNode::GetSequence()
// {

// }
























// UNWRITTEN: void IPatrolNode::Prop_Serialize()
// {












// }
