#include "CharAnimState.h"

// flags: -inline deferred
// (SecUpdateAll inlines SecStop, which is defined further down.)






TCharAnimState::TCharAnimState()
{
	m_isSaved = false;
	m_model = 0;
	m_nBones = 0;
	m_boneOwners = 0;
	m_saveBoneOwners = 0;

	for (int i = 0; i < 6; i++)
		m_slotTimeEmulatesBaseanimTime[i] = false;

	m_anims = new TCharAnimStateTree[6];
	m_saveAnims = 0;
}

TCharAnimState::~TCharAnimState()
{
	delete[] m_anims;
	if (m_saveAnims)
		delete[] m_saveAnims;
	delete[] m_boneOwners;
}

void TCharAnimState::SetModel(void* model)
{


	m_model = model;
	for (int a = 0; a < 6; a++)
		m_anims[a].m_model = model;
	IStandard->base.pIF->pBoneAnim->Model_GetNumBones(model, m_nBones);
	delete[] m_boneOwners;
	m_boneOwners = new unsigned char[m_nBones];
	delete[] m_saveBoneOwners;
	m_saveBoneOwners = 0;
}

void TCharAnimState::Init(short anim, int dstTick)
{


	for (int a = 1; a < 6; a++)
	{
		m_anims[a].m_isRunning = false;
		m_anims[a].m_updateMovement = false;
	}

	for (int b = 0; b < m_nBones; b++)
		m_boneOwners[b] = 0;


	m_anims->m_isRunning = true;
	m_anims->m_updateMovement = true;
	m_anims->m_speed = 1.0f;
	m_anims->m_loop = true;
	m_anims->m_priority = -1;
	m_anims->Init(m_model, anim, dstTick);


	m_anims->m_timeState.A_SetAnim(anim);

	for (short b = 0; b < m_nBones; ++b)
	{
		IStandard->base.pIF->pBoneAnim->Bone_SetAnim(m_model, b, &m_anims->m_timeState, true);
	}







	Interp(0.0f);
}

void TCharAnimState::Interp(float tickFrac)
{
	float t[6];






	for (int a = 0; a < 6; a++)
	{
		if (!m_anims[a].m_isRunning)
			continue;

		if (a > 0 && m_anims[a].m_isTweeningOut)
		{
			for (short b = 0; b < m_nBones; ++b)
			{
				if (m_boneOwners[b] == a)
				{
					unsigned char newSlot = 0;

					for (unsigned char i = 1; i < 6; i++)
					{

						if (i != a && m_anims[i].m_isRunning && m_anims[i].m_priority > m_anims[newSlot].m_priority)
						{



							for (int j = 0; j < m_anims[i].m_targetBones.m_nBones; j++)
							{
								if (m_anims[i].m_targetBones.m_bones[j] == b)

									newSlot = i;


							}
						}
					}


					IStandard->base.pIF->pBoneAnim->Bone_LockInterp(m_model, b, &m_anims[newSlot].m_timeState);
				}





			}

			m_anims[a].m_tweenLen -= m_anims[a].m_tweenElapsed;
			m_anims[a].m_tweenInvLen = m_anims[a].m_tweenLen ? 1.0f / m_anims[a].m_tweenLen : 0.0f;
			m_anims[a].m_tweenElapsed = 0.0f;
		}


		m_anims[a].Interp(tickFrac);



		if (a > 0 && m_anims[a].m_isTweeningOut && m_anims[a].m_tweenElapsed >= m_anims[a].m_tweenLen)
		{

			m_anims[a].m_isTweeningOut = false;

			for (short b = 0; b < m_nBones; ++b)
			{
				if (m_boneOwners[b] == a)
				{
					unsigned char newSlot = 0;

					for (unsigned char i = 1; i < 6; i++)
					{

						if (i != a && m_anims[i].m_isRunning && m_anims[i].m_priority > m_anims[newSlot].m_priority)
						{



							for (int j = 0; j < m_anims[i].m_targetBones.m_nBones; j++)
							{
								if (m_anims[i].m_targetBones.m_bones[j] == b)

									newSlot = i;


							}
						}
					}

					m_boneOwners[b] = newSlot;


					IStandard->base.pIF->pBoneAnim->Bone_SetAnim(m_model, b, &m_anims[newSlot].m_timeState, false);
				}




			}

			StopAnim(a);
		}


		t[a] = m_anims[a].m_tweenElapsed * m_anims[a].m_tweenInvLen;

		m_anims[a].m_timeState.A_Interp(t[a]);


	}











}


