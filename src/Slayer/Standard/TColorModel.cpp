#include "TColorModel.h"



TColorModel::TColorModel()
{
	Clear(TColor(255, 255, 255, 255));
}

TColorModel::~TColorModel()
{
}






TColorModel::TColorModel(const TColor& aColor)
{
	Clear(aColor);
}
















void TColorModel::Set(float fRed, float fGreen, float fBlue)
{
	Clear(TColor(TRGB(fRed, fGreen, fBlue)));
}






void TColorModel::Set(const TRGBA& aColor)
{
	Clear(TColor(aColor));
}





































































































bool TColorModel::GetColorAt(float fPosition, TRGBA& rgbColor) // NONMATCHING: packed TColor to TRGBA conversion uses PS2 vector instructions
{
	struct TInline
	{
		static void RGBLerp(TRGBA& dst, const TColor& c1, const TColor& c2, float weight)
		{
			dst.r = (1.0f / 255.0f) * c1.r * (1.0f - weight) + (1.0f / 255.0f) * c2.r * weight;
			dst.g = (1.0f / 255.0f) * c1.g * (1.0f - weight) + (1.0f / 255.0f) * c2.g * weight;
			dst.b = (1.0f / 255.0f) * c1.b * (1.0f - weight) + (1.0f / 255.0f) * c2.b * weight;
		}
	};

	if (m_nCount == 1)
	{
		rgbColor.Set(m_aColorList[0]);
		rgbColor.a = 1.0f;
		return true;
	}

	int nKnotFirst = 0;
	bool bReturn = false;

	for (int ii = nKnotFirst; ii < m_nCount; ++ii)
	{
		float fKnotTime = (1.0f / 255.0f) * m_aColorList[ii].a;
		if (fKnotTime > fPosition)
		{
			if (ii == 0)
			{
				rgbColor = m_aColorList[ii];
				rgbColor.a = 1.0f;
			}
			else
			{
				float fPrevKnotTime = (1.0f / 255.0f) * m_aColorList[ii - 1].a;
				float fRange = fKnotTime - fPrevKnotTime;
				float fDist = fPosition - fPrevKnotTime;
				float fPortion = fDist / fRange;
				TInline::RGBLerp(rgbColor, m_aColorList[ii - 1], m_aColorList[ii], fPortion);
				rgbColor.a = 1.0f;
			}

			bReturn = true;
			break;
		}

		else if (ii == m_nCount - 1)
		{
			rgbColor = m_aColorList[ii];
			rgbColor.a = 1.0f;
			bReturn = true;
			break;
		}
	}
	return bReturn;


}




















TArchive& operator<<(TArchive& aArchive, TColorModel& aColorModel)
{
	aArchive << aColorModel.m_nCount;

	for (int ii = 0; ii < aColorModel.m_nCount; ++ii)
	{
		aArchive << aColorModel.m_aColorList[ii];
	}

	return aArchive;
}
