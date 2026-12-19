// Line table: TParticleSynthEmitterObject.h, ps2_vu0.h
#include "TParticleSynthEmitterObject.h"
#include "GO.h"
#include "InstanceManager.h"

// The cylinder's cap and shell weights and its shell angle.
#define FX_PI 3.14159274f
#define FX_TWO_PI (2.0f * FX_PI)

// The editor's names for m_Object's shapes.
char* pGeometryTypes[6] = { "Sphere", "Plane", "Rectangle", "Cylinder", "Cone", 0 };














TParticleSynthEmitterObject::TParticleSynthEmitterObject()
{
	// Each extent sets its minimum, then its maximum, on one line (SHH calls the same two setters).

	m_Width.SetMinimum(0.0f); m_Width.SetMaximum(30.0f);
	m_Height.SetMinimum(0.0f); m_Height.SetMaximum(30.0f);
	m_Depth.SetMinimum(0.0f); m_Depth.SetMaximum(30.0f);
	m_Dims = TVector(1.0f, 1.0f, 1.0f);
	m_Object = 0;

	m_Types = tecGeometry;
}

TParticleSynthEmitterObject::~TParticleSynthEmitterObject()
{

}

void TParticleSynthEmitterObject::Copy(TParticleSynthEmitter* pSrcEmitter)
{
	TParticleSynthEmitter::Copy(pSrcEmitter);

	if (pSrcEmitter->m_Types == tecGeometry)
	{
		TParticleSynthEmitterObject* pEmitObject = (TParticleSynthEmitterObject*)pSrcEmitter;
		m_Object = pEmitObject->m_Object;
		m_Width = pEmitObject->m_Width;
		m_Height = pEmitObject->m_Height;
		m_Depth = pEmitObject->m_Depth;
	}
}

void TParticleSynthEmitterObject::GenerateBox()
{
	GetPoint() = TVector(0.0f, 0.0f, 0.0f);
	TParticleSynthEmitter::GetVector() = TGO::RandNormal();

	if (m_Flags & EMIT_SHELL)
	{
		int nWalls = 4;
		if (m_Flags & EMIT_TOP) nWalls++;
		if (m_Flags & EMIT_BOTTOM) nWalls++;

		int nWallSelected = TGO::RandInt(nWalls);


		GetPoint().x = TGO::RandInRange(-m_Dims.x, m_Dims.x);
		GetPoint().y = TGO::RandInRange(-m_Dims.y, m_Dims.y);
		GetPoint().z = m_Dims.z;

		if (m_Flags & EMIT_ALONG_NORMAL)
		{
			TParticleSynthEmitter::GetVector().Set(0.0f, 0.0f, 1.0f);

			if (m_Flags & EMIT_NORMAL_INWARD)
			{
				TParticleSynthEmitter::GetVector().z *= -1.0f;
			}
		}
		else
		{
			TParticleSynthEmitter::GetVector() = TGO::RandNormal();
		}

		switch (nWallSelected)
		{
			case 1:
			{
				GetPoint().z *= -1.0f;
				TParticleSynthEmitter::GetVector().z *= -1.0f;
				break;
			}
			case 2:
			{
				GetPoint().Set(GetPoint().z, GetPoint().y, GetPoint().x);
				TParticleSynthEmitter::GetVector().Set(TParticleSynthEmitter::GetVector().z, TParticleSynthEmitter::GetVector().y, TParticleSynthEmitter::GetVector().x);
				break;
			}
			case 3:
			{
				GetPoint().Set(-GetPoint().z, GetPoint().y, GetPoint().x);
				TParticleSynthEmitter::GetVector().Set(-TParticleSynthEmitter::GetVector().z, TParticleSynthEmitter::GetVector().y, TParticleSynthEmitter::GetVector().x);
				break;
			}
		}

	}
	else
	{
		GetPoint().x = TGO::RandInRange(-m_Dims.x, m_Dims.x);
		GetPoint().y = TGO::RandInRange(-m_Dims.y, m_Dims.y);
		GetPoint().z = TGO::RandInRange(-m_Dims.z, m_Dims.z);

		if (m_Flags & EMIT_ALONG_NORMAL)
		{
			TParticleSynthEmitter::GetVector() = GetPoint();
			TParticleSynthEmitter::GetVector().Normalize();

			if (m_Flags & EMIT_NORMAL_INWARD)
			{
				TParticleSynthEmitter::GetVector() *= -1.0f;
			}
		}
		else
		{
			TParticleSynthEmitter::GetVector() = TGO::RandNormal();
		}
	}
}

