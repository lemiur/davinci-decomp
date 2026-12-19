#ifndef TPARTICLESYNTHEMITTEROBJECT_H
#define TPARTICLESYNTHEMITTEROBJECT_H

#include "TParticleSynthEmitter.h"











































// TParticleSynthEmitterObject -- An emitter shaped as a sphere, plane, box, cylinder or cone; m_Object picks the
// shape (pGeometryTypes names them) and m_Width, m_Height and m_Depth size it.
class TParticleSynthEmitterObject : public TParticleSynthEmitter
{
public:
	unsigned int m_Object;
	TModAttribute m_Width;
	TModAttribute m_Height;
	TModAttribute m_Depth;
	TVector m_Dims;
	float m_fTempVelocity;

	TParticleSynthEmitterObject();
	virtual ~TParticleSynthEmitterObject();
	virtual void Copy(TParticleSynthEmitter* pSrcEmitter);
	void GenerateBox();
	void GenerateSphere();
	void GenerateCylinder();
	void GeneratePlane();
	void CylinderShellEmission(TVector& vPoint, TVector& vDirection, float fRandom);
	void DiskEmission(TVector& vPoint, TVector& vDirection);
	virtual bool GetVector(TVector& aPosition, TVector& aDirection);
	virtual void UpdateEmitter();
	virtual void Prop_Serialize(TScriptDef* pDef);
	virtual void Serialize(TArchive& aArchive);
	virtual TVector* GetDims() { return &m_Dims; }
};

#endif
