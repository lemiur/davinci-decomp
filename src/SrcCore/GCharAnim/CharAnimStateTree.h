#ifndef CHARANIMSTATETREE_H
#define CHARANIMSTATETREE_H
#include "SceneMeshModelInstance.h"
#include "EGInterface.h"
// TCharAnimStateTree -- One playing bone animation: its elapsed time, tween and accumulated root movement.
class TCharAnimStateTree
{
public:
	void* m_model; // +0x0
	TCAnimElapsedState m_timeState; // +0x4
	char* m_pAnimName; // +0x38
	short m_nTicks; // +0x3c
	float m_tweenLen; // +0x40
	float m_tweenInvLen; // +0x44
	float m_tweenElapsed; // +0x48
	float m_tweenWeight; // +0x4c
	float m_tweenOutTicks; // +0x50
	TCBoneAnimTarget m_targetBones; // +0x54
	bool m_bRootContinuityTransition; // +0xd8
	TVector m_oldAveTranslation; // +0xe0
	TVector m_aveTranslation; // +0xf0
	int m_numTicksPlayed; // +0x100
	bool m_updateMovement; // +0x104
	TVector m_translationTotal; // +0x110
	TVector m_translationCur; // +0x120
	TQuat m_rotationTotal; // +0x130
	TQuat m_rotationCur; // +0x140
	TCDimension m_dimBegin; // +0x150
	TCDimension m_dimDiff; // +0x158
	bool m_isRunning; // +0x160
	float m_speed; // +0x164
	bool m_loop; // +0x168
	int m_priority; // +0x16c
	bool m_isTweening; // +0x170
	bool m_isTweeningOut; // +0x171

	void SetAnim(short anim, int dstTick, float tweenTicks, float tweenWeight);
	void Init(void* model, short anim, int dstTick);
	void SetDst(const TCAnimTime& dst, float tweenTicks, float tweenWeight, unsigned int mode);

	void Interp(float tickFrac)
	{
		m_tweenElapsed += tickFrac;
		if (m_tweenElapsed > m_tweenLen)
			m_tweenElapsed = m_tweenLen;
		if (m_updateMovement)
		{
			float interp = TCAnimTime::QuadraticToLinear(m_tweenElapsed * m_tweenInvLen, m_tweenWeight);
			if (interp < 0.0f)
				interp = 0.0f;
			else if (interp > 1.0f)
				interp = 1.0f;
			IStandard->base.pIF->pBoneAnim->Root_Interp(m_model, interp);
		}
	}
	int GetTick() const { return m_timeState.m_time.tickTime0; } // name reconstructed









	TCharAnimStateTree()
	{
		m_pAnimName = 0;
		m_isRunning = false;
		m_priority = 0;
		m_isTweening = false;
		m_isTweeningOut = false;
		m_tweenOutTicks = 0;
		m_bRootContinuityTransition = false;
	}

	// GetMovement -- This step's share of the animation's root movement, with the tween's velocity blended in.
	void GetMovement(float tickFraction, TCharTMUpdate& charUpdate, bool& bUpdateRenderLag, bool bAddTweenVelocity)
	{
		bUpdateRenderLag = true;
		charUpdate.translation = m_translationTotal * tickFraction;
		if (bAddTweenVelocity && m_tweenInvLen != 1.0f)
		{
			float t = tickFraction * (m_tweenInvLen * m_tweenElapsed);
			TVector velocity = m_oldAveTranslation * MathSqr(tickFraction - t) + m_aveTranslation * t;
			velocity.y = 0.0f;
			charUpdate.translation += velocity;
		}
		MQuatScale(charUpdate.rotation, m_rotationTotal, tickFraction);
		m_numTicksPlayed++;
	}
};

#endif // CHARANIMSTATETREE_H
