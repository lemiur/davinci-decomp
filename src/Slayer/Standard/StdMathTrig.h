#ifndef STDMATHTRIG_H
#define STDMATHTRIG_H

#include "ps2_vu0.h"




































































































































































































































































inline float MSqrtFast(float value)
{
	float retVal;
	asm { sqrt.s retVal, value }
	return retVal;
}










// EE square root with the result stored through its address.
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

inline float MSin(float radAngle)
{


	return Vu0Sine(radAngle);







}

inline float MCos(float radAngle)
{


	return Vu0Cosine(radAngle);







}






inline void MSinCos(float radAngle, float* s, float* c)
{
	Vu0SinCos(radAngle, s, c);
}


















inline float MACos(float value)
{
	float retVal;






	Vu0ACos(&retVal, value);

	return retVal;

}



















































































inline float MAbs(float value) { asm { abs.s value, value } return value; }

inline double MAbs(double value) // NONMATCHING: expanded into BuildInverse
{
	return value < 0.0 ? -value : value;

}

#endif
