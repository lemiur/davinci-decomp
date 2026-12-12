#ifndef TBONEBUMPCOLLECTION_H
#define TBONEBUMPCOLLECTION_H

#include "TBoneBumpCollision.h"
#include "StdDynArray.h"

template <class T> class THash;

class TPushBoneData
{
public:
	TVector m_bonePos;
	TVector m_traceSourcePos;
	TVector m_hitPoint;
	int m_Flags;
	float m_radius;
	float m_pushBackStrength;
};

class TBoneBumpCollection
{
public:
	TBoneBumpCollection(ICharacter* pHandledChar, float delayTime, TArray<TPushBoneData>* handleBumpScratchPad);
	~TBoneBumpCollection();
	bool BoneIsHandled(short idx) const;
	bool InsertCollisionBump(TBoneBumpCollision* pNewCollision, bool isActive);
	bool AddCollisionSphere(float radius, short idx, bool isActive, TBoneBumpCollision::HANDLING_MODE mode,
		float pushBackStrength, const TVector& offset, TBoneBumpCollision::OFFSET_HANDLING offsetHandlingMode,
		int sphereID, const TIDString& name);
	void Reset(const TGTickParams& params);
	bool Tick(const TGTickParams& params);
	void GetBumps(TArray<TBoneBumpCollision*>& bumps) const;

private:
	THash<TArray<TBoneBumpCollision*>*>* m_pHandledBumps;
	ICharacter* m_pHandledChar;
	TArray<TPushBoneData>* m_dPushBoneCollection;
	bool m_collectionIsColliding;
	bool m_collectionIsCollidingOnDifferentSurfaces;
	bool m_bCleanupBoneCollection;
	float m_alignTimer;
	float m_alignTimeMax;
	TCollision* m_pFirstCollisionData;
	TVector m_averageCollisionDirection;
	TArray<TBoneBumpCollision*> m_dBumpedThisTick;
};

#endif
