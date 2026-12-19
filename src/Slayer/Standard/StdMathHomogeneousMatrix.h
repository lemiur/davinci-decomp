#ifndef STDMATHHOMOGENEOUSMATRIX_H
#define STDMATHHOMOGENEOUSMATRIX_H

#include "StdMathMatrix.h"
// Four homogeneous rows, including the translation row.
class TMatrix4x4
{
public:
	TVector4 rx;
	TVector4 ry;
	TVector4 rz;
	TVector4 rl;

























	TVector operator*(const TVector& point) const { TVector ret; Vu0TransformPoint4(&ret, this, &point); return ret; }

	// TMatrix4x4::TMatrix4x4
	TMatrix4x4() {}
	TMatrix4x4(bool bInit) { if (bInit) Identity(); }


	// Identity
	void Identity() { Vu0Identity(this); }
	void ApplyScale(const TVector& scale)
	{
		Vu0Scale4(&rx, scale.x);
		Vu0Scale4(&ry, scale.y);
		Vu0Scale4(&rz, scale.z);
	}

















	// TMatrix4x4::operator* -- Return a new product without changing either operand.
	TMatrix4x4 operator*(const TMatrix4x4& p) const { TMatrix4x4 tmp; Vu0MatrixMul(&tmp, this, &p); return tmp; } // NONMATCHING: inlined at the call site
	// TMatrix4x4::operator*= -- Preserve the left operand while writing back the product.
	TMatrix4x4& operator*=(const TMatrix4x4& p) { TMatrix4x4 tmp(*this); Vu0MatrixMul(this, &tmp, &p); return *this; }

	void SetToRotation(const TVector& _axis, float rad);
};

class TMatrix4x4Methods
{
public:
	static bool BuildInverse(const TMatrix4x4& in, TMatrix4x4& tmInverse);
};

#endif
