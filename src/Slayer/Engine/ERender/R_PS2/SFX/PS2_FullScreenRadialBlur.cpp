// flags: -inline deferred
// The constructor expands the parameter setters defined below.
#include "PS2_FullScreenRadialBlur.h"























































PS2FSRadialBlur::PS2FSRadialBlur()
{
	m_bActive = false;
	m_pFXBuffer = 0;
	m_pBlurTexture = 0;


	SetParams(1.02f, 1.02f);
}



PS2FSRadialBlur::~PS2FSRadialBlur()
{
}



void PS2FSRadialBlur::SetParams(float zoomx, float zoomy)
{
	if (this)
	{
		m_zoomx = zoomx;
		m_zoomy = zoomy;
	}
}



void PS2FSRadialBlur::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}






























void PS2FSRadialBlur::SetTexture(PS2Surface* pBlurTexture)
{
	if (this)
	{
		m_pBlurTexture = pBlurTexture;
	}
}



// UNWRITTEN: void PS2FSRadialBlur::Render()
// {
//   PS2Surface* m_pFXCurrent;
//   int numStrips;
//   int uDelta;
//   RadialCorner s_uvquadrant[4];
//   RadialCorner* pQuadrant;
//   int yOffset;
//   int y;
//   int xOffset;
//   int x;
//   int tmpuDelta;
//   int y0;
//   int uOffset;
//   int uNext;
//   int subx;
//   int absx;
//   PS2Surface* s_pBuffers[2];
//   float feedWidth;
//   float feedHeight;
//   int feedback;
//   PS2Surface* pSrcBuffer;
//   PS2Surface* pDestBuffer;
//   int pwrWidth;
//   int pwrHeight;
//   int scaledWidth;
//   int scaledHeight;
//   int numStrips;
//   int xOffset;
//   int yOffset;
//   int xStep;
//   int xNext;
//   int destBottom;
//   int x;












































































































































































































































































































// }
