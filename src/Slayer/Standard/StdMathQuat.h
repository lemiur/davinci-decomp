#ifndef STDMATHQUAT_H
#define STDMATHQUAT_H

#include "StdMathMatrix.h"
#include "StdArchive.h"
class TAxisAngle : public TVector4 // The fourth component holds the angle.
{
public:
	TAxisAngle() {}
	TAxisAngle(const TVector& axis, float angle) { w = angle; x = axis.x; y = axis.y; z = axis.z; }
};
// The first three components form the vector part and w is the scalar part.
class TQuat : public TVector4
{
public:

































	void Identity() { x = y = z = 0.0f; w = 1.0f; }
	// TQuat::TQuat
	TQuat(bool identity = false) { if (identity) { x = y = z = 0.0f; w = 1.0f; } }
	TQuat(float px, float py, float pz, float pw) { x = px; y = py; z = pz; w = pw; }

	using TVector4::Set;

	// TQuat::TQuat
	TQuat(const TQuat& copy) { x = copy.x; y = copy.y; z = copy.z; w = copy.w; }

	void Normalize();
	void Set(const TAxisAngle& aa);
	void Set(const TMatrix3& mat);
	void Set(const TMatrix4& mat);
	void MakeMatrix(TMatrix4& mat) const;
	TQuat operator*(const TQuat& q) const;
	TQuat operator/(const TQuat& q) const;






	// TQuat::operator[]
	float& operator[](int i) { return (&x)[i]; }


	TQuat& MakeClosest(const TQuat& qto);
	TQuat operator~() const { return TQuat(-x, -y, -z, w); } // Quaternion conjugate.
};

TQuat MQuatConjugate(const TQuat& q);
TQuat MQuatFromMatrix(const TMatrix4& mat);
TMatrix4 MMatrixFromQuat(const TQuat& q);
TQuat MQuatFromMatrix3(const TMatrix3& mat);
TMatrix4 MMatrixFromQuatConjugate(const TQuat& q);
TMatrix3 MMatrix3FromQuat(const TQuat& q);
void MMatrixFromRotTrans(TMatrix4& mat, const TQuat& q, const TVector& r);
TQuat MQuatFromAxisAng(float ang, const TVector& axis);
TQuat MQuatFromAxisAng(const TAxisAngle& aa);
TMatrix4 MMatrixFromAxisAng(float ang, const TVector& axis);
TAxisAngle MAxisAngFromQuat(const TQuat& q);
void MQuatScale(TQuat& out, const TQuat& q, float scale);

TQuat MQuatSlerp(const TQuat& quat_p, const TQuat& quat_q, float t, bool);
// operator<<
inline TArchive& operator<<(TArchive& archive, TQuat& quat)
{
	archive.LabelBegin("TQuat");
	archive << quat.x << quat.y << quat.z << quat.w;
	archive.LabelEnd();
	return archive;
}





















































































































































































































































































































// TQuat::MakeClosest -- Choose the sign that puts both rotations in the same quaternion hemisphere.
inline TQuat& TQuat::MakeClosest(const TQuat& qto)
{
	if (x * qto.x + y * qto.y + z * qto.z + w * qto.w < 0.0f)
	{
		x = -x; y = -y; z = -z; w = -w;
	}

	return *this;
}

#endif
