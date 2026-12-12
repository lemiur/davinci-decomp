// StdOctTree.cpp -- filtered octree traversal
#include "StdOctTree.h"
#include "stdMemory.h"

static int s_nodeID;
















TOctTreeNode::TOctTreeNode()
	: m_depth(0),
	  m_version(0),
	  m_id(s_nodeID++),
	  m_numObjects(0),
	  m_rootedObjects(0),
	  m_dObjects(0)
{

	MemSet(m_children, 0, sizeof(m_children));
}




















TOctTreeNode::~TOctTreeNode() // NONMATCHING: recursive destructor expands too deeply
{
	for (unsigned int i = 0; i < NUM_CHILDREN; i++)
	{
		delete m_children[i];
	}
	delete m_dObjects;
}
















































































































































































































































bool TOctTreeNode::GatherObjectsRootedAtNode(const TOctTreeNode* pNode, TArray<TOctTreeDataInterface*>& dObjectArray) // NONMATCHING: needs array Add in StdDynArray.h
{
	if (pNode->m_dObjects)
		if (pNode->m_dObjects->Length() > 0)
			for (int j = 0; j < pNode->m_dObjects->Length(); j++)
				dObjectArray.Add((*pNode->m_dObjects)[j]);
	for (unsigned int i = 0; i < NUM_CHILDREN; i++)
	{
		if (pNode->m_children[i])
			GatherObjectsRootedAtNode(pNode->m_children[i], dObjectArray);
	}
	return dObjectArray.Length() > 0;
}







bool TOctTreeNode::ProcessAllNodesRootedAtNode(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter, unsigned int& count) // NONMATCHING: recursive traversal inlining depth
{
	if (!pNode)
		return count > 0;

	if (pFilter->ProcessNode(pNode, TOctTreeQueryFilter::INSIDE))
		count++;

	for (unsigned int i = 0; i < NUM_CHILDREN; i++)
	{
		if (pNode->m_children[i])
			ProcessAllNodesRootedAtNode(pNode->m_children[i], pFilter, count);
	}

	return count > 0;
}











































bool TOctTreeNode::GetAllObjects_Filtered(const TOctTreeNode* pNode, const TOctTreeQueryFilter* pFilter, TArray<TOctTreeDataInterface*>& dObjectArray) // NONMATCHING: needs array Add in StdDynArray.h
{
	if (!pNode)
		return dObjectArray.Length() > 0;

	TOctTreeQueryFilter::EOctFilterResult filterResult = pFilter->Filter(pNode);
	switch (filterResult)
	{
	case TOctTreeQueryFilter::OUTSIDE:
		break;
	case TOctTreeQueryFilter::PARTIAL:
		if (pNode->m_dObjects)
			for (int j = 0; j < pNode->m_dObjects->Length(); j++)
				dObjectArray.Add((*pNode->m_dObjects)[j]);

		for (unsigned int i = 0; i < NUM_CHILDREN; i++)
		{
			if (pNode->m_children[i])
				GetAllObjects_Filtered(pNode->m_children[i], pFilter, dObjectArray);
		}
		break;

	case TOctTreeQueryFilter::INSIDE:
		GatherObjectsRootedAtNode(pNode, dObjectArray);
		break;
	}







	return dObjectArray.Length() > 0;
}






bool TOctTreeNode::ProcessNodes(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter)
{
	unsigned int count = 0;
	return ProcessNodes(pNode, pFilter, count);
}
bool TOctTreeNode::ProcessNodes(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter, unsigned int& count) // NONMATCHING: recursive traversal inlining depth
{
	if (!pNode)
		return count > 0;

	TOctTreeQueryFilter::EOctFilterResult filterResult = pFilter->Filter(pNode);
	switch (filterResult)
	{
	case TOctTreeQueryFilter::OUTSIDE:
		break;
	case TOctTreeQueryFilter::PARTIAL:
		if (pFilter->ProcessNode(pNode, filterResult))
			count++;

		for (unsigned int i = 0; i < NUM_CHILDREN; i++)
		{
			if (pNode->m_children[i])
				ProcessNodes(pNode->m_children[i], pFilter, count);
		}
		break;

	case TOctTreeQueryFilter::INSIDE:
		ProcessAllNodesRootedAtNode(pNode, pFilter, count);
		break;
	}






	return count > 0;
}
