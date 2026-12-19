#ifndef STDMATHTRIG_H
#define STDMATHTRIG_H

#include "ps2_vu0.h"

inline int MMin(const int x, const int y) { if (x < y) return x; else return y; }
inline int MMax(const int x, const int y) { if (x > y) return x; else return y; }

inline float MMax(float a, float b) { float result; asm { max.s result, a, b } return result; } // ORIGINAL-ASM
inline float MMin(float a, float b) { float result; asm { min.s result, a, b } return result; } // ORIGINAL-ASM
inline float MClamp(float value, float minValue, float maxValue)
{
	float result;
	asm
	{
		min.s result, value, maxValue
		max.s result, result, minValue
	}
	return result;
}

// MClamp -- The integer overload compares in C (inlined in IGridPuzzle::SelectKey and ICombinationLockPuzzleTrigger::Trigger).
inline int MClamp(int value, int minValue, int maxValue)
{
	if (value < minValue) return minValue;
	if (value > maxValue) return maxValue;
	return value;
}

// MClamp -- Mixed types (a float clamped by int bounds) take this template; the overloads above take the exact ones.
template <class T, class U, class V> inline T MClamp(T value, U minValue, V maxValue)
{
	if (value < minValue) return minValue;
	if (value > maxValue) return maxValue;
	return value;
}





















































// Fold the angle into the first octant, evaluate the VU0 polynomial,
// then apply the original quadrant signs.
inline float MATan(float x, float z) // ORIGINAL-ASM
{
	float angle;
	float* pAngle = &angle;
	asm
	{
		.set noreorder
		addi t1, zero, 21
		ctc2 t1, vi1
		lui t2, 0x8000
		mfc1 t0, x
		nor t3, t2, t2
		mfc1 t1, z
		and t4, t3, t0
		and t5, t3, t1
		mtc1 t4, x
		or t6, t4, t5
		mtc1 t5, z
		beq t6, zero, done
		and t1, t2, t1
		nop
		and t0, t2, t0
		c.lt.s x, z
		or t2, t0, t1
		bc1f reciprocal
		and t3, t0, t1
		nop
		b evaluate
		div.s z, x, z
		nop
	reciprocal:
		div.s z, z, x
	evaluate:
		mfc1 t0, z
		nop
		qmtc2 t0, vf1
		vmul.x vf2, vf1, vf1
		vlqd.xyzw vf21, (--vi1)
		vlqd.xyzw vf20, (--vi1)
		vlqd.xyzw vf30, (--vi1)
		vmul.x vf4, vf2, vf2
		vmul.x vf3, vf2, vf1
		vmulw.x vf22, vf2, vf21w
		vadda.x ACC, vf0, vf1
		vmul.x vf5, vf4, vf1
		vmul.x vf7, vf4, vf3
		vmul.x vf6, vf3, vf3
		vmaddax.x ACC, vf3, vf20x
		vmul.x vf9, vf5, vf4
		vmul.x vf11, vf7, vf4
		vmul.x vf13, vf6, vf7
		vmadday.x ACC, vf5, vf20y
		vmaddaz.x ACC, vf7, vf20z
		vmul.x vf15, vf9, vf6
		vmaddaw.x ACC, vf9, vf20w
		vmaddax.x ACC, vf11, vf21x
		vmadday.x ACC, vf13, vf21y
		vmaddaz.x ACC, vf15, vf21z
		vmadd.x vf1, vf15, vf22
		vlqd.xyzw vf31, (--vi1)
		bc1f quadrant
		vmaxw.xyzw vf29, vf0, vf0w
		nop
		vsub.x vf1, vf30, vf1
	quadrant:
		nor t1, t1, t1
		qmfc2 t0, vf1
		and t1, t1, t2
		beq t1, zero, checkNegative
		or t0, t0, t2
		nop
		qmtc2 t0, vf1
		vadd.x vf1, vf1, vf31
		b done
		qmfc2 t0, vf1
		nop
	checkNegative:
		beq t3, zero, done
		vsuba.x ACC, vf0, vf31
		nop
		qmtc2 t0, vf1
		vmsub.x vf1, vf29, vf1
		qmfc2 t0, vf1
	done:
		sw t0, 0(pAngle)
	}
	return angle;
}




















































































// The project math.h stand-in lacks the single-precision declaration.
extern "C" float sqrtf(float);















// MSqrt -- Store the EE square root through the result address.
inline float MSqrt(float value)
{
	float retVal;
	float* pRet = &retVal;
	asm
	{
		sqrt.s value, value
		swc1 value, 0(pRet)
	}
	return retVal;

}
// MSin
inline float MSin(float radAngle)
{


	return Vu0Sine(radAngle);







}
// MCos
inline float MCos(float radAngle)
{


	return Vu0Cosine(radAngle);







}





// MSinCos
inline void MSinCos(float radAngle, float* s, float* c)
{
	Vu0SinCos(radAngle, s, c);
}

















// MACos
inline float MACos(float value)
{
	float retVal;






	Vu0ACos(&retVal, value);

	return retVal;

}
















































































// MAbs -- The integer overload negates a negative value.
inline int MAbs(int value) { return value < 0 ? -value : value; }
// MAbs -- The single-precision overload clears the sign bit with one EE instruction.
inline float MAbs(float value) { float retVal; asm { abs.s retVal, value } return retVal; }
// MAbs -- The double-precision overload uses a comparison.
inline double MAbs(double value)
{
	return value < 0.0 ? -value : value;

}
inline bool MathIsEqual(float t1, float u2, float e3) { return MAbs(t1 - u2) <= e3; }
// MathWrapFloat -- Wraps a value into [0, fTotal): the fraction of whole spans, scaled back, plus one span below zero.
inline float MathWrapFloat(float fValue, float fTotal) { float fWrap = fValue / fTotal; fWrap -= (int)fWrap; fWrap *= fTotal; return fWrap + (fValue < 0.0f ? fTotal : 0.0f); }
inline float MathWrapRangeFloat(float fValue, float fBegin, float fEnd) { return fBegin + MathWrapFloat(fValue - fBegin, fEnd - fBegin); }
// MathAbs -- The generic form compares with zero; for a float it branches where MAbs uses abs.s.
template <class T> inline T MathAbs(const T t1) { return t1 < 0 ? -t1 : t1; }
// PS2Powf -- The renderer's VU0 power approximation (PS2_Manager.cpp); it returns through a pointer.
void PS2Powf(float* pRetVal, float x, float pwr);
// MPow -- x to the power pwr; callers keep the result in a stack temporary (IMovingProp::Init, ICharacter::PowerSlideFriction).
inline float MPow(float x, float pwr) { float fRetVal; PS2Powf(&fRetVal, x, pwr); return fRetVal; }
#endif
