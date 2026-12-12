#ifndef STDMATHVECTOR_H
#define STDMATHVECTOR_H

#include <eetypes.h>
#include "StdMathTrig.h"
#include "StdArchive.h"












































// Two single-precision components.
class TVector2
{
public:
	// TVector2::TVector2
	TVector2() {}
	TVector2(const TVector2& v) : x(v.x), y(v.y) {}
	TVector2(float ix, float iy) : x(ix), y(iy) {}



	float Normalize();
	float Length() const;

	float x;
	float y;
};

TVector2 Normal(const TVector2& source);










































































































































































































































































































































































































































































































































// TVector uses quadword storage. TVectorP stores only the three spatial coordinates.
#pragma cpp_extensions on
class TVectorP;
class TVector
{
public:
	union
	{
		u_long128 vec;
		struct { float x, y, z, w; };
	};

	// TVector::TVector
	TVector() {}
	TVector(float pX, float pY, float pZ) { Set(pX, pY, pZ); }
	TVector(const TVector& pSrc) : vec(pSrc.vec) {}
	TVector(const TVectorP& pSrc);
	TVector(u_long128 v) : vec(v) {}
	float Normalize();
	void Set(float pX, float pY, float pZ) { x = pX; y = pY; z = pZ; }
	float Length() const;


	TVector operator*(float f) const;
	TVector operator+(const TVector& v1) const;
	TVector& operator*=(float f);
	float LengthSquared() const;
	TVector operator-(const TVector& v1) const;
	TVector& operator+=(const TVector& v1);
	TVector& operator-=(const TVector& v1);































	// TVector::Zero
	void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

TVector Normal(const TVector& source);
float Dot(const TVector& v1, const TVector& v2);
TVector Cross(const TVector& v1, const TVector& v2);

#include "ps2StdMathVector.h"


















// operator<< -- Only the three spatial components are serialized.
inline TArchive& operator<<(TArchive& archive, TVector& vector)
{
	archive.Serialize(&vector, 3 * sizeof(float));
	return archive;
}



































// Packed three-component storage without a fourth lane.
class TVectorP
{
public:
	TVectorP() {}
	TVectorP(float pX, float pY, float pZ) : x(pX), y(pY), z(pZ) {}
	TVectorP(const TVectorP& pSrc) : x(pSrc.x), y(pSrc.y), z(pSrc.z) {}
	TVectorP(const TVector& pSrc) : x(pSrc.x), y(pSrc.y), z(pSrc.z) {}

	float Length() const;
	float Normalize();
	TVectorP Normal() const;
	float LengthSquared() const { return x * x + y * y + z * z; }
	// IsZero
	bool IsZero() const { return 0.0f == x && 0.0f == y && 0.0f == z; }
	// TVectorP::operator*
	TVectorP operator*(float pMul) const { return TVectorP(x * pMul, y * pMul, z * pMul); }






	// TVectorP::operator+
	TVectorP operator+(const TVectorP& pSrc) const { return TVectorP(x + pSrc.x, y + pSrc.y, z + pSrc.z); }
	TVectorP operator-(const TVectorP& pSrc) const { return TVectorP(x - pSrc.x, y - pSrc.y, z - pSrc.z); }


	// TVectorP::operator+=
	TVectorP& operator+=(const TVectorP& pSrc) { x += pSrc.x; y += pSrc.y; z += pSrc.z; return *this; }


























	// TVectorP::operator=
	TVectorP& operator=(const TVector& pSrc) { x = pSrc.x; y = pSrc.y; z = pSrc.z; return *this; }

	float x;
	float y;
	float z;
};










// TVector::TVector
inline TVector::TVector(const TVectorP& pSrc) { Set(pSrc.x, pSrc.y, pSrc.z); }









































// Four-component vector with a quadword view.
class TVector4
{
public:
	union
	{
		u_long128 vec;
		struct { float x, y, z, w; };
	};
	// TVector4::TVector4
	TVector4() {}
	TVector4(float px, float py, float pz, float pw) { Set(px, py, pz, pw); }
	TVector4 operator-() const { TVector4 result; result.vec = Vu0Negate4(this); return result; }



	// TVector4::Set
	void Set(float pX, float pY, float pZ, float pW) { x = pX; y = pY; z = pZ; w = pW; }

};
#pragma cpp_extensions reset
#endif
