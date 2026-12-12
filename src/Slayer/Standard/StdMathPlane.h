#ifndef STDMATHPLANE_H
#define STDMATHPLANE_H

#include "StdMathVector.h"





























class TPlane
{
public:
	TVectorP n;
	float d;

	TPlane() {}
	TPlane(const TPlane& pSrc) : n(pSrc.n), d(pSrc.d) {}














	float operator*(const TVector& pVec) const { return Dot(n, pVec) - d; }
	void ProjectPoint(TVector& vPoint) const;
	void Compute(const TVector& v1, const TVector& v2, const TVector& v3, float epsilon);
};

#endif
