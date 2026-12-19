#ifndef TPARTICLESYNTHEMITTERMESH_H
#define TPARTICLESYNTHEMITTERMESH_H

#include "TParticleSynthEmitter.h"

class TGMMesh;

// TParticleSynthEmitterMesh -- Emits from points on a game mesh.
class TParticleSynthEmitterMesh : public TParticleSynthEmitter
{
public:
	bool m_bWarned;
	TGMMesh* m_pMesh;
	signed char m_nMeshIndex;

	TParticleSynthEmitterMesh();
	virtual bool GetVector(TVector& aPosition, TVector& aDirection);










	virtual void UpdateEmitter() {}
	virtual TVector* GetDims();
	virtual void SetMesh(TGMMesh* pMesh);
	virtual TGMMesh* GetMesh();
};

#endif
