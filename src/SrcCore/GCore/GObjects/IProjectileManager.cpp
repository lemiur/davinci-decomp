#include "IProjectileManager.h"
#include "IObject.h"
#include "StdDynArray.h"
#include "StdGlobalParams.h"
#include "EGInterface.h"

TProjectileManager* TProjectileManager::s_pInstance;

























































TProjectileManager::TProjectileManager()
	: m_pReactionTable(0)
{
	m_CollidingProjectileTemplate = 0;
	m_CollidingObject = 0;
	m_precache = true;
}


// TProjectileManager::~TProjectileManager() // NONMATCHING: needs TGMMesh::Uncache(TMeshPrecache&) in GMMesh.h
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//



// /* static */ void TProjectileManager::GetPosFromBone(TVector* pvPos, IObject* pObject, const TIDString& strBone) // NONMATCHING: needs the ICharacter capsule array and capsule-name accessors in ICharacter.h
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//




// /* static */ void TProjectileManager::GetOrigin(TMatrix4* pmOrigin, IObject* pobjOrigin, const TProjectileInfo& origin) // NONMATCHING: needs ICharacter::GetPrimaryBound/GetPrimaryBoundHeight in ICharacter.h
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//



// /* static */ void TProjectileManager::GetAxis(TVector* pvAxis, const TMatrix4& mOrigin, IObject* pobjTarget, const TProjectileInfo& target) // NONMATCHING: needs ICharacter::GetPrimaryBound/GetPrimaryBoundHeight in ICharacter.h
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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



void TProjectileManager::AddPrecachedMesh(TMeshPrecache& aMeshPrecache) { m_daMeshPrecache.Add(aMeshPrecache); }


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
	for (int i = 0, Count = m_dpProjectiles.Length(); i < Count; ++i)
		m_dpProjectiles[i]->Render();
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


// void TProjectileManager::AddTemplate(unsigned int ulTemplate, TProjectileTemplate* pData) // NONMATCHING: needs TGMMesh::Precache in GMMesh.h and IFXHandleManager::PreCacheEffect
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//







// void TProjectileManager::Event_Impact(const TEventParams_ProjImpact& params) // NONMATCHING: needs the TSound/TSoundItem and IFXHandleManager play/cache declarations
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//










// unsigned char TProjectileManager::PreCache(unsigned int ulTemplate) // NONMATCHING: needs the resource-interface stream-suspend and load-complete method names (TEResInterface)
//
//
//
//
//
//
//
//
//
//
//
//
//
//


// IObject* TProjectileManager::Spawn(unsigned int ulTemplate, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion) // NONMATCHING: needs TReactionTable::Cache/InitAfterLoad in the reaction-table header
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//



// IObject* TProjectileManager::Spawn(TProjectileTemplate* pTemplate, IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion) // NONMATCHING: needs TReactionTable::Cache/InitAfterLoad in the reaction-table header
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
