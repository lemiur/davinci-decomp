#ifndef TPARTICLESYNTHWIND_H
#define TPARTICLESYNTHWIND_H

#include "StdMathVector.h"

class TParticleSynthBasic;

// TParticleSynthWind -- The wind that blows on particles, up to a terminal velocity.
class TParticleSynthWind
{
public:
	static TParticleSynthWind* GetSingleton();
	void ApplyWind(TParticleSynthBasic* pParticle, float fTimeElapsed);

	TVector m_aWindDirection;
	float m_fAcceleration;
	float m_fTerminalVelocity;
	float m_fTerminalVelocitySq;

private:
	static TParticleSynthWind* sm_pParticleSynthWind;
};

#endif
