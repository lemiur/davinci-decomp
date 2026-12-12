#ifndef STDOCTTREE_H
#define STDOCTTREE_H

#include "StdMathBound.h"
#include "StdDynArray.h"

// StdMemory declaration pending integration with stdMemory.h.
void MemSet(void* pDst, int pData, unsigned int pLen);

class TOctTreeQueryFilter;
class TOctTreeDataInterface
{
public:
	TBoundBox m_octTreeBoundingBox;
};

class TOctTreeNode
{
public:
	TOctTreeNode();
	~TOctTreeNode();

	static bool ProcessNodes(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter);
	static bool ProcessNodes(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter, unsigned int& count);
	static bool ProcessAllNodesRootedAtNode(const TOctTreeNode* pNode, TOctTreeQueryFilter* pFilter, unsigned int& count);
	static bool GatherObjectsRootedAtNode(const TOctTreeNode* pNode, TArray<TOctTreeDataInterface*>& dObjectArray);
	static bool GetAllObjects_Filtered(const TOctTreeNode* pNode, const TOctTreeQueryFilter* pFilter, TArray<TOctTreeDataInterface*>& dObjectArray);

	enum { NUM_CHILDREN = 8 };
	unsigned int m_depth;
	float m_worldSize;
	TOctTreeNode* m_children[NUM_CHILDREN];
	unsigned short m_version;
	short m_id;
	unsigned int m_numObjects;
	unsigned int m_rootedObjects;
	TBoundBox m_cubeBound;
	TQuadSphere m_sphereBound;
	TArray<TOctTreeDataInterface*>* m_dObjects;
};

























































































































































class TOctTreeQueryFilter
{
public:
	// Names inferred from the three traversal paths.
	enum EOctFilterResult { INSIDE, PARTIAL, OUTSIDE };


	virtual ~TOctTreeQueryFilter() {}
	virtual EOctFilterResult Filter(const TOctTreeNode* pNode) const = 0;
	virtual bool ProcessNode(const TOctTreeNode*, EOctFilterResult) { return true; }
};

#endif
