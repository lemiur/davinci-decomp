// flags: -inline auto,level=8,bottomup
#include "StdOctTree.h"
#include "stdMemory.h"
// Both recursive Process methods inline one level of traversal.
static int s_nodeID;
// StdOctTree.cpp -- octree traversal and filtering














// TOctTreeNode::TOctTreeNode -- Assign a node ID and start with no children or object list.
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













// SafeDelete -- Inferred helper name. Delete the child and clear the parent slot.
template <class T> inline void SafeDelete(T*& p)
{
	delete p;
	p = 0;
}

TOctTreeNode::~TOctTreeNode() // NONMATCHING: last recursive call targets SafeDelete instead of the child destructor
{
	for (unsigned int i = 0; i < NUM_CHILDREN; i++)
	{
		SafeDelete(m_children[i]);
	}

}

// Stand in for TStaticManager_MeshManagers until it emits the implicit object array destructor.
// CodeWarrior rejects a direct destructor instantiation. The outer array is only an instantiation host.
template class detail::TArrayImpl<TArray<TOctTreeDataInterface*> >;












































































































































































































































bool TOctTreeNode::GatherObjectsRootedAtNode(const TOctTreeNode* pNode, TArray<TOctTreeDataInterface*>& dObjectArray) // NONMATCHING: needs array Add in StdDynArray.h
{
	if (pNode->m_dObjects)
		if (pNode->m_dObjects->Length() > 0)
			dObjectArray.Add(pNode->GetObjects());

	for (unsigned int i = 0; i < NUM_CHILDREN; i++)
	{
		if (pNode->m_children[i])
			GatherObjectsRootedAtNode(pNode->m_children[i], dObjectArray);
	}
	return dObjectArray.Length() > 0;
}






// TOctTreeNode::ProcessAllNodesRootedAtNode -- Visit the entire accepted subtree without filtering each child again.
bool TOctTreeNode::ProcessAllNodesRootedAtNode(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter, unsigned int& count)
{
	if (!pNode)
		return count > 0;

	if (pFilter->ProcessNode(pNode, TOctTreeQueryFilter::ACCEPT_NODE_AND_ALL_CHILDREN))
		count++;

	for (unsigned int i = 0; i < NUM_CHILDREN; i++)
	{
		if (pNode->m_children[i])
			ProcessAllNodesRootedAtNode(pNode->m_children[i], pFilter, count);
	}

	return count > 0;
}










































// TOctTreeNode::GetAllObjects_Filtered -- Append objects from accepted nodes and descend through partial intersections.
bool TOctTreeNode::GetAllObjects_Filtered(const TOctTreeNode* pNode, const TOctTreeQueryFilter* pFilter, TArray<TOctTreeDataInterface*>& dObjectArray)
{
	if (!pNode)
		return dObjectArray.Length() > 0;

	TOctTreeQueryFilter::EOctFilterResult filterResult = pFilter->Filter(pNode);
	switch (filterResult)
	{


	case TOctTreeQueryFilter::ACCEPT_NODE_TEST_CHILDREN:
		if (pNode->m_dObjects)
			if (pNode->m_dObjects->Length() > 0)
				dObjectArray.Add(pNode->GetObjects());

		for (unsigned int i = 0; i < NUM_CHILDREN; i++)
		{
			if (pNode->m_children[i])
				GetAllObjects_Filtered(pNode->m_children[i], pFilter, dObjectArray);
		}

		break;
	case TOctTreeQueryFilter::ACCEPT_NODE_AND_ALL_CHILDREN:

		GatherObjectsRootedAtNode(pNode, dObjectArray);
		break;
	case TOctTreeQueryFilter::REJECT_NODE:
		break;
	}




	return dObjectArray.Length() > 0;
}





// TOctTreeNode::ProcessNodes -- Both overloads report whether the filter accepted any node.
bool TOctTreeNode::ProcessNodes(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter)
{
	unsigned int count = 0;
	return ProcessNodes(pNode, pFilter, count);
}
bool TOctTreeNode::ProcessNodes(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter, unsigned int& count)
{
	if (!pNode)
		return count > 0;

	TOctTreeQueryFilter::EOctFilterResult filterResult = pFilter->Filter(pNode);
	switch (filterResult)
	{

	case TOctTreeQueryFilter::ACCEPT_NODE_TEST_CHILDREN:
		if (pFilter->ProcessNode(pNode, TOctTreeQueryFilter::ACCEPT_NODE_TEST_CHILDREN))
			count++;

		for (unsigned int i = 0; i < NUM_CHILDREN; i++)
		{
			if (pNode->m_children[i])
				ProcessNodes(pNode->m_children[i], pFilter, count);
		}

		break;

	case TOctTreeQueryFilter::ACCEPT_NODE_AND_ALL_CHILDREN:
		return ProcessAllNodesRootedAtNode(pNode, pFilter, count);
	case TOctTreeQueryFilter::REJECT_NODE:
		break;
	}





	return count > 0;
}
