#ifndef GOPHYSICS_H
#define GOPHYSICS_H

#include "StdRtti.h"
#include "StdDynArray.h"
#include "GOTypes.h"
#include "StdMathQuat.h"
#include "StdMathMatrix.h"

class IObject;
class TPRep;
class TPBoundInterface;

class TPPhysicsInterface : public TRTTI
{
};

class TPCollisionSystem;
class TCapsulesTrivialBoundData;




















class TIC_Physics : public TPPhysicsInterface
{
public:




	class TItem
	{
	public:
		bool m_enabled;
		TCollisionParams* m_pParams;
		TCollisionParams* m_pReturned;
		TPBoundInterface* m_pBound;
		void Enable(bool status, TIC_Physics* pOwner);
	};
	TIC_Physics(IObject* pObject, unsigned int mode, TPCollisionSystem* pSystem);
	bool AllowNonverticalRotation();
	void SystemEnable(TPCollisionSystem* pSystem);
	void EnableAll(bool status);
	bool Enabled();
	int Create(const TCollisionParams& pParams);
	TCollisionParams* Get(int handle);
	bool Update(const TCollisionParams& pParams);
	void UpdateCapsules(int handle, const TCapsulesTrivialBoundData& trivialBound, bool bFirstTime);


	bool Enabled(int handle) const { return m_dItem[handle].m_enabled; }
	int Count() const { return m_dItem.Length(); }
	void ReviseTouchList();












































	bool m_ignoreDynamics;
	unsigned char m_overlapDetectionMode;
	IObject* m_pMovedBy;
	IObject* m_pObject;
	bool m_enabled;
	TPRep* m_pRep;
	unsigned int m_mode;
	TArray<TItem> m_dItem;
	TVector m_tickVelocity;
	TVector m_tickDeltaOffset;
	TQuat m_tickDeltaRot;
	float m_tElapsed;
	float m_tTotal;
	unsigned int m_globalIgnoreCollisions;
	int m_collisionCount;
	unsigned char unk70[12]; // m_dSurfaceContacted
	TMatrix4* m_pTargetMatrix;
};

#endif
