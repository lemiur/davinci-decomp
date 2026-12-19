#include "CharStateRange.h"
#include "ScrTypes.h"

void TGCSRangeState::Enter(const TScrRange* pRange, const TScrSequence* pSeq, const TScrLocals* pLoc, int)
{
	if (pRange->beginAt == pRange->endOn)
	{
		EnterStandard(pRange, pLoc);
		m_cur = m_end;
	}
	else
		EnterStandard(pRange, pLoc);

	short totalVar = (short)pLoc->tweenVar + pRange->data0;

	if (pRange->data1 && totalVar != 0)
	{



		short idealRange = (short)(m_delta + 1) + (totalVar - pSeq->seqTickLength);
		if (idealRange <= 0)


			idealRange = 1;


		m_scaleSpeed = (float)((short)(m_delta + 1) - 1) / idealRange;
		m_scaleSpeedInv = 1.0f / m_scaleSpeed;
		m_scaleSpeed += 0.0001f;
	}
}

float TGCSRangeState::AdvanceTween(float tickFrac, TArray<int>& dCodeOut, TArray<int>& dTicksOut)
{
	m_tween += tickFrac;

	if (m_tween > 1.0f)
		return m_tween - 1.0f;


	dCodeOut.Add(m_iCode);
	dTicksOut.Add((int)m_cur);
	return 0.0f;

}

float TGCSRangeState::Advance(float tickFrac, TArray<int>& dCodeOut, TArray<int>& dTicksOut)
{

	return m_tweeningToNext
		? AdvanceTween(tickFrac, dCodeOut, dTicksOut)
		: AdvanceStandard(tickFrac, 1.0f, 1.0f, dCodeOut, dTicksOut);
}

void TGCSRangeState::SkipTo(float tick)
{
	float rel = m_dirF * (tick - m_begin);

	if (rel < 0.0f)
	{
		m_cur = m_begin;
	}
	else if (rel > m_delta)
	{
		if (m_next < 0)
		{

			m_cur = m_end;
		}
		else
		{
			m_tweeningToNext = true;
			m_tween = 1.0f;
		}
	}
	else
	{
		m_cur = tick;
	}
}





































































































































































































































































void TGCSRangeStateRepeat::Enter(const TScrRange* pRange, const TScrSequence*, const TScrLocals*, int)
{
	EnterStandard(pRange, 0);



	m_trackRepeat = 0.0f;
	m_repeat = pRange->data0;
	m_repeatInv = 0.000001f + 1.0f / pRange->data0;
}

float TGCSRangeStateRepeat::Advance(float tickFrac, TArray<int>& dCodeOut, TArray<int>& dTicksOut)
{

	return m_tweeningToNext
		? AdvanceTween(tickFrac, dCodeOut, dTicksOut)
		: AdvanceStandard(tickFrac, m_repeatInv, (float)m_repeat, dCodeOut, dTicksOut);


}
