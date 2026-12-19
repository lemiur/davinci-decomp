#ifndef TPARTICLESYNTHEMITTER_H
#define TPARTICLESYNTHEMITTER_H

#include "TModAttribute.h"
#include "StdMathVector.h"

class TMatrix4;

// The kinds of emitter.
enum TEmitterClass
{
	tecBase,
	tecGeometry,
	tecMesh,
	tecChunks
};

// Emitter flags. The debug info records no names; these are the Silent Hill sibling's.
enum
{
	EMIT_SHELL = 0x01,
	EMIT_TOP = 0x02,
	EMIT_BOTTOM = 0x04,
	EMIT_ALONG_NORMAL = 0x08,
	EMIT_NORMAL_INWARD = 0x10
};

// TParticleSynthEmitter -- Where, how often and how fast a particle system emits its particles.
class TParticleSynthEmitter
{
public:
	TEmitterClass m_Types;
	unsigned int m_EmissionMultipier;
	int m_nEmissionCap;
	TModAttribute m_fVelocity;
	TModAttribute m_fEmissionRate;
	unsigned int m_Flags;
	TMatrix4* m_ptmParentMatrix;

	TParticleSynthEmitter();
	virtual ~TParticleSynthEmitter();
	virtual void Copy(TParticleSynthEmitter* pSrcEmitter);
	virtual bool GetVector(TVector& aPosition, TVector& aDirection) = 0;
	virtual void UpdateEmitter() = 0;
	virtual TVector* GetDims() = 0;
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual void Serialize(TArchive& aArchive);

	static TVector s_Point;
	static TVector s_DirVector;

	static TVector& GetPoint() { return s_Point; }
	static TVector& GetVector() { return s_DirVector; }
	int GetEmitCap() { return m_nEmissionCap; }
	TModAttribute& GetVelocity() { return m_fVelocity; }
	TModAttribute& GetEmissionRate() { return m_fEmissionRate; }
};

#endif
