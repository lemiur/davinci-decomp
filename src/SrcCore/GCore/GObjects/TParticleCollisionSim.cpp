#include "TParticleCollisionSim.h"
#include "StdArchive.h"



TParticleCollisionSim::TParticleCollisionSim()
{

	m_nAngle = EPCA_MIRROR;
	m_fReboundEnergy = 0;
	m_nSampleRate = 1;
	m_fAdditionalLife = 0;
	m_nVersion = 1;
	m_aPhysicsObject = 0;
}

TParticleCollisionSim::~TParticleCollisionSim()
{
}




EPCollisionAngle TParticleCollisionSim::GetCollisionAngle() { return (EPCollisionAngle)m_nAngle; }

void TParticleCollisionSim::SetCollisionProps(EPCollisionAngle aCollisionAngle, int, float fRebound, unsigned int aPhysObj)
{
	m_nAngle = aCollisionAngle;
	m_fReboundEnergy = fRebound;
	m_aPhysicsObject = aPhysObj;
}

void TParticleCollisionSim::BindCollisionProps(int& nCollisionAngle, float& fRebound, int& nSampleRate, unsigned int&)
{
	nCollisionAngle = m_nAngle;
	fRebound = m_fReboundEnergy;
	nSampleRate = m_nSampleRate;

}

// UNWRITTEN: bool TParticleCollisionSim::Simulate(TParticleSynthBasic* pParticle)














































































void TParticleCollisionSim::Serialize(TArchive& aArchive)
{
	aArchive << m_nVersion;
	aArchive << m_nAngle;
	aArchive << m_nSampleRate;
	aArchive << m_fReboundEnergy;
	aArchive << m_fAdditionalLife;
	aArchive << m_fFriction;
	aArchive << m_aPhysicsObject;
}
