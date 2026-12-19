#ifndef TPARTICLESYNTHSEMESHEMITTER_H
#define TPARTICLESYNTHSEMESHEMITTER_H

#include "TParticleSynthEmitter.h"
#include "StdString.h"

class TFXMeshInstance;

// TParticleSynthSEMeshEmitter -- Emits from points on an effect mesh's model, loaded through the particle synth.
class TParticleSynthSEMeshEmitter : public TParticleSynthEmitter
{
public:
	TString m_strMeshFilename;
	void* m_pMeshModel;
	TFXMeshInstance* m_pFXMesh;

	TParticleSynthSEMeshEmitter(TFXMeshInstance* pFXMeshInst);
	virtual ~TParticleSynthSEMeshEmitter();
	virtual bool GetVector(TVector& aPosition, TVector& aDirection);
	virtual void UpdateEmitter();












	virtual TVector* GetDims() { return 0; }
	virtual void SetMesh(TFXMeshInstance* pFXMeshInst);
};

#endif
