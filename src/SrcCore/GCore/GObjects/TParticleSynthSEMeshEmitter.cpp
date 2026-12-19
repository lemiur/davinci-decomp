#include "TParticleSynthSEMeshEmitter.h"





TParticleSynthSEMeshEmitter::TParticleSynthSEMeshEmitter(TFXMeshInstance* pFXMeshInst) : m_pMeshModel(0), m_pFXMesh(0)
{
	SetMesh(pFXMeshInst);

	m_Types = tecMesh;
}

// UNWRITTEN: TParticleSynthSEMeshEmitter::~TParticleSynthSEMeshEmitter()
// It and SetMesh free and allocate the mesh model through TParticleSynthInterface's FreeMeshModelInst and
// AllocMeshModelInst (slots 18 and 17), which eparticlesynthImplement.h doesn't declare yet.






// UNWRITTEN: bool TParticleSynthSEMeshEmitter::GetVector(TVector& aPosition, TVector& aDirection)
























void TParticleSynthSEMeshEmitter::UpdateEmitter() {}

// UNWRITTEN: void TParticleSynthSEMeshEmitter::SetMesh(TFXMeshInstance* pFXMeshInst)