void TParticleSynthEmitterObject::GenerateSphere()
{
	TVector aPoint = TGO::RandNormal();
	GetPoint() = aPoint;

	if (!(m_Flags & EMIT_SHELL))
	{
		GetPoint() *= TGO::Rand(1.0f);
	}


	if ((m_Flags & EMIT_TOP) || (m_Flags & EMIT_BOTTOM))
	{




		GetPoint() = GetPoint() * m_Dims;

		if (!(m_Flags & EMIT_TOP) && GetPoint().y > 0.0f)
		{
			GetPoint().y = -GetPoint().y;
		}

		if (!(m_Flags & EMIT_BOTTOM) && GetPoint().y < 0.0f)
		{
			GetPoint().y = -GetPoint().y;
		}
	}
	else
	{
		GetPoint().x = 0.0f;
		GetPoint().y = 0.0f;
		GetPoint().z = 0.0f;
	}

	if (m_Flags & EMIT_ALONG_NORMAL)
	{
		TParticleSynthEmitter::GetVector() = GetPoint();
		TParticleSynthEmitter::GetVector().Normalize();

		if (m_Flags & EMIT_NORMAL_INWARD)
		{
			TParticleSynthEmitter::GetVector() *= -1.0f;
		}
	}
	else
	{
		TParticleSynthEmitter::GetVector() = TGO::RandNormal();
	}
}


// A plane emitter: a random point on the X-Z rectangle, emitting along +Y (or -Y) or in a random direction.
inline void TParticleSynthEmitterObject::GeneratePlane()
{
	GetPoint().x = TGO::RandInRange(-m_Dims.x, m_Dims.x);
	GetPoint().y = 0.0f;
	GetPoint().z = TGO::RandInRange(-m_Dims.z, m_Dims.z);
	if (m_Flags & EMIT_ALONG_NORMAL)
	{
		TParticleSynthEmitter::GetVector().Set(0.0f, 1.0f, 0.0f);
		if (m_Flags & EMIT_NORMAL_INWARD)
			TParticleSynthEmitter::GetVector().y *= -1.0f;
	}
	else
		TParticleSynthEmitter::GetVector() = TGO::RandNormal();
}

// A point on the cylinder's (or cone's) side: its height from fRandom, its angle at random, emitting outward.
inline void TParticleSynthEmitterObject::CylinderShellEmission(TVector& vPoint, TVector& vDirection, float fRandom)
{
	vPoint.y = m_Dims.y * (1.0f - fRandom) + (-m_Dims.y) * fRandom;
	float fAngle = TGO::Rand(FX_TWO_PI);
	vPoint.x = MCos(fAngle);
	vPoint.z = MSin(fAngle);

	vDirection.x = vPoint.x;
	vDirection.y = 0.0f;
	vDirection.z = vPoint.z;

	switch (m_Object)
	{
		case 3:
			vPoint.x *= m_Dims.x;
			vPoint.z *= m_Dims.z;
			break;
		case 4:
			vPoint.x *= m_Dims.x * fRandom;
			vPoint.z *= m_Dims.z * fRandom;
			break;
	}
}

// A point on a cap: a random point of the unit disc scaled to the cylinder, emitting along +Y.
inline void TParticleSynthEmitterObject::DiskEmission(TVector& vPoint, TVector& vDirection)
{
	TVector2 vcPnt = TGO::RandInUnitCircle();
	GetPoint().x = vcPnt.x * m_Dims.x;
	GetPoint().z = vcPnt.y * m_Dims.z;
	GetPoint().y = m_Dims.y;
	TParticleSynthEmitter::GetVector().x = 0.0f;
	TParticleSynthEmitter::GetVector().y = 1.0f;
	TParticleSynthEmitter::GetVector().z = 0.0f;
}











