#include "StdMathVector.h"
// flags: -inline deferred
// Normal inlines the later Normalize definition.
// StdMathVector.cpp -- vector lengths and normalization




























// TVector2::Normalize and TVector2::Length use the same planar magnitude.
// Normalize returns the original length and leaves a zero vector unchanged.
float TVector2::Normalize() { float mag = sqrtf(x * x + y * y); if (!mag) return 0.0f; float rcp = 1.0f / mag; x *= rcp; y *= rcp; return mag; }
float TVector2::Length() const { return sqrtf(x * x + y * y); }















































































































































// TVectorP::Normal, TVectorP::Normalize and TVectorP::Length use the three packed components.
// Normal preserves the source. Normalize changes it in place and returns the old length.
TVectorP TVectorP::Normal() const
{
	TVectorP v(*this);
	v.Normalize();
	return v;
}
float TVectorP::Normalize()
{
	float mag = x * x + y * y + z * z;
	if (0.0f == mag)
		return 0.0f;
	mag = sqrtf(mag);
	float rcp = 1.0f / mag;
	x *= rcp;
	y *= rcp;
	z *= rcp;
	return mag;
}
float TVectorP::Length() const
{
	return sqrtf(x * x + y * y + z * z);
}












































































TVector Normal(const TVector& source) // NONMATCHING: needs TVector::Normalize in ps2/ps2StdMathVector.h
{
	TVector dst(source);
	dst.Normalize();
	return dst;
}





































// Normal -- Normalize a copy and preserve the source.
TVector2 Normal(const TVector2& source)
{
	TVector2 v(source.x, source.y);
	v.Normalize();
	return v;
}
