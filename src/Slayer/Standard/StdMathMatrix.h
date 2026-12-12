#ifndef STDMATHMATRIX_H
#define STDMATHMATRIX_H

#include "StdMathVector.h"
class TPlane;
class TMatrix3
{
public:
	TVector rx;
	TVector ry;
	TVector rz;
};
class TMatrix4;
void Matrix4Transform(TVector* pDst, const TMatrix4* pM1, const TVector* pVector);





































































// The three basis rows precede the translation row rl.
class TMatrix4
{
public:
	TVector rx;
	TVector ry;
	TVector rz;
	TVector rl;
	// TMatrix4::TMatrix4
	TMatrix4() {}
	TMatrix4(bool bInit) { if (bInit) Identity(); }

	// TMatrix4::TMatrix4
	TMatrix4(const TMatrix4& copy) : rx(copy.rx), ry(copy.ry), rz(copy.rz), rl(copy.rl) {}
	// Identity
	void Identity() { Vu0Identity(this); }
	void GenerateReflectionMatrix(const TPlane& plane);
	// Serialize -- Stream each vector as three components.
	void Serialize(TArchive& archive)
	{
		archive.LabelBegin("TMatrix4");
		archive << rx << ry << rz << rl;
		archive.LabelEnd();
	}








	// Row0 through Row3 expose all four lanes, including the translation row.
	u_long128 Row0() const { return rx.vec; }
	u_long128 Row1() const { return ry.vec; }
	u_long128 Row2() const { return rz.vec; }
	u_long128 Row3() const { return rl.vec; }


	// TMatrix4::operator* -- Apply the affine transform to a point.
	TVector operator*(const TVector& p) const { TVector ret; Matrix4Transform(&ret, this, &p); return ret; }
};

void Matrix4Mul(TMatrix4* pDst, const TMatrix4* pM1, const TMatrix4* pM2);
void Matrix3Mul(TMatrix3* pDst, const TMatrix3* pM1, const TMatrix3* pM2);

void Matrix3Transform(TVector* pDst, const TMatrix3* pM1, const TVector* pVector);
bool Matrix4Interpolate(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to, float t);
bool Matrix4InterpolateScaled(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to, float t);









// operator<<
inline TArchive& operator<<(TArchive& archive, TMatrix4& matrix) { matrix.Serialize(archive); return archive; }

#endif
