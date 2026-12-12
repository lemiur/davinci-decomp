#ifndef EGLOBALSIMPLEPARTICLE_H
#define EGLOBALSIMPLEPARTICLE_H

#include "StdMathVector.h"
#include "StdColor.h"

class TMaterial;
class TMatrix4;
class TSimpleParticleMaterial;

class TPointSprite
{
public:
	TVectorP m_vPosition;
	unsigned int unkC; // m_vFrame and m_vSize, bit widths not yet recovered
	TColor m_vColor;
	unsigned short m_vRotation;
	unsigned short m_vAspect;
};

class TSimpleParticle : public TPointSprite
{
public:
	float m_vLifeLeft;
	TSimpleParticle* m_vNext;
};

class TPointSpriteParticle : public TSimpleParticle
{
public:
	static void RenderParticles(const TSimpleParticleMaterial* pMaterial, const TMatrix4&);
};

class TSimpleParticleSystem
{
public:
	enum eSimpleParticleBlendHint { NUM_BLEND_HINTS = 3 };
	typedef void (*TRenderFunc)(const TSimpleParticleMaterial*, const TMatrix4&);

	virtual void Update(float elapsedTime) = 0;
	virtual ~TSimpleParticleSystem();

	TSimpleParticleMaterial* RegisterMaterial(const TMaterial* pMaterial, eSimpleParticleBlendHint hint);
	void Reset();
	static void ShutDown();
	static void UpdateParticles(float elapsedTime);
	static void RenderParticles(const TMatrix4& cameraMatrix);

	TSimpleParticleMaterial* m_pMaterials;
	TSimpleParticle* m_vFreeHead;
	TSimpleParticle* m_pParticles;
	char* m_pParticleBase;
	TSimpleParticleSystem* m_pNext;
	TRenderFunc SystemRenderFunc;

	static TSimpleParticleSystem* s_pSystems;
	static TSimpleParticleMaterial* s_pMaterialList[NUM_BLEND_HINTS];
};

class TSimpleParticleMaterial
{
public:
	TSimpleParticleMaterial(const TMaterial* pMaterial, TSimpleParticleSystem* pSystem)
	{
		Init(pMaterial, pSystem);
		m_pNextInSystem = pSystem->m_pMaterials;
		pSystem->m_pMaterials = this;
		RenderFunc = pSystem->SystemRenderFunc;
	}

	~TSimpleParticleMaterial() { Init(0, 0); }

	void Reset()
	{
		m_pUsedHead = 0;
		m_ppUsedHead = &m_pUsedHead;
		m_vParticlesUsed = 0;
	}

	void Init(const TMaterial* pMaterial, TSimpleParticleSystem* pSystem)
	{
		m_pMaterial = const_cast<TMaterial*>(pMaterial);
		Reset();
		m_pNext = 0;
		m_pNextInSystem = 0;
		m_pSystem = pSystem;
		m_bEnabled = false;
		RenderFunc = 0;
	}

	TSimpleParticle* SpawnNewParticle();

	TMaterial* m_pMaterial;
	int m_vParticlesUsed;
	TSimpleParticle** m_ppUsedHead;
	TSimpleParticle* m_pUsedHead;
	TSimpleParticleSystem::TRenderFunc RenderFunc;
	TSimpleParticleSystem* m_pSystem;
	bool m_bEnabled;
	TSimpleParticleMaterial* m_pNext;
	TSimpleParticleMaterial* m_pNextInSystem;
};

#endif
