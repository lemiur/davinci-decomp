#include "TParticleJitterSim.h"
#include "StdArchive.h"
TParticleJitterSim::TParticleJitterSim()
{
}

TParticleJitterSim::~TParticleJitterSim()
{
}








bool TParticleJitterSim::Simulate(TParticleSynthBasic*) { return true; }



void TParticleJitterSim::Serialize(TArchive& aArchive) { aArchive << m_nVersion; }
