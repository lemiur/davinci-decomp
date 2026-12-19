// Line table: TParticleSynthEmitterObject.h, ps2_vu0.h
#include "TParticleSynthEmitterObject.h"
#include "GO.h"






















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

// UNWRITTEN: void TParticleSynthEmitterObject::GenerateBox()
// {
//   int nWalls;
//   int nWallSelected;








































































// }

// UNWRITTEN: void TParticleSynthEmitterObject::GenerateSphere()
// {
//   TVector aPoint;















































// }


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
















































// UNWRITTEN: void TParticleSynthEmitterObject::GenerateCylinder()
// {
//   float fTotal;
//   float fTopCap;
//   float fBottomCap;
//   float fSurface;
//   float fRandom;














































// }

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

// UNWRITTEN: void TParticleSynthEmitterObject::Prop_Serialize(TScriptDef* pDef)
// {














// }

void TParticleSynthEmitterObject::Serialize(TArchive& aArchive)
{
	TParticleSynthEmitter::Serialize(aArchive);
	aArchive << m_Object;
	m_Width.Serialize(aArchive);
	m_Height.Serialize(aArchive);
	m_Depth.Serialize(aArchive);
}
