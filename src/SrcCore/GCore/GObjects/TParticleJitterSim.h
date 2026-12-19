#ifndef TPARTICLEJITTERSIM_H
#define TPARTICLEJITTERSIM_H

#include "TParticleSynthSim.h"




// TParticleJitterSim -- A simulator that leaves the particles where they are.
class TParticleJitterSim : public TParticleSynthSim
{
public:

	PROPERTY_RTTI(TParticleJitterSim, TParticleSynthSim)
	TParticleJitterSim();
	virtual ~TParticleJitterSim();
	virtual bool Simulate(TParticleSynthBasic* pSynth);
	virtual void Serialize(TArchive& aArchive);







	virtual int GetClassID() { return 1; }

	int m_nVersion;
};

#endif
