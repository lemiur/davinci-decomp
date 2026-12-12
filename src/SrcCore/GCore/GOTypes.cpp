#include "GOTypes.h"
#include "IObject.h"
#include "GO.h"
#include "RenderManager.h"
#include "InstanceManager.h"

static const float DEGREES_TO_RADIANS = 0.01745329252f;
static const float RADIANS_TO_DEGREES = 57.29578f;
























void TRenderGameData::Counter_DisableRender()
{
	--m_renderEnabledCount;
	m_pObject->m_renderEnabled = false;
}


void TRenderGameData::Counter_EnableRender()
{
	++m_renderEnabledCount;
	if (m_renderEnabledCount > 0)
		m_pObject->m_renderEnabled = TGO::RenderEnabled(m_pObject);
}














void TRenderGameData::SetShadowInfo(TShadowInfo* pData)
{
	TRenderManager::Get()->SetShadow(pData, this);
}


void TRenderGameData::OrFlags(unsigned short flags)
{
	SetFlags(m_flags | flags);
}


void TRenderGameData::SetGroup(unsigned char group)
{
	if (group == m_group)
		return;

	m_group = group;
	TRenderManager::Get()->ObjectDirtyState(m_pObject);

}


void TRenderGameData::DefaultValues(IObject* pObject)
{
	m_pNextInGroup = m_pPrevInGroup = 0;
	m_pObject = pObject;

	m_pBoundSphere = 0;
	m_pRenderMeshShadow = 0;

	m_renderEnabledCount = 1;
	m_flags = 0;
	m_group = 1;
	m_drawOrderPriority = 1;

	m_managedInSector = -100;
	m_managedGroup = -1;
}







void TGHealth::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddFlt("Hit Points", current, 0, 0.0f, 100000);
}


void TCollisionParams_OBB::GeneratePoints(float x, float z, float y)
{
	if (x < 0.0f) x = -x;
	if (z < 0.0f) z = -z;
	if (y < 0.0f) y = -y;

	m_dCorner[0] = TVectorP(-x * 0.5f, 0.0f, -z * 0.5f);
	m_dCorner[1] = m_dCorner[0] + TVectorP(x, y, z);
}
void TCollisionParams_OBB::Create8Vectors(TVector* pDst) const
{
	pDst[0].Set(m_dCorner[0].x, m_dCorner[0].y, m_dCorner[0].z);
	pDst[1].Set(m_dCorner[0].x, m_dCorner[0].y, m_dCorner[1].z);
	pDst[2].Set(m_dCorner[0].x, m_dCorner[1].y, m_dCorner[0].z);
	pDst[3].Set(m_dCorner[0].x, m_dCorner[1].y, m_dCorner[1].z);
	pDst[4].Set(m_dCorner[1].x, m_dCorner[0].y, m_dCorner[0].z);
	pDst[5].Set(m_dCorner[1].x, m_dCorner[0].y, m_dCorner[1].z);
	pDst[6].Set(m_dCorner[1].x, m_dCorner[1].y, m_dCorner[0].z);
	pDst[7].Set(m_dCorner[1].x, m_dCorner[1].y, m_dCorner[1].z);
}






















































TRotation& TRotation::operator+=(const TRotation& other) // NONMATCHING: needs inline TVector arithmetic in ps2StdMathVector.h
{
	TVector vThis = Normal(axis);
	vThis *= DEGREES_TO_RADIANS * angle;

	TVector vOther = Normal(other.axis);
	vOther *= DEGREES_TO_RADIANS * other.angle;

	TVector vResult = vThis + vOther;
	axis = Normal(vResult);
	angle = RADIANS_TO_DEGREES * MSqrt(vResult.LengthSquared());

	return *this;
}























TQuat TRotation::ToQuat() const
{
	TAxisAngle aa;
	aa.x = axis.x;
	aa.y = axis.y;
	aa.z = axis.z;
	aa.w = DEGREES_TO_RADIANS * angle;
	return MQuatFromAxisAng(aa);
}


TMatrix3 TRotation::ToMatrix() const
{
	return MMatrix3FromQuat(ToQuat());
}


























// TMatrix3 TRotator::ToMatrix3(int pitchOrder, int yawOrder, int rollOrder) const // NONMATCHING: needs TMatrix3 constructors, Identity and operator* in StdMathMatrix.h
// {
// 	float sin, cos;

