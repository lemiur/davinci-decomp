#ifndef TPARTICLETRIVIALMESHEMITTER_H
#define TPARTICLETRIVIALMESHEMITTER_H

#include "TParticleSynthEmitter.h"
#include "StdString.h"

class TFXMeshInstance;

// TParticleTrivialMeshEmitter -- Emits from points on an effect's trivial mesh.
class TParticleTrivialMeshEmitter : public TParticleSynthEmitter
{
public:
	TString m_strMeshFilename;
	TFXMeshInstance* m_pFXMesh;

	TParticleTrivialMeshEmitter(TFXMeshInstance* pFXMeshInst);
	virtual ~TParticleTrivialMeshEmitter();
	virtual bool GetVector(TVector& aPosition, TVector& aDirection);
	virtual void UpdateEmitter();













	virtual TVector* GetDims() { return 0; }
	virtual void SetMesh(TFXMeshInstance* pFXMeshInst);
};

#endif
