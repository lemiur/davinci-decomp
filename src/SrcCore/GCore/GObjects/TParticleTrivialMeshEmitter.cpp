#include "TParticleTrivialMeshEmitter.h"






TParticleTrivialMeshEmitter::TParticleTrivialMeshEmitter(TFXMeshInstance* pFXMeshInst) : m_pFXMesh(0)
{
	SetMesh(pFXMeshInst);

	m_Types = tecMesh;
}

TParticleTrivialMeshEmitter::~TParticleTrivialMeshEmitter()
{
}

// UNWRITTEN: bool TParticleTrivialMeshEmitter::GetVector(TVector& aPosition, TVector& aDirection)
// Needs TFXMeshInstance (its matrix at +0x30, template at +4) and the trivial mesh's TMeshModelInterface.









































void TParticleTrivialMeshEmitter::UpdateEmitter() {}
























void TParticleTrivialMeshEmitter::SetMesh(TFXMeshInstance* pFXMeshInst) { m_pFXMesh = pFXMeshInst; }
