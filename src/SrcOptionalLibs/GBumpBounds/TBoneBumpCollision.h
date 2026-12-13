#ifndef TBONEBUMPCOLLISION_H
#define TBONEBUMPCOLLISION_H

#include "StdCollide.h"
#include "StdIDString.h"

class ICharacter;
class IObject;
class TGTickParams;

class TBoneBumpSphere
{
public:
	TBoneBumpSphere(float radius) : m_radius(radius) {}
	float m_radius;
};

class TBoneBumpCollision
{
public:
	enum HANDLING_MODE { BUMP_BACK = 0, BUMP_HORIZONTAL = 2 }; // Names inferred from the two push paths in Tick.
	enum OFFSET_HANDLING { OFFSET_NONE, LOCAL_BONE_COORDS, CHARACTER_COORDS };

	TBoneBumpCollision(ICharacter* pCharacterHandled, short idx, float radius, HANDLING_MODE mode,
		float pushBackStrength, const TVector& offset, OFFSET_HANDLING offsetHandlingMode,
		int sphereID, const TIDString&);
	~TBoneBumpCollision();
	bool UpdateBound();
	bool ShouldCharacterBeBlockedByObject(IObject* pObjectCollided) const;
	bool BumpBoundTrackAssignedBone();
	void ApplyOffsetVector(TVector& outVec) const;
	bool AttachBoundToBone();
	bool TickBumpAlignment(const TGTickParams&);

	bool m_alignWithBone;
	bool m_isInsideSolid;
	bool m_bCollidingLastTick;
	short m_boneAlignIndex;
	int m_ID;
	HANDLING_MODE m_operationMode;
	ICharacter* m_pCharacterHandled;
	IObject* m_pObjectCollision;
	float m_pushBackStrength;
	OFFSET_HANDLING m_offsetMode;
	unsigned int m_testPhysicsClass;
	TBoneBumpSphere m_bumpCollisionData;
	TCollision m_currentCollisionInformation;
	TVector m_offsetFromBone;
	TVector m_pointOnBody;
	TVector m_directionVector;
	TVector m_boneBoundSurfacePt;
	TVector m_lastBumpPosition;
	TVector m_bumpPosition;
};

#endif
