#ifndef SPACEGRID_H
#define SPACEGRID_H

#include "StdMathVector.h"
class TGridSortNode;
class TGridStats
{
public:
	int nNodeAtDepth[8];
	int nBoundAtDepth[8];
	int nMostCrowded[5];
	float time_update;
	float time_query;
	float time_update_avg;
	float time_query_avg;
	int nUpdate;
	int nQuery;
};

class TGridSort
{
public:
	static unsigned int s_globalExcludeFlags;
	TVector GetDeclaredMin() const { return m_declaredMin; }
	TVector GetDeclaredMax() const { return m_declaredMax; }

	int m_maxDepth;
	TGridStats m_stats;
	TGridSortNode* m_pRoot;
	TVector m_gridDim;
	TVector m_gridRcp;
	TVector m_gridSub;
	TVector m_declaredMin;
	TVector m_declaredMax;
	bool m_treeLocked;
	// The node pool and free list follow.
};

#endif