void TCharAnimState::PriTransition(short anim, int dstTick, float tweenTicks, float tweenWeight)
{



	m_anims->SetAnim(anim, dstTick, tweenTicks, tweenWeight);
	m_anims->m_speed = 1.0f;
	m_anims->m_loop = false;

	for (short b = 0; b < m_nBones; ++b)
	{
		if (!m_boneOwners[b])
		{

			IStandard->base.pIF->pBoneAnim->Bone_SetAnim(m_model, b, &m_anims->m_timeState, true);
		}




	}


	IStandard->base.pIF->pBoneAnim->FacialAnimation_InformAnimTrans(m_model);



}





void TCharAnimState::PriTweenTo(const TCAnimTime& dstTime, float tweenTicks, unsigned int mode)
{ m_anims->SetDst(dstTime, tweenTicks, 0.5f, mode); }














// NONMATCHING: retail calls TVector's operators (and MathSqr) out of line inside the inlined GetMovement; ours inlines them
void TCharAnimState::MovGetDelta(float tickFraction, TCharTMUpdate& charUpdate, bool& bUpdateRenderLag, bool bAddTweenVelocity)
{

	for (int a = 0; a < 6; a++)
	{
		if (m_anims[a].m_isRunning && m_anims[a].m_updateMovement)
		{
			m_anims[a].GetMovement(tickFraction, charUpdate, bUpdateRenderLag, bAddTweenVelocity);


			return;
		}
	}
	IStandard->base.pAbort(*TString("No running animation is has valid movement data."));
}








bool TCharAnimState::SaveState(short anim, int tickInit)
{
	if (m_isSaved)
		return false;


	m_isSaved = true;

	m_saveAnims = m_anims;
	m_anims = new TCharAnimStateTree[6];

	m_saveBoneOwners = m_boneOwners;
	m_boneOwners = new unsigned char[m_nBones];

	Init(anim, tickInit);

	return true;

}

void TCharAnimState::RestoreState()
{

	m_isSaved = false;

	delete[] m_boneOwners;
	m_boneOwners = m_saveBoneOwners;

	delete[] m_anims;
	m_anims = m_saveAnims;

	for (int a = 0; a < 6; a++)
	{
		if (m_anims[a].m_isRunning)
		{

			m_anims[a].Init(m_model, m_saveAnims[a].m_timeState.m_anim, m_saveAnims[a].m_timeState.m_time.tickTime0);
		}



	}

	m_saveAnims = 0;

	for (short b = 0; b < m_nBones; ++b)
	{

		IStandard->base.pIF->pBoneAnim->Bone_SetAnim(m_model, b, &m_anims[m_boneOwners[b]].m_timeState, true);




	}
}

void TCharAnimState::SecPlay(short anim, const char* pszName, const TCBoneAnimTarget& targetBones, bool bLoop, float speed, int tweenInTicks, int tweenOutTicks, int startTick, int priority, unsigned char slot)
{


	m_anims[slot].SetAnim(anim, startTick, tweenInTicks, 0.5f);

	m_anims[slot].m_isRunning = true;
	m_anims[slot].m_loop = bLoop;
	m_anims[slot].m_speed = speed;
	m_anims[slot].m_priority = priority;
	m_anims[slot].m_tweenOutTicks = tweenOutTicks;
	m_anims[slot].m_pAnimName = (char*)pszName;
	m_anims[slot].m_tweenWeight = 0.5f;
	m_anims[slot].m_isTweening = true;
	m_anims[slot].m_isTweeningOut = false;
	m_anims[slot].m_targetBones = targetBones;

	TCAnimTime a;
	a.tickTime0 = startTick;
	a.tickTime1 = (short)startTick + 1;
	a.t = 0.0f;







	IStandard->base.pIF->pBoneAnim->Model_ManipulateRootAnims(m_model, anim, a, slot, priority, targetBones.m_bUseRootRel);

	UpdateBones(slot, targetBones);
}

void TCharAnimState::UpdateBones(unsigned char slot, const TCBoneAnimTarget& target)
{
	unsigned int boneBits[8];
	MemSet(boneBits, 0, sizeof(boneBits));




	for (int t = 0; t < target.m_nBones; t++)
	{
		short b = target.m_bones[t];





		boneBits[b >> 5] |= 1 << (b & 31);

		if (m_anims[slot].m_priority >= m_anims[m_boneOwners[b]].m_priority)
		{
			m_boneOwners[b] = slot;
			IStandard->base.pIF->pBoneAnim->Bone_SetAnim(m_model, b, &m_anims[slot].m_timeState, true);
		}
	}

	for (int i = 0; i < m_nBones; i++)
	{
		if (m_boneOwners[i] == slot && !(boneBits[i >> 5] & (1 << (i & 31))))
		{

			m_boneOwners[i] = 0;
			IStandard->base.pIF->pBoneAnim->Bone_SetAnim(m_model, (unsigned short)i, &m_anims->m_timeState, true);
		}
	}
















}

