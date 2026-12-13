#include "IProjectileManager.h"


#include "IObject.h"
#include "StdDynArray.h"

TProjectileManager* TProjectileManager::s_pInstance;
#include "StdGlobalParams.h"
#include "EGInterface.h"























































TProjectileManager::TProjectileManager()
	: m_pReactionTable(0)
{
	m_CollidingProjectileTemplate = 0;
	m_CollidingObject = 0;
	m_precache = true;
}


// UNWRITTEN: TProjectileManager::~TProjectileManager -- needs TGMMesh::Uncache in GMMesh.h
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//



// UNWRITTEN: TProjectileManager::GetPosFromBone -- needs ICharacter capsule accessors
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//




// UNWRITTEN: TProjectileManager::GetOrigin -- needs ICharacter bound accessors
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//



// UNWRITTEN: TProjectileManager::GetAxis
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
/* static */ void TProjectileManager::Set(TProjectileManager* pInstance)
{
	s_pInstance = pInstance;

	pInstance->Init();
}



/* static */ void TProjectileManager::AddPrecachedMesh(TMeshPrecache& aMeshPrecache) { m_daMeshPrecache.Add(aMeshPrecache); }


unsigned char TProjectileManager::Init()
{
	LoadTemplates();

	if (m_precache)
	{
		PreCacheAll();
	}

	return 1;
}

void TProjectileManager::PreCacheAll()
{
	for (int i = 0; i < m_dpTemplates.Length(); ++i)
		PreCache(i);
}

/* static */ void TProjectileManager::Term()
{
	if (s_pInstance)
		delete s_pInstance;
	s_pInstance = 0;
}

void TProjectileManager::Tick(float rElapsed)
{
	int lLength;



	lLength = m_dpProjectiles.Length();

	for (int i = 0; i < lLength; ++i)
	{
		if (m_dpProjectiles[i]->m_fDeleteMe)
		{
			delete m_dpProjectiles[i];


			--lLength;
			m_dpProjectiles[i] = m_dpProjectiles[lLength];
			--i;
		}
	}

	m_dpProjectiles.SetLength(lLength);

	for (int i = 0; i < m_dpProjectiles.Length(); ++i)
	{
		if (!m_dpProjectiles[i]->Tick(rElapsed))
			m_dpProjectiles[i]->m_fDeleteMe = true;
	}


}


void TProjectileManager::Render()
{
	int i, Count = m_dpProjectiles.Length();
	for (i = 0; i < Count; ++i) m_dpProjectiles[i]->Render();
}


void TProjectileManager::Render_Debug()
{

	if (IStandard->base.pIF->pDynamicParams->drawProjectiles)
	{
		for (int i = 0; i < m_dpProjectiles.Length(); ++i)
			m_dpProjectiles[i]->Render_Debug();
	}
}



void TProjectileManager::LoadTemplates() { LoadProjectileXML(); }


void TProjectileManager::AddProjectile(TProjectile* pProjectile)
{

	m_dpProjectiles.Add(pProjectile);
}






















void TProjectileManager::LoadProjectileXML() { }


// UNWRITTEN: TProjectileManager::AddTemplate -- needs TGMMesh precache and IFXHandleManager
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//







// UNWRITTEN: TProjectileManager::Event_Impact
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//










// UNWRITTEN: TProjectileManager::PreCache -- needs the resource-interface precache methods
//
//
//
//
//
//
//
//
//
//
//
//
//
//


// UNWRITTEN: TProjectileManager::Spawn -- needs TReactionTable::Cache in the reaction header
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//



// UNWRITTEN: TProjectileManager::Spawn -- needs TReactionTable::Cache in the reaction header
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