// 	sin = MSin(-m_pitch);
// 	cos = MCos(m_pitch);
// 	TMatrix3 mx(TVector(1, 0, 0), TVector(0, cos, -sin), TVector(0, sin, cos));
// 	sin = MSin(-m_yaw);
// 	cos = MCos(m_yaw);
// 	TMatrix3 my(TVector(cos, 0, sin), TVector(0, 1, 0), TVector(-sin, 0, cos));
// 	sin = MSin(m_roll);
// 	cos = MCos(m_roll);
// 	TMatrix3 mz(TVector(cos, -sin, 0), TVector(sin, cos, 0), TVector(0, 0, 1));

// 	TMatrix3 m;
// 	m.Identity();
// 	for (int i = 1; i < 4; ++i)
// 	{
// 		if (i == pitchOrder)
// 			m = m * mx;
// 		else if (i == yawOrder)
// 			m = m * my;
// 		else if (i == rollOrder)
// 			m = m * mz;
// 	}
// 	return m;

// }



// TMatrix4 TRotator::ToMatrix4(int pitchOrder, int yawOrder, int rollOrder) const // NONMATCHING: needs TMatrix4::Get_Matrix3 in StdMathMatrix.h
// {
// 	TMatrix4 m(true);
// 	*m.Get_Matrix3() = ToMatrix3(pitchOrder, yawOrder, rollOrder);
// 	return m;
// }





















TCollisionBound::TCollisionBound()
{
	m_radius = 16.0f;
	m_height = 64.0f;
	m_width = 64.0f;
	m_length = 64.0f;
	m_type = CB_NONE;

	m_pOwner = 0;
	m_nMyClass = 0;
	m_nMyTestAgainstClass = 0;
	m_vOffset.Zero();
}


void TCollisionBound::Init(IObject* owner, unsigned int myClass, unsigned int myTestAgainstClass, const TVector& offset) // NONMATCHING: needs inline TVector arithmetic in ps2StdMathVector.h
{
	TGO::Collision_SetParams(owner, 2, 0);
	switch (m_type)
	{
	case CB_CYLINDER:
		m_handle = TGO::Collision_Create(owner, TCollisionParams_Cylinder(m_radius, m_height, offset, myClass, myTestAgainstClass));
		break;
	case CB_SPHERE:
		m_handle = TGO::Collision_Create(owner, TCollisionParams_Sphere(m_radius, myClass, myTestAgainstClass));
		break;
	case CB_BOX:
		TCollisionParams_OBB box(offset, myClass, myTestAgainstClass);
		box.GeneratePoints(m_length, m_width, m_height);
		box.m_originOffset = offset + m_vOffset;
		m_handle = TGO::Collision_Create(owner, box);
		break;
	}

	m_pOwner = owner;
	m_nMyClass = myClass;
	m_nMyTestAgainstClass = myTestAgainstClass;
	m_vOffset = offset;
}


bool TCollisionBound::Update() // NONMATCHING: CodeWarrior inlines GeneratePoints instead of calling it
{
	bool bReturn = false;

	switch (m_type)
	{
	case CB_CYLINDER:
	{
		TCollisionParams_Cylinder* pCylinder = rtti_cast<TCollisionParams_Cylinder>(TGO::Collision_Get(m_pOwner, m_handle));
		if (pCylinder)
		{
			pCylinder->m_radius = m_radius;
			pCylinder->m_height = m_height;
			pCylinder->m_myClass = m_nMyClass;
			pCylinder->m_testAgainstClass = m_nMyTestAgainstClass;
			pCylinder->m_offset = m_vOffset;

			bReturn = TGO::Collision_Update(m_pOwner, *pCylinder);
		}
		break;
	}
	case CB_SPHERE:
	{
		TCollisionParams_Sphere* pSphere = rtti_cast<TCollisionParams_Sphere>(TGO::Collision_Get(m_pOwner, m_handle));
		if (pSphere)
		{
			pSphere->m_radius = m_radius;
			bReturn = TGO::Collision_Update(m_pOwner, *pSphere);
		}
		break;
	}
	case CB_BOX:
	{
		TCollisionParams_OBB* pBox = rtti_cast<TCollisionParams_OBB>(TGO::Collision_Get(m_pOwner, m_handle));
		if (pBox)
		{
			pBox->GeneratePoints(m_length, m_width, m_height);
			pBox->m_originOffset = m_vOffset;
			bReturn = TGO::Collision_Update(m_pOwner, *pBox);
		}
		break;
	}
	}

	return bReturn;
}

