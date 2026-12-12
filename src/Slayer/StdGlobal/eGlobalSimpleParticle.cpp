#include "eGlobalSimpleParticle.h"
#include "ps2_immediaterender.h"
TSimpleParticleSystem* TSimpleParticleSystem::s_pSystems;
TSimpleParticleMaterial* TSimpleParticleSystem::s_pMaterialList[NUM_BLEND_HINTS];





















TSimpleParticleSystem::~TSimpleParticleSystem()
{
	delete[] m_pParticleBase;

	m_pParticleBase = 0;
	m_pParticles = 0;

	m_vFreeHead = 0;
}


TSimpleParticleMaterial* TSimpleParticleSystem::RegisterMaterial(const TMaterial* pMaterial, TSimpleParticleSystem::eSimpleParticleBlendHint hint)
{
	TSimpleParticleMaterial* pMatList = s_pMaterialList[hint];
	TSimpleParticleMaterial** ppMatList = &s_pMaterialList[hint];
	TSimpleParticleMaterial* pMatNext = 0;


	while (pMatList)
	{
		pMatNext = pMatList->m_pNext;

		if (pMatList->m_pMaterial == pMaterial)
			break;



		ppMatList = &pMatList->m_pNext;
		pMatList = pMatNext;
	}


	pMatList = new TSimpleParticleMaterial(pMaterial, this);

	pMatList->m_pNext = pMatNext;

	*ppMatList = pMatList;

	return pMatList;
}


void TSimpleParticleSystem::ShutDown()
{

	TSimpleParticleSystem* pSystem = s_pSystems;

	while (pSystem)
	{

		TSimpleParticleSystem* pNextSystem = pSystem->m_pNext;
		delete pSystem;

		pSystem = pNextSystem;
	}
	s_pSystems = 0;



	for (int i = 0; i < NUM_BLEND_HINTS; i++)
	{
		TSimpleParticleMaterial* pMatList = s_pMaterialList[i];

		while (pMatList)
		{
			TSimpleParticleMaterial* pMatNext = pMatList->m_pNext;

			delete pMatList;

			pMatList = pMatNext;
		}
		s_pMaterialList[i] = 0;

	}
}

TSimpleParticle* TSimpleParticleMaterial::SpawnNewParticle()

{
	TSimpleParticle* particle = m_pSystem->m_vFreeHead;

	if (!particle)
		return 0;


	m_pSystem->m_vFreeHead = particle->m_vNext;


	particle->m_vNext = 0;

	*m_ppUsedHead = particle;
	m_ppUsedHead = &particle->m_vNext;
	m_vParticlesUsed++;

	return particle;
}

void TSimpleParticleSystem::Reset()

{
	if (m_pMaterials)
	{
		m_pMaterials->Reset();
	}
}










void TSimpleParticleSystem::UpdateParticles(float elapsedTime)
{

	if (elapsedTime < 0.00001f)
		return;




	TSimpleParticleSystem* pSystem = s_pSystems;

	while (pSystem)
	{
		pSystem->Update(elapsedTime);

		pSystem = pSystem->m_pNext;
	}




}


void TSimpleParticleSystem::RenderParticles(const TMatrix4& cameraMatrix)
{



	TSimpleParticleMaterial** ppMaterialGrp = s_pMaterialList;
	int numMatTypes = NUM_BLEND_HINTS;


	while (numMatTypes--)
	{
		TSimpleParticleMaterial* pMaterialGrp = *ppMaterialGrp;

		while (pMaterialGrp)
		{
			if (pMaterialGrp->m_bEnabled && pMaterialGrp->m_vParticlesUsed)
			{
				pMaterialGrp->RenderFunc(pMaterialGrp, cameraMatrix);
			}

			pMaterialGrp = pMaterialGrp->m_pNext;
		}

		ppMaterialGrp++;
	}




}




























void TPointSpriteParticle::RenderParticles(const TSimpleParticleMaterial* pMaterial, const TMatrix4&) // NONMATCHING: needs EE particle prefetch and VU0 color packing in ps2_immediaterender.h
{
	TImmediate3DRenderer::AssignMaterial(pMaterial->m_pMaterial, 8);

	if (TImmediate3DRenderer::BeginRender(0, pMaterial->m_vParticlesUsed, 4, false, 1.0f, 0))
	{
		TPointSpriteParticle* pParticle = static_cast<TPointSpriteParticle*>(pMaterial->m_pUsedHead);
		while (pParticle)
		{
			TPointSpriteParticle* pNext = static_cast<TPointSpriteParticle*>(pParticle->m_vNext);
			PS2RAWVertex& vertex = TPS2IMMRenderManager::m_rawVertex;
			TPointSprite* pSprite = reinterpret_cast<TPointSprite*>(vertex.m_pCurrentAddress);
			*pSprite = *pParticle;
			pSprite->m_vColor.data = (pParticle->m_vColor.data >> 1) & 0x7f7f7f7f;
			vertex.Advance();
			pParticle = pNext;
		}
		TImmediate3DRenderer::EndRender();
	}
}
