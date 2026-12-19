#ifndef CHARSTATERANGE_H
#define CHARSTATERANGE_H
#include "StdDynArray.h"
#include "StdAnimationTypes.h"
#include "StdMathTrig.h" // MClamp
#include "ScrTypes.h" // TScrRange
// TGCSRangeState -- Plays one range of a sequence's ticks; the subclasses step, repeat or tween through it.
class TGCSRangeState
{
public:
	virtual void End()
	{
		m_tweeningToNext = true;
		m_tween = 1.0f;
	}
	virtual void Enter(const TScrRange* pRange, const TScrSequence* pSeq, const TScrLocals* pLoc, int lastDirection);
	virtual void SkipTo(float tick);
	virtual void GetAnimTime(TCAnimTime& out) const;
	virtual float Advance(float tickFrac, TArray<int>& dCodeOut, TArray<int>& dTicksOut);




	virtual ~TGCSRangeState() {}

	int m_iCode;
	short m_begin;
	short m_end;
	short m_next;
	short m_dir;
	int m_delta;
	float m_cur;
	float m_dirF;
	bool m_tweeningToNext;
	float m_tween;
	float m_scaleSpeed;
	float m_scaleSpeedInv;
	bool m_bTickedSingle;

protected:
	virtual float AdvanceTween(float tickFrac, TArray<int>& dCodeOut, TArray<int>& dTicksOut);
	float AdvanceStandard(float tickFrac, float scale, float invScale, TArray<int>& dCodeOut, TArray<int>& dTicksOut);
	void EnterStandard(const TScrRange* pRange, const TScrLocals*);
};

// EnterStandard -- Starts the range: its code, its ticks and direction, at normal speed and not tweening.
inline void TGCSRangeState::EnterStandard(const TScrRange* pRange, const TScrLocals*)
{
	m_tweeningToNext = false;
	m_tween = 0.0f;
	m_iCode = pRange->iCode;
	m_end = pRange->endOn;
	m_next = pRange->next;
	m_begin = pRange->beginAt;
	m_cur = m_begin;
	m_dir = pRange->direction;
	m_dirF = m_dir;
	m_delta = m_dir * (m_end - m_begin);
	m_scaleSpeed = 1.0f;
	m_scaleSpeedInv = 1.0f;
	m_bTickedSingle = false;
}

// TGCSRangeStateRepeat -- Plays the range a number of times.
class TGCSRangeStateRepeat : public TGCSRangeState
{
public:
	virtual void Enter(const TScrRange* pRange, const TScrSequence* pSeq, const TScrLocals* pLoc, int lastDirection);
	virtual float Advance(float tickFrac, TArray<int>& dCodeOut, TArray<int>& dTicksOut);
	virtual float AdvanceTween(float tickFrac, TArray<int>& dCodeOut, TArray<int>& dTicksOut);














	virtual ~TGCSRangeStateRepeat() {}

	float m_trackRepeat;
	int m_repeat;
	float m_repeatInv;
};
// TGCSRangeStateStep -- Plays the range in steps of a fixed number of ticks.
class TGCSRangeStateStep : public TGCSRangeState
{
public:
	virtual void Enter(const TScrRange* pRange, const TScrSequence*, const TScrLocals*, int)
	{
		if (pRange->beginAt == pRange->endOn)
		{
			EnterStandard(pRange, 0);
			m_cur = m_end;
			return;
		}
		EnterStandard(pRange, 0);
		m_step = pRange->data0;
		m_stepInv = 1.0f / pRange->data0;
	}

	virtual float Advance(float tickFrac, TArray<int>& dCodeOut, TArray<int>& dTicksOut)
	{

		return m_tweeningToNext
			? AdvanceTween(tickFrac, dCodeOut, dTicksOut)
			: AdvanceStandard(tickFrac, (float)m_step, m_stepInv, dCodeOut, dTicksOut);


	}

	virtual ~TGCSRangeStateStep() {}

	int m_step;
	float m_stepInv;
};

// TGCSRangeStateTween -- Plays the range eased by a tween weight.
class TGCSRangeStateTween : public TGCSRangeState
{
public:
	virtual void Enter(const TScrRange* pRange, const TScrSequence*, const TScrLocals* pLoc, int lastDirection);
	virtual void SkipTo(float tick);
	virtual void GetAnimTime(TCAnimTime& out) const
	{
		if (m_tweeningToNext)
		{
			out.tickTime0 = m_end;
			out.tickTime1 = m_next;
			return;
		}

		out.tickTime0 = m_begin;
		out.tickTime1 = m_end;

		if (m_tweenWeight == 0.5f)
			out.t = m_tween;
		else
			out.t = MClamp(TCAnimTime::QuadraticToLinear(m_tween, m_tweenWeight), 0, 1);
	}
	virtual float Advance(float tickFrac, TArray<int>& dCodeOut, TArray<int>& dTicksOut);


	virtual ~TGCSRangeStateTween() {}

	int m_tweenLen;
	float m_tweenInvLen;
	float m_tweenWeight;
};

#endif // CHARSTATERANGE_H
