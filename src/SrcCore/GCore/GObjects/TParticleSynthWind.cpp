#include "TParticleSynthWind.h"
#include "TFXParticleTemplate.h"

TParticleSynthWind* TParticleSynthWind::sm_pParticleSynthWind;















TParticleSynthWind* TParticleSynthWind::GetSingleton() { return sm_pParticleSynthWind; }











void TParticleSynthWind::ApplyWind(TParticleSynthBasic* pParticle, float fTimeElapsed)
{
	TVector vMovement = m_aWindDirection;
	vMovement *= fTimeElapsed;

	pParticle->wsVel += vMovement;

	if (pParticle->wsVel.LengthSquared() > m_fTerminalVelocitySq)
	{
		pParticle->wsVel.Normalize();
		pParticle->wsVel *= m_fTerminalVelocity;
	}
}
