#include "TMeshParticleTypes.h"

TParticlePool<TScreenMeshParticle>* TScreenMeshParticle::sm_pFixedScreenMeshPool;




void TScreenMeshParticle::SetActiveParticlePool(TParticlePool<TScreenMeshParticle>* pMeshPool)
{ sm_pFixedScreenMeshPool = pMeshPool; }

TScreenMeshParticle* TScreenMeshParticle::Next()
{


	return m_uNextIndex >= sm_pFixedScreenMeshPool->m_nCount ? 0 : &sm_pFixedScreenMeshPool->m_pMasterList[m_uNextIndex];

}