static const unsigned short BOUND_PROPERTY = 2;
void TCollisionBound::Prop_Serialize(TScriptDef* pScriptDef) // NONMATCHING: version constant loads and register allocation differ
{
	pScriptDef->Prop_AddFlt("Radius", m_radius, 0, 1.0f, 1.0e38f)->nSlayEdPropType = BOUND_PROPERTY;
	pScriptDef->Prop_AddFlt("Height", m_height, 0, 1.0f, 1.0e38f)->nSlayEdPropType = BOUND_PROPERTY;
	pScriptDef->Prop_AddFlt("Width", m_width, 0, 1.0f, 1.0e38f)->nSlayEdPropType = BOUND_PROPERTY;
	pScriptDef->Prop_AddFlt("Length", m_length, 0, 1.0f, 1.0e38f)->nSlayEdPropType = BOUND_PROPERTY;

	const char* pDescBounds[] =
	{
		"None",
		"Cylinder",
		"Sphere",
		"Box",
		0
	};

	pScriptDef->Prop_AddDrp("Bound Type", (unsigned int&)m_type, 0, pDescBounds)->nSlayEdPropType = BOUND_PROPERTY;
}











































// bool TCollisionBound::ContainsWorldPoint(const TVector& v) const // NONMATCHING: needs the rigid transform inverse in StdMathMatrix.h
// {
// 	if (m_pOwner)
// 	{
// 		TMatrix4 inverse;
// 		inverse.Inverse(m_pOwner->Mtx_GetWorld());
// 		return ContainsPoint(inverse * v);
// 	}
// 	return false;
// }



bool TCollisionBound::ContainsPoint(const TVector& v) const // NONMATCHING: needs inline TVector::LengthSquared in ps2StdMathVector.h
{
	switch (m_type)
	{
	case CB_CYLINDER:
		return v.y >= 0.0f && v.y <= m_height && v.x * v.x + v.z * v.z <= m_radius * m_radius;
	case CB_SPHERE:
		return v.LengthSquared() <= m_radius * m_radius;
	case CB_BOX:
	{
		float halfX = 0.5f * m_length;
		float halfZ = 0.5f * m_width;
		return v.y >= 0.0f && v.y <= m_height && v.x >= -halfX && v.x <= halfX && v.z >= -halfZ && v.z <= halfZ;
	}
	}


	return false;
}


void TCollisionBound::Resize(float units)
{
	switch (m_type)
	{
	case CB_CYLINDER:
		m_vOffset.y -= units;
		m_height += 2.0f * units;
		// Fall through to expand the radius too.
	case CB_SPHERE:
		m_radius += units;
		break;
	case CB_BOX:
		m_vOffset.y -= units;
		m_length += 2.0f * units;
		m_width += 2.0f * units;
		m_height += 2.0f * units;
		break;
	}
	Update();
}




void CollisionClass::Prop_Serialize(TScriptDef* pScriptDef, unsigned int& flags)
{
	pScriptDef->_fl_Prop_AddFlg_Begin("Collision Flags", flags, 0, "GOTypes.cpp", __LINE__);
	pScriptDef->Prop_AddFlgBit("Scene", flags, 0, SCENE);
	pScriptDef->Prop_AddFlgBit("Static Objects and Brushes", flags, 0, STATIC_OBJECTS);
	pScriptDef->Prop_AddFlgBit("Moving Brushes", flags, 0, MOVING_BRUSHES);
	pScriptDef->Prop_AddFlgBit("Characters", flags, 0, CHARACTERS);
	pScriptDef->Prop_AddFlgBit("Pickups", flags, 0, PICKUPS);
	pScriptDef->Prop_AddFlgBit("Offensive Capsules", flags, 0, OFFENSIVE_CAPSULES);
	pScriptDef->Prop_AddFlgBit("Defensive Capsules", flags, 0, DEFENSIVE_CAPSULES);
	pScriptDef->Prop_AddFlg_End();
}
