#include "ITriggerPathNode.h"
#include "InstanceManager.h"
#include "ILevelProperties.h"
#include "PathNode.h"
#include "AI.h"
#include <limits.h>













IMPLEMENT_INSTANCE(ITriggerPathNode, "IPathNodeBase")

ITriggerPathNode::ITriggerPathNode()
{
	m_bActive = true;
}

ITriggerPathNode::~ITriggerPathNode()
{
}

bool ITriggerPathNode::Init()
{
	if (!IPathNodeBase::Init())
		return false;

















	if (!m_bActive)
	{
		// Trigger() toggles the state, so this closes the nodes.
		m_bActive = true;
		Trigger();
	}





	return true;
}

void ITriggerPathNode::Trigger()
{
	m_bActive = !m_bActive;

	TPathNode* pNodes = ILevelProperties::s_globalInstance->pPathSystem->GetNodes();
	int nodeCount = ILevelProperties::s_globalInstance->pPathSystem->count_node;

	for (int i = 0; i < m_dNodeIndex.Length(); i++)
	{
		if (m_dNodeIndex[i] < 0 || m_dNodeIndex[i] >= nodeCount)
			continue;

		TPathNode& node = pNodes[m_dNodeIndex[i]];
		// Flag 2 closes a node to the path finder.
		if (m_bActive)
			node.flags &= ~2;
		else
			node.flags |= 2;
	}



















	TAI::PathNodeNetworkChanged();
}












void ITriggerPathNode::Prop_Serialize()
{
	IPathNodeBase::Prop_Serialize();

	__s_ITriggerPathNodeScriptDef.Prop_AddBool("Initially Active", m_bActive, 0);
	__s_ITriggerPathNodeScriptDef.Prop_AddInstList("Nodes", m_dpNode, 64, 0);
	__s_ITriggerPathNodeScriptDef.Prop_AddIntList("___ Node Indices ____", m_dNodeIndex, 64, 0, INT_MIN, INT_MAX);
	__s_ITriggerPathNodeScriptDef.Prop_AddIntList("___ Cover Point Indices ____", m_dCoverPointIndex, 64, 0, INT_MIN, INT_MAX);
}
