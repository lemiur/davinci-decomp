#include "CharAnimStateTree.h"
#include "Standard.h" // TTickTime



void TCharAnimStateTree::SetDst(const TCAnimTime& dst, float tweenTicks, float tweenWeight, unsigned int mode)
{

	m_timeState.A_SetDst(dst);




	m_tweenWeight = tweenWeight;
	if (tweenTicks)
	{
		m_tweenLen = tweenTicks;
		m_tweenInvLen = 1.0f / tweenTicks;
	}
	else
	{
		m_tweenLen = 1.0f;
		m_tweenInvLen = 1.0f;
	}
	m_tweenElapsed = 0.0f;

	if (m_updateMovement)
	{
		TCharTMUpdate update;
		update.translation.Set(0.0f, 0.0f, 0.0f);
		update.rotation.Set(0.0f, 0.0f, 0.0f, 0.0f);
		IStandard->base.pIF->pBoneAnim->Root_SetDst(m_model, dst, mode, update, 0);

		m_translationTotal = update.translation;


		m_translationCur.Zero();
		m_rotationTotal = update.rotation;
		m_rotationCur.Identity();
	}
}

void TCharAnimStateTree::Init(void* model, short anim, int dstTick)
{
	m_model = model;


	m_timeState.A_SetAnim(anim);



	m_pAnimName = IStandard->base.pIF->pBoneAnim->System_GetAnimName(m_model, anim);

	int nTicks;
	IStandard->base.pIF->pBoneAnim->Model_GetAnimStats(m_model, anim, TTickTime::m_tps, nTicks);
	m_nTicks = nTicks;


	TCAnimTime tweenTo;
	tweenTo.tickTime0 = dstTick;
	tweenTo.tickTime1 = dstTick;
	tweenTo.t = 0.0f;
	if (m_updateMovement)
	{
		IStandard->base.pIF->pBoneAnim->Root_Init(m_model, anim, tweenTo);

		m_translationTotal.Zero();
		m_translationCur.Zero();
		m_rotationTotal.Identity();
		m_rotationCur.Identity();

		m_oldAveTranslation.Zero();
		m_aveTranslation.Zero();
		m_numTicksPlayed = 0;
	}

	SetDst(tweenTo, 0.0f, 0.5f, 0);
}



void TCharAnimStateTree::SetAnim(short anim, int dstTick, float tweenTicks, float tweenWeight)
{

	m_timeState.A_SetAnim(anim);




	m_pAnimName = IStandard->base.pIF->pBoneAnim->System_GetAnimName(m_model, anim);

	int nTicks;
	IStandard->base.pIF->pBoneAnim->Model_GetAnimStats(m_model, anim, TTickTime::m_tps, nTicks);
	m_nTicks = nTicks;


	m_oldAveTranslation = m_aveTranslation;

	if (m_numTicksPlayed < 20)
		m_oldAveTranslation *= m_numTicksPlayed / 20.0f;
	IStandard->base.pIF->pBoneAnim->Root_GetTotalTranslation(m_model, anim, m_aveTranslation, TCAnimTime());
	m_numTicksPlayed = 0;
	m_aveTranslation /= m_nTicks;

	TCAnimTime tweenTo;
	tweenTo.tickTime0 = dstTick;
	tweenTo.tickTime1 = dstTick;
	tweenTo.t = 0.0f;
	SetDst(tweenTo, tweenTicks, tweenWeight, 0);

	if (m_updateMovement)
	{
		TCharTMUpdate update;

		IStandard->base.pIF->pBoneAnim->Root_SetAnim(m_model, anim, TCAnimTime(m_timeState.m_time), update);




		m_bRootContinuityTransition = update.bRootContinuityTransition;

		if (tweenTicks != 0.0f)
			update.translation /= tweenTicks;

		m_translationTotal = update.translation;








		m_translationCur.Zero();
		m_rotationTotal = update.rotation;
		m_rotationCur.Identity();
	}
}
