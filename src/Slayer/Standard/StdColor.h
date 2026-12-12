#ifndef STDCOLOR_H
#define STDCOLOR_H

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
	TColor();
};

























inline TColor::TColor() {} // NONMATCHING: needs a caller to emit the inline constructor in StdImageConvert.cpp


#endif
