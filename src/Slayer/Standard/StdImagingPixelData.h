#ifndef STDIMAGINGPIXELDATA_H
#define STDIMAGINGPIXELDATA_H

struct TImagingPixelData
{
	unsigned char red, green, blue, alpha;



















	TImagingPixelData()
		: red(0), green(0), blue(0), alpha(255)




	{
	}


	void Set(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
	{
		red = r; green = g; blue = b; alpha = a;
	}








	~TImagingPixelData()
	{
	}
};
#endif
