#ifndef GOTYPES_H
#define GOTYPES_H
#include "StdCollide.h"
#include "StdRtti.h"
#include "StdIDString.h"
#include "StdMathVector.h"
#include "StdMathQuat.h"
#include "TProperty.h"
#include "stdMemory.h"
#include "RenderManager.h"

class TScriptDef;
class IObject;
class TCollisionInterface;
namespace CollisionClass
{
	enum
	{
		SCENE = 1 << 0,
		STATIC_OBJECTS = 1 << 1,
		MOVING_BRUSHES = 1 << 2,
		CHARACTERS = 1 << 3,
		PICKUPS = 1 << 4,
		OFFENSIVE_CAPSULES = 1 << 5,
		DEFENSIVE_CAPSULES = 1 << 6
	};

	void Prop_Serialize(TScriptDef* pScriptDef, unsigned int& flags);
}














































































































enum ECollisionParamsType
{
	COLLISIONPARAMSTYPE_Undef = 0,
	COLLISIONPARAMSTYPE_BSP = 1,
	COLLISIONPARAMSTYPE_Cylinder = 2,
	COLLISIONPARAMSTYPE_OBB = 3,
	COLLISIONPARAMSTYPE_Sphere = 4,
	COLLISIONPARAMSTYPE_Capsules = 5,
	COLLISIONPARAMSTYPE_Count = 6
};
class TCollisionParams : public TRTTI
{
public:












	PROPERTY_RTTI(TCollisionParams, TRTTI)
	TCollisionParams() : m_handle(0), m_indexHandle(0), m_myClass(0), m_testAgainstClass(0), m_alwaysAllowResize(true), m_type(COLLISIONPARAMSTYPE_Undef) {}
	TCollisionParams(const TCollisionParams& copy) : m_handle(copy.m_handle), m_indexHandle(copy.m_indexHandle), m_myClass(copy.m_myClass),
		m_testAgainstClass(copy.m_testAgainstClass), m_alwaysAllowResize(copy.m_alwaysAllowResize), m_type(copy.m_type)
	{
		m_name = copy.m_name;
	}
	virtual ~TCollisionParams() {}
	virtual TCollisionParams* Duplicate() const = 0;
	void* m_handle;
	int m_indexHandle;
	unsigned int m_myClass;
	unsigned int m_testAgainstClass;
	bool m_alwaysAllowResize;
	ECollisionParamsType m_type;
	TIDString m_name;
};




// TCollisionParams_BSP -- collide against a brush's own BSP collision data.
class TCollisionParams_BSP : public TCollisionParams
{
public:
	PROPERTY_RTTI(TCollisionParams_BSP, TCollisionParams)
	TCollisionParams_BSP() : m_pCollision(0), m_radius(0) { m_type = COLLISIONPARAMSTYPE_BSP; }

	virtual TCollisionParams* Duplicate() const { return new TCollisionParams_BSP(*this); }
	TCollisionInterface* m_pCollision;
	float m_radius;
};
class TCollisionParams_Cylinder : public TCollisionParams
{
public:

	PROPERTY_RTTI(TCollisionParams_Cylinder, TCollisionParams)

	TCollisionParams_Cylinder(float radius, float height, const TVector& offset, unsigned int myClass, unsigned int testAgainst)
		: m_radius(radius), m_height(height), m_offset(offset)
	{
		m_type = COLLISIONPARAMSTYPE_Cylinder;
		m_myClass = myClass;
		m_testAgainstClass = testAgainst;
	}
	virtual TCollisionParams* Duplicate() const { return new TCollisionParams_Cylinder(*this); }

	float m_radius;
	float m_height;
	TVector m_offset;
};
class TCollisionParams_Sphere : public TCollisionParams
{
public:
	PROPERTY_RTTI(TCollisionParams_Sphere, TCollisionParams)
	TCollisionParams_Sphere(float radius, unsigned int myClass, unsigned int testAgainst) : m_radius(radius)
	{
		m_offset.Zero();
		m_type = COLLISIONPARAMSTYPE_Sphere;
		m_myClass = myClass;
		m_testAgainstClass = testAgainst;
	}
	virtual TCollisionParams* Duplicate() const { return new TCollisionParams_Sphere(*this); }
	float m_radius;
	TVector m_offset;
};
class TCollisionParams_OBB : public TCollisionParams
{
public:
	void GeneratePoints(float x, float z, float y);
	PROPERTY_RTTI(TCollisionParams_OBB, TCollisionParams)
	TCollisionParams_OBB(const TVector& offset, unsigned int myClass, unsigned int testAgainst) : m_originOffset(offset)
	{
		m_type = COLLISIONPARAMSTYPE_OBB;
		m_myClass = myClass;
		m_testAgainstClass = testAgainst;
		MemSet(m_dCorner, 0, sizeof(m_dCorner));
	}

	void Create8Vectors(TVector* pDst) const;
	TCollisionParams_OBB(const TCollisionParams_OBB& copy) : TCollisionParams(copy), m_originOffset(copy.m_originOffset)
	{ MemCpy(m_dCorner, copy.m_dCorner, sizeof(m_dCorner)); }
	virtual TCollisionParams* Duplicate() const { return new TCollisionParams_OBB(*this); }
	TVectorP m_dCorner[2];
	TVectorP m_originOffset;
};