void TParticleSynthEmitterObject::GenerateCylinder()
{
	float fTotal = 0.0f;
	float fTopCap = 0.0f;
	float fBottomCap = 0.0f;
	float fSurface;



	if ((m_Flags & EMIT_TOP) && m_Object != 4)
	{
		fTopCap = FX_PI;
		fTotal = fTopCap;
	}

	if (m_Flags & EMIT_BOTTOM)
	{
		fBottomCap = fTotal + FX_PI;
		fTotal = fBottomCap;
	}

	if (m_Flags & EMIT_SHELL)
	{
		fTotal = fSurface = fTotal + m_Dims.y * FX_TWO_PI;
	}


	float fRandom = TGO::Rand(fTotal);

	if (fRandom < fTopCap)
	{
		DiskEmission(GetPoint(), TParticleSynthEmitter::GetVector());
	}
	else if (fRandom < fBottomCap)
	{
		DiskEmission(GetPoint(), TParticleSynthEmitter::GetVector());
		GetPoint().y *= -1.0f;
		TParticleSynthEmitter::GetVector().y *= -1.0f;
	}
	else
	{
		CylinderShellEmission(GetPoint(), TParticleSynthEmitter::GetVector(), TGO::Rand(1.0f));
	}

	if (!(m_Flags & EMIT_ALONG_NORMAL))
	{
		TParticleSynthEmitter::GetVector() = TGO::RandNormal();
	}

	if (m_Flags & EMIT_NORMAL_INWARD)
	{
		TParticleSynthEmitter::GetVector() *= -1.0f;
	}
}

bool TParticleSynthEmitterObject::GetVector(TVector& aPosition, TVector& aDirection)
{
	bool bSuccess = true;



	switch (m_Object)
	{
		case 2:
			GenerateBox();
			break;
		case 1:
			GeneratePlane();
			break;
		case 0:
			GenerateSphere();
			break;
		case 3:
			GenerateCylinder();
			break;
		case 4:
			GenerateCylinder();
			break;
		default:
			bSuccess = false;
			break;
	}
	aPosition = GetPoint();
	aDirection = TParticleSynthEmitter::GetVector();

	return bSuccess;
}

void TParticleSynthEmitterObject::UpdateEmitter()
{
	m_Dims.x = m_Width.Result();
	m_Dims.y = m_Height.Result();
	m_Dims.z = m_Depth.Result();
	m_fTempVelocity = m_fVelocity.Result();
}

void TParticleSynthEmitterObject::Prop_Serialize(TScriptDef* pDef)
{
	TParticleSynthEmitter::Prop_Serialize(pDef);

	pDef->Prop_AddDrp("Emitter Geometry", m_Object, 0, pGeometryTypes)->nSlayEdPropType = 2;
	pDef->_fl_Prop_AddGrp("Width", m_Width, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;
	pDef->_fl_Prop_AddGrp("Height", m_Height, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;
	pDef->_fl_Prop_AddGrp("Depth", m_Depth, 0, __FILE__, __LINE__)->nSlayEdPropType = 2;

	pDef->_fl_Prop_AddFlg_Begin("Options", m_Flags, 0, __FILE__, __LINE__);
	pDef->Prop_AddFlgBit("Cap - Top", m_Flags, 0, EMIT_TOP);
	pDef->Prop_AddFlgBit("Cap - Bottom", m_Flags, 0, EMIT_BOTTOM);
	pDef->Prop_AddFlgBit("Normal - Direction", m_Flags, 0, EMIT_ALONG_NORMAL);
	pDef->Prop_AddFlgBit("Normal - Flip", m_Flags, 0, EMIT_NORMAL_INWARD);
	pDef->Prop_AddFlgBit("Surface", m_Flags, 0, EMIT_SHELL);
	pDef->Prop_AddFlg_End();
}

void TParticleSynthEmitterObject::Serialize(TArchive& aArchive)
{
	TParticleSynthEmitter::Serialize(aArchive);
	aArchive << m_Object;
	m_Width.Serialize(aArchive);
	m_Height.Serialize(aArchive);
	m_Depth.Serialize(aArchive);
}
