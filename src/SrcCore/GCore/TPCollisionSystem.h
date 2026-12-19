#ifndef TPCOLLISIONSYSTEM_H
#define TPCOLLISIONSYSTEM_H

#include "StdDynArray.h"
#include "StdString.h"
class TGridSort;
class TVector;
class TPBoundInterface;
class TPPhysicsInterface;
class TPCollisionSystem;

class TPRep
{
public:
	TPCollisionSystem* m_pSystem;
	TPPhysicsInterface* m_pOwner;
	unsigned int m_uniqueId;
	bool m_reject;
	bool m_enabled;
	bool m_boundDirty;
	unsigned char m_pad2[1]; // DWARF: m_pad2 at +0xf
	TPBoundInterface* m_pBoundEnabled;
	TPBoundInterface* m_pBoundDisabled;
	bool Enabled() const { return m_enabled && m_pBoundEnabled; }
	TPRep(TPCollisionSystem* pSystem, TPPhysicsInterface* pOwner);
	~TPRep();
	void SetEnabled(bool status);
	void Insert(TPBoundInterface* pBound);
	void Remove(TPBoundInterface* pBound);
	void UpdateEnabledStatus(TPBoundInterface* pBound);
};
class TPCollisionSystem
{
public:
	static TPCollisionSystem* GetPrimarySystem();
	bool Query_PointInSolid(const TVector& point, float radius, bool testScene, bool testLocalBSPs, unsigned int typeOverride);
	bool Query_OverlappingObjects(TArray<TPBoundInterface*>& dDstList, unsigned int type, TPBoundInterface* pBound, TArray<int>* dSubHandle1, TArray<int>* dSubHandle2, bool includeSceneAsNULL);
	bool Frame_Process(TPRep* pRep, float time);
	void ClearWorld();
	void RemoveAll();
	unsigned int GenerateId_Rep();
	void Insert(TPRep* pRep);
	bool Remove(TPRep* pRep);
	bool Remove(TPBoundInterface* pBound);
	void SpaceBound_MarkAsDirty(TPBoundInterface* pBound);
	int debuglinetrace_type1;
	int debuglinetrace_type2;
	TPPhysicsInterface* debuglinetrace_if2;
	unsigned int m_uniqueId_Rep;
	TString m_desc;
	TGridSort* m_pGrid;
	// Members from m_dHashRep onward are not yet reconstructed.
};

#endif
