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

	void Set(const TRGBA& pSrc);

	TColor(const TColor& pSrc) { data = pSrc.data; }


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
	bool operator==(const TRGB& other) const { return r == other.r && g == other.g && b == other.b; }
};















































inline TArchive& operator<<(TArchive& archive, TRGB& color) { return archive << color.r << color.g << color.b; }


















































class TRGBA
{
public:
	float a;
	float r;
	float g;
	float b;

	TRGBA() {}
	TRGBA(const TColor& color) { Set(color); }
	void Set(const TColor& color)
	{
		a = (1.0f / 255.0f) * color.a;
		r = (1.0f / 255.0f) * color.r;
		g = (1.0f / 255.0f) * color.g;
		b = (1.0f / 255.0f) * color.b;
	}
	TRGBA(float pA, float pR, float pG, float pB) : a(pA), r(pR), g(pG), b(pB) {}
};


















































































































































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
{
}
#endif
