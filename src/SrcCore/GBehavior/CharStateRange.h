#ifndef CHARSTATERANGE_H
#define CHARSTATERANGE_H
#include "StdDynArray.h"
#include "StdAnimationTypes.h"
class TScrRange; class TScrSequence; class TScrLocals;

// TGCSRangeState -- Plays one range of a sequence; the subclasses step, tween or repeat through it.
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
	virtual float AdvanceTween(float tickFrac, TArray<int>& dCodeOut, TArray<int>& dTicksOut);

	float AdvanceStandard(float tickFrac, float scale, float invScale, TArray<int>& dCodeOut, TArray<int>& dTicksOut);

	int m_iCode; // +0x4
	short m_begin; // +0x8
	short m_end; // +0xa
	short m_next; // +0xc
	short m_dir; // +0xe
	int m_delta; // +0x10
	float m_cur; // +0x14
	float m_dirF; // +0x18
	bool m_tweeningToNext; // +0x1c
	float m_tween; // +0x20
	float m_scaleSpeed; // +0x24
	float m_scaleSpeedInv; // +0x28
	bool m_bTickedSingle; // +0x2c
};

#endif // CHARSTATERANGE_H
