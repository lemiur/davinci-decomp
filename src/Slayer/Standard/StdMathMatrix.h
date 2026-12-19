#ifndef STDMATHMATRIX_H
#define STDMATHMATRIX_H
class TMatrix4;
#include "StdMathVector.h"
class TPlane;
class TMatrix3;
extern TMatrix4 m4Identity;
void Matrix3Mul(TMatrix3* pDst, const TMatrix3* pM1, const TMatrix3* pM2);
void Matrix4Mul(TMatrix4* pDst, const TMatrix4* pM1, const TMatrix4* pM2);
void Matrix4Transform(TVector* pDst, const TMatrix4* pM1, const TVector* pVector);
void Matrix3Transform(TVector* pDst, const TMatrix3* pM1, const TVector* pVector);
class TMatrix3
{
public:
	TVector rx;
	TVector ry;
	TVector rz;
	void InsertScale(const TVector& vSrc) { rx *= vSrc.x; ry *= vSrc.y; rz *= vSrc.z; }
	TMatrix3() {}
	TMatrix3(const TVector& x, const TVector& y, const TVector& z) : rx(x), ry(y), rz(z) {}

	TMatrix3 operator*(const TMatrix3& other) const
	{
		TMatrix3 result;
		Matrix3Mul(&result, this, &other);
		return result;
	}
	TVector operator*(const TVector& p) const;
	TMatrix3& operator*=(const TMatrix3& other)
	{
		TMatrix3 copy(*this);
		Matrix3Mul(this, &copy, &other);
		return *this;
	}
	void Identity();
};
inline void TMatrix3::Identity() // ORIGINAL-ASM
{
	asm
	{
		vmr32.xyzw vf5, vf0
		vmr32.xyzw vf6, vf5
		vmr32.xyzw vf7, vf6
		sqc2 vf5, 32(this)
		sqc2 vf6, 16(this)
		sqc2 vf7, 0(this)
	}
}










inline TVector TMatrix3::operator*(const TVector& p) const
{
	TVector result;
	Matrix3Transform(&result, this, &p);
	return result;
}



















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
	TMatrix4(const TVector& x, const TVector& y, const TVector& z, const TVector& l) : rx(x), ry(y), rz(z), rl(l) {}
	void ExtractScale(TVector* pDst) { pDst->x = rx.Normalize(); pDst->y = ry.Normalize(); pDst->z = rz.Normalize(); } // normalizes the basis rows, keeping their lengths
	TMatrix4(const TMatrix4& copy) : rx(copy.rx), ry(copy.ry), rz(copy.rz), rl(copy.rl) {}
	static const TMatrix4 IDENTITY;
	void Identity() { Vu0Identity(this); }
	void GenerateReflectionMatrix(const TPlane& plane);
	// Serialize -- Stream each vector as three components.
	void Serialize(TArchive& archive)
	{
		archive.LabelBegin("TMatrix4");
		archive << rx << ry << rz << rl;
		archive.LabelEnd();
	}
	void Inverse(const TMatrix4& src);
	TMatrix3* Get_Matrix3() { return reinterpret_cast<TMatrix3*>(this); }
	TMatrix4 operator*(const TMatrix4& other) const
	{
		TMatrix4 result;
		Matrix4Mul(&result, this, &other);
		return result;
	}
	const TMatrix3* Get_Matrix3() const { return reinterpret_cast<const TMatrix3*>(this); }
	u_long128 Row0() const { return rx.vec; }
	u_long128 Row1() const { return ry.vec; }
	u_long128 Row2() const { return rz.vec; }
	u_long128 Row3() const { return rl.vec; }
	void InsertScale(const TVector& vSrc) { rx *= vSrc.x; ry *= vSrc.y; rz *= vSrc.z; }
	bool operator==(const TMatrix4& other) const;
	bool operator!=(const TMatrix4& src) const;
	TVector operator*(const TVector& p) const { TVector ret; Matrix4Transform(&ret, this, &p); return ret; } // Apply the affine transform to a point.
	TMatrix4& operator*=(const TMatrix4& other) { TMatrix4 tmp(*this); Matrix4Mul(this, &tmp, &other); return *this; }
};
bool Matrix4Interpolate(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to, float t);
bool Matrix4InterpolateScaled(TMatrix4& dst, const TMatrix4& from, const TMatrix4& to, float t);
inline bool TMatrix4::operator==(const TMatrix4& other) const
{
	return rx == other.rx && ry == other.ry && rz == other.rz && rl == other.rl;
}
inline bool TMatrix4::operator!=(const TMatrix4& src) const
{
	if (rx != src.rx) return true;
	if (ry != src.ry) return true;
	if (rz != src.rz) return true;
	if (rl != src.rl) return true;
	return false;
}

// operator<<
inline TArchive& operator<<(TArchive& archive, TMatrix4& matrix) { matrix.Serialize(archive); return archive; }

// Invert a rigid transform by transposing the basis and rotating the negated translation. The block is volatile: retail's callers optimize less around it (IMovingBrush::ComputeChildData, TCBone::DefineFromBaseMesh).
inline void TMatrix4::Inverse(const TMatrix4& src) // ORIGINAL-ASM
{
	const TMatrix4* pSrc = &src;
	asm volatile
	{
		.set noreorder
		lq t0, 0(pSrc)
		lq t1, 16(pSrc)
		lq t2, 32(pSrc)
		lqc2 vf4, 48(pSrc)
		qmfc2 t3, vf0
		vsub.xyz vf4, vf0, vf4
		pextlw t4, t1, t0
		pextuw t5, t1, t0
		pextlw t6, t3, t2
		pextuw t7, t3, t2
		pcpyld t0, t6, t4
		pcpyud t1, t4, t6
		pcpyld t2, t7, t5
		qmtc2 t0, vf6
		qmtc2 t1, vf7
		qmtc2 t2, vf8
		vmove.w vf4, vf0
		vmulax.xyz ACC, vf6, vf4x
		vmadday.xyz ACC, vf7, vf4y
		vmaddz.xyz vf4, vf8, vf4z
		sq t0, 0(this)
		sq t1, 16(this)
		sq t2, 32(this)
		sqc2 vf4, 48(this)
	}
}

// The inverse of an orthonormal basis is its transpose.
inline void Matrix3Inverse(TMatrix3* pDst, const TMatrix3* pSrc) // ORIGINAL-ASM
{
	asm
	{
		.set noreorder
		lq t0, 0(pSrc)
		lq t1, 16(pSrc)
		lq t2, 32(pSrc)
		pextlw t4, t1, t0
		pextuw t5, t1, t0
		pextlw t6, zero, t2
		pextuw t7, zero, t2
		pcpyld t0, t6, t4
		pcpyud t1, t4, t6
		pcpyld t2, t7, t5
		sq t0, 0(pDst)
		sq t1, 16(pDst)
		sq t2, 32(pDst)
	}
}

#endif
