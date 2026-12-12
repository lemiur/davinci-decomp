#ifndef COLLISIONBOUND_H
#define COLLISIONBOUND_H

#include "StdRtti.h"
#include "StdMathMatrix.h"
#include "StdMathQuat.h"
#include "StdIDString.h"

class TPRep;
class TPCollisionSystem;
class TGridSortNode;
class TPMotionDelta;

class TPBoundBox
{
public:
	TVector min;
	TVector max;
};

class TPBoundSpaceDef
{
public:
	unsigned char x1, x2, y1, y2, z1, z2;
	bool valid;
	unsigned char pad; // DWARF: unsigned char pad at +0x7.
};

class TPBoundInterface : public TRTTI
{
public:
	virtual ~TPBoundInterface();
	virtual void Init(unsigned int myClass, unsigned int testAgainstClass);
	virtual void TestFlag_Clear(unsigned int testAgainstClass);
	virtual void TestFlag_Set(unsigned int testAgainstClass);
	virtual void SetEnabled(bool enabled);
	virtual TVector GetCenter() const = 0;











































	virtual TVector GetVolumeCenter() const { return GetCenter(); }
	virtual void SetTransform(const TMatrix4& tm) = 0;
	virtual void GetMotionDelta(TPMotionDelta& dst, float time);

	TPRep* m_pOwner;
	TPBoundInterface* m_pNext;
	TPCollisionSystem* m_pSystem;
	int m_externalHandle;
	unsigned short m_uniqueId;
	bool m_enabled;
	bool m_angularDeltaValid;
	TPBoundSpaceDef m_intBound;
	TGridSortNode* m_pSortGrid;
	TPBoundInterface* m_pContainerNext;
	TPBoundInterface* m_pContainerPrev;
	unsigned int m_type;
	TPBoundBox m_bound;
	TMatrix4 m_tm;
	TVector m_linearVelocity;
	TQuat m_angularDelta;
	// Members after m_angularDelta not yet reconstructed.
};

#endif
