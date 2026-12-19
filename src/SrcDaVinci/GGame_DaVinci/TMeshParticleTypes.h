#ifndef TMESHPARTICLETYPES_H
#define TMESHPARTICLETYPES_H
#include "StdMathVector.h"
#include "StdList.h"

class TTrivialMesh;

// TMeshParticle -- A particle drawn as a scrolling trivial mesh.
class TMeshParticle
{
public:
	TVector2 m_vUVOffset;
	TVector2 m_vUVVel;
	TTrivialMesh* m_pTrivialMesh;
	float m_fAge;
	float m_fLifetime;
	unsigned short m_uNextIndex;
};

// TScreenMeshParticle -- A mesh particle placed in screen space; the live ones are chained through a fixed pool.
class TScreenMeshParticle : public TMeshParticle
{
public:
	static void SetActiveParticlePool(TParticlePool<TScreenMeshParticle>* pMeshPool);
	TScreenMeshParticle* Next();

	int m_nX;
	int m_nY;

	static TParticlePool<TScreenMeshParticle>* sm_pFixedScreenMeshPool;
};

#endif
