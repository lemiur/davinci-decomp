#include "GMMesh.h"
#include "GAAnimState.h"
#include "EGInterface.h"
#include "SceneMeshModelInstance.h"
#include "GameAPIScene.h"
#include "Standard.h"
#include "StdHash.h"

THash<TGMAnimMesh::TAnimMeshList*>* TGMAnimMesh::g_hAssocAnim;













































void TGMAnimMesh::BoneAnim_Set(const char* animName, bool loop, float speed, short skipTicks, float fTweenTime)
{
	if (m_hAnim)
	{
		short anim;
		if (IStandard->base.pIF->pBoneAnim->System_GetAnim(m_dAnim_Action.Length(), m_dAnim_Action.Data(), animName, anim))
			BoneAnim_Set(anim, loop, speed, skipTicks, fTweenTime);
	}
}


void TGMAnimMesh::BoneAnim_Set(short anim, bool loop, float speed, short skipTicks, float fTweenTime)
{
	IStandard->base.pIF->pBoneAnim->Model_GetAnimStats(m_hAnim, anim, TTickTime::m_tps, m_iAnimLen);

	m_fAnimTime = skipTicks < 0 ? (float)(m_iAnimLen + skipTicks) : (float)skipTicks;
	if (speed < 0.0f)
	{
		m_fAnimTime = m_iAnimLen - 1.0f;
		skipTicks = m_iAnimLen - 1 - skipTicks;
	}

	m_bAnimLoop = loop;
	m_fAnimSpeed = speed;
	m_bSetTweenDestinations = false;

	if (m_pAnimState)
	{
		m_stdTween = m_fullTween = fTweenTime;
		m_pAnimState->PriTransition(anim, skipTicks, m_stdTween * TTickTime::m_tps, 0.5f);

	}
	else
	{
		m_pAnimState = new TGAAnimState;
		m_pAnimState->SetTickRate(TTickTime::m_tps, TTickTime::m_tickTime);
		m_pAnimState->SetModel(m_hAnim);
		m_pAnimState->Init(anim, skipTicks);
	}

	m_playingAnim = anim;
}














TGMAnimMesh::TGMAnimMesh()
	: m_fAutoBindAnims(true)
{
	m_inCinematicSuspendAnim = false;
	m_abortOnMissingAnims = false;
	m_bonesLocked = false;
	m_pAnimState = 0;
	m_baseAnimNameLength = 0;
	m_playedAnim = 0;
	m_playedLooping = false;

	m_lastScale = 1.0f;

	m_stdTween = 0.0f;
	m_fullTween = 0.1f;
	m_bSetTweenDestinations = false;

	m_playingAnim = -1;

	m_animBound = false;

	m_fAnimSpeed = 0.0f;
}

TGMAnimMesh::~TGMAnimMesh()
{
	RemoveHash();

	delete m_pAnimState;
}

bool TGMAnimMesh::Unload()
{
	RemoveHash();

	return TGMMesh::Unload();
}
void TGMAnimMesh::RemoveHash()
{
	if (m_hAnim)
	{
		unsigned int hashKey = (unsigned int)IStandard->base.pIF->pBoneAnim->Model_GetUniqueModelHandle(m_hAnim);
		TAnimMeshList* pList = g_hAssocAnim->Find(hashKey);
		if (pList)
		{

			for (int i = 0; i < pList->dMesh.Length(); ++i)
				if (pList->dMesh[i] == this)
				{
					pList->dMesh.Remove(i);
					if (!pList->dMesh.Length())
					{





						g_hAssocAnim->Remove(hashKey);
						delete pList;
					}

					break;
				}
			}


		m_hAnim = 0;
	}
}











































































































void TGMAnimMesh::Rebind(const TArray<const char*>& dPackages, const TArray<const char*>& dAnimNamesIn)
{
	if (!m_hAnim || !IStandard->base.pIF->pRes->SecondaryPack_Active())
		return;

	TArray<const char*> dNoMatch;


	IStandard->base.pIF->pBoneAnim->System_GetAnims(dPackages, dAnimNamesIn, 0, m_dAnim_Action, dNoMatch, true);
	IStandard->base.pIF->pBoneAnim->Model_Rebind(m_hAnim, false);
}






















































TVector TGMAnimMesh::GetMeshOrigin()
{
	if (m_hAnim)
		return IStandard->base.pIF->pBoneAnim->Model_GetBoneMatrix(m_hAnim, 0).rl;

	return TGMMesh::GetMeshOrigin();
}






void TGMAnimMesh::Update_Base(const TMatrix4& modelToWorld, float _elapsed, float scale)
{
	m_lastScale = scale;

	if (m_pAnimState && !m_inCinematicSuspendAnim)
	{
		float elapsed = _elapsed;
		if (m_stdTween > 0.0f)
		{















			if (m_stdTween < elapsed)
			{
				elapsed -= m_stdTween;
				m_stdTween = 0.0f;
				m_pAnimState->Interp(1.0f);
			}
			else
			{
				m_stdTween -= elapsed;
				elapsed = 0.0f;


				m_pAnimState->Interp(1.0f - m_stdTween / m_fullTween);
			}
		}

		if (elapsed > 0.0f || m_bonesLocked)
		{


			m_fAnimTime += m_fAnimSpeed * (elapsed * TTickTime::m_tps);

			unsigned int loop = 0;
			if (m_fAnimTime < 0.0f)
			{
				if (m_bAnimLoop)
				{
					m_fAnimTime = 0.0f;
					loop = 2;
				}
				else
				{
					m_fAnimSpeed = 0.0f;
					m_fAnimTime = 0.0f;
				}
			}
			else
			{
				float pastEnd = m_fAnimTime - (m_iAnimLen - 1);
				if (pastEnd >= 0.0f)
				{
					if (m_bAnimLoop)
					{
						m_fAnimTime = pastEnd;
						loop = 1;
					}
					else
					{
						m_fAnimSpeed = 0.0f;
						m_fAnimTime = m_iAnimLen - 1.0f;
					}
				}
			}

			TCAnimTime aTime;
			aTime.tickTime0 = (short)m_fAnimTime;
			aTime.tickTime1 = aTime.tickTime0 + 1;
			aTime.t = m_fAnimTime - aTime.tickTime0;

			m_pAnimState->PriTweenTo(aTime, 0.0f, loop);
			m_pAnimState->Interp(1.0f);
		}
	}

	TGMMesh::Update_Base(modelToWorld, _elapsed, scale);
}




















































































void TGMAnimMesh::BoneAnim_Stop()
{ m_fAnimSpeed = 0.0f; }










bool TGMAnimMesh::GetAnimationName(TString& name, bool& isLooping) const
{
	if (!m_playedAnim)
		return false;

	name = m_playedName;
	isLooping = m_playedLooping;

	return true;
}

void TGMAnimMesh::Term()
{
	delete g_hAssocAnim;
	g_hAssocAnim = 0;
}