void TCharAnimState::SecTweenTo(unsigned char slot, const TCAnimTime& dst, float tweenTicks)
{



	if (m_anims[slot].m_isRunning)
	{
		m_anims[slot].SetDst(dst, tweenTicks, 0.5f, 0);
		m_anims[slot].m_timeState.A_SetDst(dst);
	}













}


void TCharAnimState::SecUpdateAll()
{




	for (unsigned char slot = 1; slot < 6; slot++)
	{
		if (!m_anims[slot].m_isRunning)
			continue;
		if (m_anims[slot].m_isTweeningOut)
			continue;

		if (m_anims[slot].m_isTweening)
		{
			if (m_anims[slot].m_tweenElapsed == m_anims[slot].m_tweenLen)
				m_anims[slot].m_isTweening = false;
		}

		if (m_anims[slot].m_isTweening)
			continue;


		TCAnimTime curTime = m_anims[slot].m_timeState.m_time;




		TCAnimTime newTime;
		if (m_slotTimeEmulatesBaseanimTime[slot])
		{



			newTime = TCAnimTime(m_anims->m_timeState.m_time);
			if (m_slotTimeEmulatesBaseanimTime[slot] == 2)
			{

				newTime.tickTime0 = m_anims[slot].m_nTicks - 1 - newTime.tickTime0;
				newTime.tickTime1 = m_anims[slot].m_nTicks - 1 - newTime.tickTime1;
			}
		}
		else
		{
			float t = (curTime.tickTime0 + curTime.t) / 60.0f;


			t += m_anims[slot].m_speed / 60.0f;



			newTime.tickTime0 = 60.0f * t;
			newTime.tickTime1 = newTime.tickTime0 + 1;
			newTime.t = 60.0f * (t - newTime.tickTime0 / 60.0f);


			if (newTime.tickTime0 >= m_anims[slot].m_nTicks - 1)
			{
				if (!m_anims[slot].m_loop)
				{

					SecStop(slot, 10);
					continue;
				}



				float t = (newTime.tickTime0 + newTime.t) / 60.0f;
				t -= (m_anims[slot].m_nTicks - 1) / 60.0f;

				newTime.tickTime0 = 60.0f * t;
				newTime.tickTime1 = newTime.tickTime0 + 1;
				newTime.t = t - newTime.tickTime0 / 60.0f;
			}
		}



		SecTweenTo(slot, newTime, 1.0f);

		TCharTMUpdate tmpUpdate;

		IStandard->base.pIF->pBoneAnim->Root_SetDst(m_model, newTime, 0, tmpUpdate, slot);



	}



}

bool TCharAnimState::SecIsPlaying(unsigned char slot, bool bIgnoreTweeningOut, const char* pOptionalRequiredAnimMatch, int optionalFrameMatch, float optionalSpeedMatch)
{


	if (!m_anims[slot].m_isRunning)
		return false;

	if (bIgnoreTweeningOut && m_anims[slot].m_isTweeningOut)
		return false;

	if (pOptionalRequiredAnimMatch)
	{
		if (StrICmp(pOptionalRequiredAnimMatch, m_anims[slot].m_pAnimName))
			return false;
	}


	if (optionalFrameMatch >= 0 && optionalFrameMatch != m_anims[slot].GetTick())
		return false;





	if (optionalSpeedMatch >= 0.0f && optionalSpeedMatch != m_anims[slot].m_speed)
		return false;

	return m_anims[slot].m_isRunning;
}






int TCharAnimState::SecGetTick(unsigned char slot)
{
	return m_anims[slot].GetTick();



}











void TCharAnimState::SecStop(unsigned char slot, int tweenTicks)
{
	if (this && m_anims && m_anims[slot].m_isRunning && !m_anims[slot].m_isTweeningOut)
	{
		float ticks = tweenTicks > 0 ? (float)tweenTicks : m_anims[slot].m_tweenOutTicks;

		m_anims[slot].m_tweenLen = ticks;
		m_anims[slot].m_tweenInvLen = ticks ? 1.0f / ticks : 0.0f;
		m_anims[slot].m_tweenElapsed = 0.0f;

		m_anims[slot].m_isTweeningOut = true;
	}
}


void TCharAnimState::StopAnim(unsigned char slot)
{
	m_anims[slot].m_isRunning = false;
	IStandard->base.pIF->pBoneAnim->Model_StopRootAnim(m_model, slot);
}



int TCharAnimState::PriGetNumTicks()
{
	return m_anims->m_nTicks;
}
