#ifndef COLLISIONBOUND_H
#define COLLISIONBOUND_H

#include "StdRtti.h"
#include "StdMathMatrix.h"
#include "StdMathQuat.h"
#include "StdIDString.h"
#include "TProperty.h"
class TPRep;
class TPCollisionSystem;
class TGridSortNode;
class TPMotionDelta;

class TPBoundBox
{
public:
	TVector min;
	TVector max;
	void Include(const TVector& point); void IncludeVelocity(const TVector& delta);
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


















	PROPERTY_RTTI(TPBoundInterface, TRTTI)
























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
	union
	{
		struct
		{
			unsigned int m_fClass;
			unsigned int m_fTestAgainst;
		} flags;
		unsigned long m_classTestIDs;
	};
	TIDString m_boundId;
};
















































































class TPBoundCylinder : public TPBoundInterface
{
public:
	PROPERTY_RTTI(TPBoundCylinder, TPBoundInterface)
	virtual ~TPBoundCylinder();
	TVector m_localCenter;
	TVector m_position;
	float m_radius;
	float m_height;
	virtual TVector GetCenter() const { TVector c = m_position; c.y += m_height * 0.5f; return c; }
	virtual void SetTransform(const TMatrix4& tm) { m_tm = tm; m_position = tm * m_localCenter; GenerateBound(); }
	void GenerateBound();
};



































class TPBoundSphere : public TPBoundInterface
{
public:
	PROPERTY_RTTI(TPBoundSphere, TPBoundInterface)
	virtual ~TPBoundSphere();
	TVector m_localCenter;
	TVector m_center;
	float m_radius;
	virtual TVector GetCenter() const { return m_center; }
	virtual void SetTransform(const TMatrix4& tm) { m_tm = tm; m_center = tm * m_localCenter; GenerateBound(); }
	void GenerateBound();
};

#endif
