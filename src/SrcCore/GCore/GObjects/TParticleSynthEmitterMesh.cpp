#include "TParticleSynthEmitterMesh.h"




TParticleSynthEmitterMesh::TParticleSynthEmitterMesh()
{

	m_pMesh = 0;

	m_bWarned = false;


	m_Types = tecMesh;
}








// UNWRITTEN: bool TParticleSynthEmitterMesh::GetVector(TVector& aPosition, TVector& aDirection)
















































TVector* TParticleSynthEmitterMesh::GetDims() { return 0; }

// UNWRITTEN: void TParticleSynthEmitterMesh::SetMesh(TGMMesh* pMesh)
// Needs TGMMesh's m_IF (TMeshModelInterface, +0x20): it picks the mesh index to emit from.



































TGMMesh* TParticleSynthEmitterMesh::GetMesh() { return m_pMesh; }
