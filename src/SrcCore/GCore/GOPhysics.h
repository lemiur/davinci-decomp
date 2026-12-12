#ifndef GOPHYSICS_H
#define GOPHYSICS_H

#include "StdRtti.h"
#include "StdDynArray.h"
#include "GOTypes.h"

class IObject;
class TPRep;
class TPBoundInterface;

class TPPhysicsInterface : public TRTTI
{
};
























// Members after m_dItem (m_tickVelocity at +0x30 through m_pTargetMatrix at +0x7c) are not declared yet.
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
	};

	bool AllowNonverticalRotation();
























































	bool m_ignoreDynamics;
	unsigned char m_overlapDetectionMode;
	IObject* m_pMovedBy;
	IObject* m_pObject;
	bool m_enabled;
	TPRep* m_pRep;
	unsigned int m_mode;
	TArray<TItem> m_dItem;
};

#endif
