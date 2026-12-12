#ifndef STDMATHTRIG_H
#define STDMATHTRIG_H

#include "ps2_vu0.h"



































































































































































































































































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


















































































// MAbs -- The single-precision overload clears the sign bit with one EE instruction.
inline float MAbs(float value) { float retVal; asm { abs.s retVal, value } return retVal; }
// MAbs -- The double-precision overload uses a comparison.
inline double MAbs(double value)
{
	return value < 0.0 ? -value : value;

}

#endif
