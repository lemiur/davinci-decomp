#include "StdMathVector.h"
// flags: -inline deferred
// Normal inlines the later Normalize definition.































float TVector2::Normalize() { float mag = MSqrtFast(x * x + y * y); if (!mag) return 0.0f; float rcp = 1.0f / mag; x *= rcp; y *= rcp; return mag; }
float TVector2::Length() const { return MSqrtFast(x * x + y * y); }

















































































































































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
	mag = MSqrtFast(mag);
	float rcp = 1.0f / mag;
	x *= rcp;
	y *= rcp;
	z *= rcp;
	return mag;
}
float TVectorP::Length() const
{
	return MSqrtFast(x * x + y * y + z * z);
}












































































TVector Normal(const TVector& source) // NONMATCHING: needs TVector::Normalize in ps2/ps2StdMathVector.h
{
	TVector dst(source);
	dst.Normalize();
	return dst;
}






































TVector2 Normal(const TVector2& source)
{
	TVector2 v(source.x, source.y);
	v.Normalize();
	return v;
}
