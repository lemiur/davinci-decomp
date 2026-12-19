#include "GMMesh.h"
#include "GAAnimState.h"
#include "EGInterface.h"
#include "SceneMeshModelInstance.h"
#include "GameAPIScene.h"
#include "Standard.h"
















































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
