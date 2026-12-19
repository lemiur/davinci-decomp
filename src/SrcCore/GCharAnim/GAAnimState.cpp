#include "GAAnimState.h"
#include "CharAnimStateTree.h"





TGAAnimState::TGAAnimState()
{
	m_model = 0;
	m_nBones = 0;

	m_anims = new TCharAnimStateTree;
}

TGAAnimState::~TGAAnimState()
{
	delete m_anims;
}

void TGAAnimState::SetTickRate(float tps, float tickTime)
{
	m_secondsPerTick = tickTime;
	m_ticksPerSecond = tps;
}

void TGAAnimState::SetModel(void* model)
{
	m_model = model;
	m_anims->m_model = model;
	IStandard->base.pIF->pBoneAnim->Model_GetNumBones(model, m_nBones);
}

void TGAAnimState::Init(short anim, int dstTick)
{



	m_anims->m_isRunning = true;
	m_anims->m_updateMovement = true;
	m_anims->m_speed = 1.0f;
	m_anims->m_loop = true;
	m_anims->Init(m_model, anim, dstTick);


	for (short b = 0; b < m_nBones; ++b)
		IStandard->base.pIF->pBoneAnim->Bone_SetAnim(m_model, b, &m_anims->m_timeState, true);








	Interp(0.0f);
}

void TGAAnimState::Interp(float tickFrac)
{

	if (m_anims->m_isRunning)
	{
		m_anims->Interp(tickFrac);






		m_anims->m_timeState.A_Interp(tickFrac);
	}












}


void TGAAnimState::PriTransition(short anim, int dstTick, float tweenTicks, float tweenWeight)
{
	m_anims->SetAnim(anim, dstTick, tweenTicks, tweenWeight);
	m_anims->m_speed = 1.0f;
	m_anims->m_loop = false;


	for (short b = 0; b < m_nBones; ++b)
		IStandard->base.pIF->pBoneAnim->Bone_SetAnim(m_model, b, &m_anims->m_timeState, true);








}

void TGAAnimState::PriTweenTo(const TCAnimTime& dstTime, float tweenTicks, unsigned int mode)
{
	m_anims->SetDst(dstTime, tweenTicks, 0.5f, mode);


	m_anims->m_timeState.A_SetDst(dstTime);







}









bool TGAAnimState::AttachedGet(int anim, TMatrix4& attachOut, bool bConsiderLayeredAnims)
{
	return IStandard->base.pIF->pBoneAnim->Root_GetAttached(m_model, anim, attachOut, bConsiderLayeredAnims, 0.0f);
}
