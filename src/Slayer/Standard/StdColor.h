#ifndef STDCOLOR_H
#define STDCOLOR_H

#include "StdArchive.h"

class TRGB;
class TRGBA;
#pragma cpp_extensions on
class TColor
{
public:
	union
	{
		struct
		{
			unsigned char b, g, r, a;
		};
		unsigned int data;
	};

	static void SetChannel(unsigned char& dest, float value)
	{
		unsigned int channel = (unsigned int)(255.0f * value);
		SetChannel(dest, channel);
	}

	static void SetChannel(unsigned char& dest, unsigned int channel)
	{
		if (channel > 255)
			dest = 255;
		else
			dest = channel;
	}

	TColor(unsigned char pA, unsigned char pR, unsigned char pG, unsigned char pB)
	{
		Set(pA, pR, pG, pB);
	}

	TColor(const TRGB& pSrc);
	TColor(const TRGBA& pSrc);
	TColor() {} // NONMATCHING: no standalone constructor emitted for StdImageConvert.cpp
	TColor(unsigned int color) { data = color; }
	void Set(const TRGBA& pSrc);

	TColor(const TColor& pSrc) { data = pSrc.data; }
	bool operator==(const TColor& pSrc) const { return data == pSrc.data; }
	bool operator!=(const TColor& pSrc) const { return data != pSrc.data; }
	void Set(unsigned char pA, unsigned char pR, unsigned char pG, unsigned char pB) { a = pA; r = pR; g = pG; b = pB; }


};
#pragma cpp_extensions reset
inline TArchive& operator<<(TArchive& archive, TColor& color)
{
	unsigned int data = color.data;
	archive.LabelBegin("TColor");
	archive << data;
	archive.LabelEnd();
	if (archive.IsReading())
		color.data = data;
	return archive;
}

























































class TRGB
{
public:
	float r;
	float g;
	float b;

	TRGB() : r(1.0f), g(1.0f), b(1.0f) {}
	TRGB(const TRGB& source) : r(source.r), g(source.g), b(source.b) {}
	TRGB(const TRGBA& source);
	TRGB(float _r, float _g, float _b) : r(_r), g(_g), b(_b) {}
	bool operator==(const TRGB& other) const { return r == other.r && g == other.g && b == other.b; } bool operator!=(const TRGB& other) const { return r != other.r || g != other.g || b != other.b; }
	void Set(float red, float green, float blue) { r = red; g = green; b = blue; }
};














































inline TArchive& operator<<(TArchive& archive, TRGB& color) { archive << color.r << color.g << color.b; return archive; }


















































class TRGBA
{
public:
	float a;
	float r;
	float g;
	float b;

	TRGBA() {}
	TRGBA(const TColor& color) { Set(color); }
	TRGBA(const TRGB& color) : a(1), r(color.r), g(color.g), b(color.b) {}





	TRGBA(const TRGBA& src) { r = src.r; g = src.g; b = src.b; a = src.a; }
	TRGBA(float pA, float pR, float pG, float pB) { Set(pA, pR, pG, pB); }
	void Set(float alpha, float red, float green, float blue) { r = red; g = green; b = blue; a = alpha; }

	void Set(const TColor& color)
	{
		a = (1.0f / 255.0f) * color.a;
		r = (1.0f / 255.0f) * color.r;
		g = (1.0f / 255.0f) * color.g;
		b = (1.0f / 255.0f) * color.b;
	}

	bool operator==(const TRGBA& other) const { return a == other.a && r == other.r && g == other.g && b == other.b; }




















	TRGBA operator+(const TRGBA& rgbColor) const { return TRGBA(a + rgbColor.a, r + rgbColor.r, g + rgbColor.g, b + rgbColor.b); }
	TRGBA operator-(const TRGBA& rgbColor) const { return TRGBA(a - rgbColor.a, r - rgbColor.r, g - rgbColor.g, b - rgbColor.b); }

	TRGBA AddRGB(const TRGBA& color) const
	{
		return TRGBA(a, r + color.r, g + color.g, b + color.b);
	}
	TRGBA operator*(float fMul) const { return TRGBA(a * fMul, r * fMul, g * fMul, b * fMul); }
};

inline TArchive& operator<<(TArchive& archive, TRGBA& rgba) { archive.LabelBegin("TRGBA"); archive << rgba.a << rgba.r << rgba.g << rgba.b; archive.LabelEnd(); return archive; }



#include "IsPOD.h"
namespace opt
{
	// Filter arrays relocate with MemCpy and Clear skips element destruction.
	template <> struct IsPOD<TRGBA> { static const bool value = true; };
	// TrivialSerialize<TColor> calls TArrayImpl<int>::SetLength: TColor arrays use the 4-byte POD storage.
	template <> struct IsPOD<TColor> { static const bool value = true; };
}






























































































inline void TColor::Set(const TRGBA& pSrc)
{
	SetChannel(a, (unsigned int)(255.0f * pSrc.a));
	SetChannel(r, (unsigned int)(255.0f * pSrc.r));
	SetChannel(g, (unsigned int)(255.0f * pSrc.g));
	SetChannel(b, (unsigned int)(255.0f * pSrc.b));
}






inline TColor::TColor(const TRGB& pSrc)
{
	SetChannel(r, pSrc.r);
	SetChannel(g, pSrc.g);
	SetChannel(b, pSrc.b);
	a = 255;
}

inline TColor::TColor(const TRGBA& pSrc)
{

	Set(pSrc);
}



































inline TRGB::TRGB(const TRGBA& source)
	: r(source.r), g(source.g), b(source.b)
{}
#endif
