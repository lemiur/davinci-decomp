#ifndef TCOLOR_MODEL_H
#define TCOLOR_MODEL_H
#include "StdColor.h"

class TColorModel
{
public:
	enum { MaxColors = 6 };
	TColor m_aColorList[MaxColors];
	int m_nCount;

	TColorModel();
	~TColorModel();
	TColorModel(const TColor& aColor);
	void Set(float fRed, float fGreen, float fBlue);
	void Set(const TRGBA& aColor);
	bool GetColorAt(float fPosition, TRGBA& rgbColor);

	void Clear(const TColor& aColor)
	{
		m_nCount = 1;
		m_aColorList[0] = aColor;
		m_aColorList[0].a = 255;

		for (int ii = 1; ii < MaxColors; ++ii)
			m_aColorList[ii] = TColor(255, 255, 255, 255);
	}
};

TArchive& operator<<(TArchive& aArchive, TColorModel& aColorModel);
#endif