class TCollisionParams_Capsules : public TCollisionParams
{
public:

	PROPERTY_RTTI(TCollisionParams_Capsules, TCollisionParams)
	TCollisionParams_Capsules()
	{
		m_worldSpace = false;
		m_dCapsule = 0;
		m_type = COLLISIONPARAMSTYPE_Capsules;
		m_myClass = 0;
		m_testAgainstClass = 0;
	}


	virtual TCollisionParams* Duplicate() const { return new TCollisionParams_Capsules(*this); }
	bool m_worldSpace;
	TArray<TCapsuleDef>* m_dCapsule;
	TCapsuleDef m_singleCapsule;
};



























class TCollisionBound
{
public:
	TCollisionBound();
	void Init(IObject* owner, unsigned int myClass, unsigned int myTestAgainstClass, const TVector& offset);
	bool Update();
	void Prop_Serialize(TScriptDef* pScriptDef);
	bool ContainsWorldPoint(const TVector& v) const;
	bool ContainsPoint(const TVector& v) const;
	void Resize(float units);

	float m_radius;
	float m_height;
	float m_width;
	float m_length;
	enum { CB_NONE, CB_CYLINDER, CB_SPHERE, CB_BOX } m_type;
	int m_handle;
	IObject* m_pOwner;
	unsigned int m_nMyClass;
	unsigned int m_nMyTestAgainstClass;
	TVector m_vOffset;
};























































































































































































































































class TRotation
{
public:
	void Set(const TMatrix3& matrix);
	TVector axis;
	float angle;
	TRotation(const TVector& axis, float angle) : axis(axis), angle(angle) { }
	TRotation& operator+=(const TRotation& other);
	TRotation() : axis(0, 1, 0), angle(0) { }
	TQuat ToQuat() const;
	TMatrix3 ToMatrix() const;
};

class TCollisionResponseParams
{
public:
	TVector vNormal;
	TVector vVelocity;
	TRotation rotAngularVelocity;
	float fElasticity;
	float fFrictionStopEffect;
	float fRandomness;
	TVector vCollisionPoint;
	TVector vCenterOfMass;
	float fMaxSpeed;
	float fMaxAngleDegrees;
};

class TRotator
{
public:
	float m_pitch;
	float m_yaw;
	float m_roll;

	TMatrix3 ToMatrix3(int pitchOrder, int yawOrder, int rollOrder) const;
	TMatrix4 ToMatrix4(int pitchOrder, int yawOrder, int rollOrder) const;
};

inline void TRotation::Set(const TMatrix3& matrix)
{
	TQuat q = MQuatFromMatrix3(matrix);
	TAxisAngle aa = MAxisAngFromQuat(q);
	axis.Set(aa.x, aa.y, aa.z);
	angle = 57.29578f * aa.w;
}


































































class TShadowInfo;
class TRenderDataBoundSphere;


class TGHealth
{
public:
	bool isDead;
	float current;
	float max;
	void Prop_Serialize(TScriptDef* pScriptDef);
};

class TRenderGameData
{
public:
	void Counter_DisableRender();
	void Counter_EnableRender();
	void SetFlags(unsigned short flags);
	void OrFlags(unsigned short flags);
	void SetGroup(unsigned char group);
	void DefaultValues(IObject* pObject);
	void SetShadowInfo(TShadowInfo* pData);
	TRenderGameData* m_pNextInGroup;
	TRenderGameData* m_pPrevInGroup;
	IObject* m_pObject;
	TRenderDataBoundSphere* m_pBoundSphere;
	TShadowInfo* m_pRenderMeshShadow;
	unsigned short m_flags;
	signed char m_renderEnabledCount;
	unsigned char m_group;
	unsigned char m_drawOrderPriority;
	short m_managedInSector;
	short m_managedGroup;
	short m_pad; // DWARF: short m_pad at +0x1e
};




inline void TRenderGameData::SetFlags(unsigned short flags)
{
	const unsigned short dirtyFlags = 0x6;
	unsigned short changed = m_flags ^ flags;
	m_flags = flags;
	if (changed & dirtyFlags)
		TRenderManager::Get()->ObjectDirtyState(m_pObject);
}

class TGDamage
{
public:
	TGDamage() : pObject(0), pObjectAttacker(0), damage(0.0f),
		vImpactPoint(0, 0, 0), vImpactVelocity(0, 0, 0), boundsIndex(-1)
	{
		nDamageType = cDamageType = 0;
	}

	IObject* pObject;
	IObject* pObjectAttacker;
	float damage;
	TVector vImpactPoint;
	TVector vImpactVelocity;
	int boundsIndex;
	unsigned int nDamageType;
	unsigned int cDamageType;
};

class TEventParams_InitiateDeath
{
public:
	float m_delayTime;
	bool m_disallow;
	const TGDamage* m_pDamage;
};

class TEventParams_Die
{
public:
	IObject* m_pKilledBy;
	bool m_allowDeath;
	const TGDamage* m_pDamage;
};

class TEventParams_TakeDamage
{
public:
	IObject* m_pAttacker;
	const TGDamage* m_pDamage;
	TGHealth* m_healthBefore;
	TGHealth* m_healthAfter;
	bool m_bDestroyObject;
};

#endif
