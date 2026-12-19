#ifndef TPARTICLESIMTWISTER_H
#define TPARTICLESIMTWISTER_H

#include "TParticleSynthSim.h"

// The axis the particles twist around.
enum ETwistAxis
{
	TWISTAXIS_X,
	TWISTAXIS_Y,
	TWISTAXIS_Z
};

enum ETwistMethod { TWISTMETH_SIMPLE };

// TParticleSimTwister -- A simulator that spins the particles around an axis through the system.
class TParticleSimTwister : public TParticleSynthSim
{
public:
	PROPERTY_RTTI(TParticleSimTwister, TParticleSynthSim)
	TParticleSimTwister();
	virtual ~TParticleSimTwister();
	virtual void SetPosition(const TVector& vPos);
	virtual void Tick(float fElapsed);
	virtual bool Simulate(TParticleSynthBasic* pParticle);
	virtual void Serialize(TArchive& aArchive);




























	virtual int GetClassID() { return 2; }

	TVector m_vDelta;
	bool m_bHasDelta;
	int m_nVersion;
	ETwistAxis m_eAxis;
	ETwistMethod m_eMethod;
	float m_fRotationStart;
	float m_fRotationStop;
	float m_fGravityStart;
	float m_fGravityStop;
};

#endif
