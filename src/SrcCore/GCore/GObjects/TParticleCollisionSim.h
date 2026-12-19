#ifndef TPARTICLECOLLISIONSIM_H
#define TPARTICLECOLLISIONSIM_H

#include "TParticleSynthSim.h"

// How a particle leaves a surface it hits.
enum EPCollisionAngle
{
	EPCA_NONE,
	EPCA_RETURN,
	EPCA_MIRROR,
	EPCA_SLIDE,
	EPCA_NORMAL,
	EPCA_ANORMAL
};

// TParticleCollisionSim -- A simulator that bounces particles off the world.
class TParticleCollisionSim : public TParticleSynthSim
{
public:


	PROPERTY_RTTI(TParticleCollisionSim, TParticleSynthSim)
	TParticleCollisionSim();
	virtual ~TParticleCollisionSim();
	virtual bool Simulate(TParticleSynthBasic* pParticle);
	virtual void Serialize(TArchive& aArchive);

	virtual void SetCollisionProps(EPCollisionAngle aCollisionAngle, int, float fRebound, unsigned int aPhysObj);
	virtual void BindCollisionProps(int& nCollisionAngle, float& fRebound, int& nSampleRate, unsigned int&);
	virtual EPCollisionAngle GetCollisionAngle();















	virtual int GetClassID() { return 0; }




	virtual void UpdateIDLinks(TIDLinkHash&) {}
	virtual bool IsInstanceRef(IInstance*) { return false; }
	virtual void UpdateInstanceRef(IInstance*, IInstance*) {}
	virtual void AccumulateInstanceRef(TArray<IInstance*>&) {}

	int m_nVersion;
	int m_nAngle;
	int m_nSampleRate;
	float m_fReboundEnergy;
	float m_fAdditionalLife;
	float m_fFriction;
	unsigned int m_aPhysicsObject;
};

#endif
