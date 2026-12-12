#ifndef TPCOLLISIONSYSTEM_H
#define TPCOLLISIONSYSTEM_H

class TVector;
class TPCollisionSystem
{
public:
	static TPCollisionSystem* GetPrimarySystem();
	bool Query_PointInSolid(const TVector& point, float radius, bool testScene, bool testLocalBSPs, unsigned int typeOverride);
	// Instance members not yet reconstructed.
};

#endif
