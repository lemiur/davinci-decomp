#ifndef STDMATHHOMOGENEOUSMATRIX_H
#define STDMATHHOMOGENEOUSMATRIX_H

#include "StdMathMatrix.h"

class TMatrix4x4
{
public:
	TVector4 rx;
	TVector4 ry;
	TVector4 rz;
	TVector4 rl;




























	TMatrix4x4() {}




	void Identity() { Vu0Identity(this); }
	void ApplyScale(const TVector& scale);























	TMatrix4x4 operator*(const TMatrix4x4& p) const { TMatrix4x4 tmp; Vu0MatrixMul(&tmp, this, &p); return tmp; } // NONMATCHING: inlined at the call site

	TMatrix4x4& operator*=(const TMatrix4x4& p) { TMatrix4x4 tmp(*this); Vu0MatrixMul(this, &tmp, &p); return *this; } // NONMATCHING: VU0 multiply temporary and inlining

	void SetToRotation(const TVector& _axis, float rad);
};

class TMatrix4x4Methods
{
public:
	static bool BuildInverse(const TMatrix4x4& in, TMatrix4x4& tmInverse);
};

#endif
