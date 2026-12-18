#ifndef STDMATHPLANE_H
#define STDMATHPLANE_H

#include "StdMathVector.h"




























// Points on the plane satisfy Dot(n, point) == d.
class TPlane
{
public:
	TVectorP n;
	float d;
	// TPlane::TPlane
	TPlane() {}
	TPlane(const TPlane& pSrc) : n(pSrc.n), d(pSrc.d) {}
	// TPlane::Set -- The plane through pPoint with normal pNormal (inlined in IMirrorPlane::Init).
	void Set(const TVector& pNormal, const TVector& pPoint) { n = pNormal; d = Dot(pNormal, pPoint); }











	// TPlane::operator* -- Signed displacement for a unit normal.
	float operator*(const TVector& pVec) const { return Dot(n, pVec) - d; }
	void ProjectPoint(TVector& vPoint) const;
	void Compute(const TVector& v1, const TVector& v2, const TVector& v3, float epsilon);
};

#endif
