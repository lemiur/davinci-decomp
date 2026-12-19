#ifndef STDANIMATIONTYPES_H
#define STDANIMATIONTYPES_H
#include "stdMemory.h" // MemSet
#include "StdMathInclude.h" // MathSqr
// Types shared by the bone-animation code (CIBone, GMAnimMesh, the GCharAnim state classes).
#include "StdMathVector.h"
#include "StdMathQuat.h"






















// TCBoneAnimTarget -- The bones an animation drives.
class TCBoneAnimTarget
{
public:
	short m_nBones;
	short m_bones[64];
	bool m_bUseRootRel;

	TCBoneAnimTarget() : m_nBones(0), m_bUseRootRel(true) {} TCBoneAnimTarget& operator=(const TCBoneAnimTarget& o) { m_bUseRootRel = o.m_bUseRootRel; m_nBones = o.m_nBones; for (int i = 0; i < m_nBones; i++) m_bones[i] = o.m_bones[i]; return *this; }
};

class TCDimension
{
public:
	float min;
	float max;
};

// TCAnimTime -- A point in an animation: the two ticks it lies between and the fraction between them.
class TCAnimTime
{
public:
	short tickTime0;
	short tickTime1;
	float t;
	static float QuadraticToLinear(float t, float weight) { return (2.0f - 4.0f * weight) * t * t + (4.0f * weight - 1.0f) * t; }
	TCAnimTime() : tickTime0(0), tickTime1(0), t(0.0f) {}
};

// TCAnimElapsedState -- How far an animation has played, and the interpolation toward its next destination.
class TCAnimElapsedState
{
public:
	TCAnimTime m_time;
	TCAnimTime m_preTransTime;
	short m_anim;
	int m_dirtySetCount;
	unsigned char m_modeTrans;
	float m_remainderInterp;
	float m_interpReturn;
	float m_interpReturnTrans;
	unsigned char m_dirtyDst;
	unsigned char m_dirtyInterp;
	unsigned char m_transitioned;
	unsigned char m_waitingToBeCleared;
	unsigned char m_inUpdateList;
	float m_interpElapsed;

	// The interpolation the bones read: how far through the destinations set this frame.
	void UpdateInterpReturn() { m_interpReturn = (m_dirtySetCount - 1 + m_interpElapsed) / m_dirtySetCount; } // name reconstructed
	void ResetInterp() { m_dirtySetCount = 0; m_interpReturn = 0.0f; m_interpElapsed = 0.0f; } // name reconstructed

	void Clear() // name reconstructed
	{
		m_remainderInterp = m_interpElapsed;
		m_dirtyInterp = false;
		m_dirtyDst = false;
		m_inUpdateList = false;
		UpdateInterpReturn();
		ResetInterp();
	}



	void A_SetDst(const TCAnimTime& dst)
	{
		if (m_waitingToBeCleared)
		{
			Clear();
			m_transitioned = false;
			m_waitingToBeCleared = false;
		}
		else if (!m_dirtyDst)
			ResetInterp();
		m_dirtyDst = true;
		m_dirtySetCount++;
		m_time.tickTime0 = dst.tickTime0;
		m_time.tickTime1 = dst.tickTime1;
		m_time.t = dst.t;
		m_interpElapsed = 0.0f;
		UpdateInterpReturn();
	}

	void A_SetAnim(short anim) // name reconstructed
	{
		m_interpReturnTrans = m_interpReturn;
		m_preTransTime.tickTime0 = m_time.tickTime0;
		m_preTransTime.tickTime1 = m_time.tickTime1;
		m_preTransTime.t = m_time.t;
		m_transitioned = true;
		m_waitingToBeCleared = false;
		m_anim = anim;
	}

	void A_Interp(float tickFrac)
	{
		if (m_waitingToBeCleared)
			Clear();
		if (tickFrac != m_interpElapsed)
		{
			m_interpElapsed = tickFrac;
			m_dirtyInterp = true;
			UpdateInterpReturn();
		}
		if (!m_dirtySetCount)
			m_interpReturn = tickFrac;
	}










































































































	TCAnimElapsedState() { MemSet(this, 0, sizeof(*this)); }
};

// TCharTMUpdate -- The root movement an animation step produces.
class TCharTMUpdate
{
public:
	TVector translation;
	TQuat rotation;
	TCDimension dims;
	bool bRootContinuityTransition;
};

#endif // STDANIMATIONTYPES_H
