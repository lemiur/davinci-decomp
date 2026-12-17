#ifndef STDNORMAL_H
#define STDNORMAL_H

#include "StdMathVector.h"

class TRFNormal
{
public:
	unsigned char x;
	unsigned char y;
	unsigned char z;
	unsigned char w;
	TRFNormal() {} TRFNormal(const TVector& src);
	unsigned char F2I(float f) { int i = (int)(f * 127.0f); i += 128; if (i < 0) i = 0; if (i > 255) i = 255; return (unsigned char)i; }
	operator TVector() const;
	void Set(float X, float Y, float Z);
};


















inline TRFNormal::TRFNormal(const TVector& src)
{
	x = F2I(src.x); y = F2I(src.y); z = F2I(src.z);
}
inline TArchive& operator<<(TArchive& archive, TRFNormal& N)
{
	if (archive.version >= 0x52023)
		archive.Serialize(&N, 4);
	else
	{
		if (archive.IsReading())
		{
			TVector v;
			archive << v;
			N.Set(v.x, v.y, v.z);
		}
		else
		{
			TVector v = N;
			archive << v;
		}
	}
	return archive;
}
inline TRFNormal::operator TVector() const
{
	return TVector((x - 128.0f) * (1.0f / 127.0f), (y - 128.0f) * (1.0f / 127.0f), (z - 128.0f) * (1.0f / 127.0f));



}

inline void TRFNormal::Set(float X, float Y, float Z)
{
	x = F2I(X);
	y = F2I(Y);
	z = F2I(Z);
}

#endif
