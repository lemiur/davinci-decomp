#include "PS2_FullScreenDepthBlur.h"
#include "ps2lib_clut.h"
#include "PS2_FullScreenFX.h"
























































PS2FSDepthBlur::PS2FSDepthBlur()
{



	m_bActive = false;
	m_blurDescription = 0;

	m_blurNear = 0;
	m_blurFar = 1;
	m_blurPower = 1;


	m_pPaletteHeap = new qwd128[128];
	m_pPaletteData[0] = m_pPaletteHeap;
	m_pPaletteData[1] = m_pPaletteHeap + 64;
	m_paletteIndex = 1;

	m_pPalette = PS2Clut::Create(m_pPaletteHeap, 0, 256, 0x20);

	unsigned int* pPalData = (unsigned int*)m_pPaletteHeap;

	for (int i = 0; i < 256; ++i)
	{
		int palEntry = (i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1);






		int value = i > 128 ? 128 : i;


		pPalData[palEntry] = value | (value << 8) | (value << 16) | (value << 24);
	}

	cmnFSFX.AddPalette(m_pPalette);
}



PS2FSDepthBlur::~PS2FSDepthBlur()
{
	if (m_pPalette)
	{
		delete[] m_pPaletteHeap;
	}
}



void PS2FSDepthBlur::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}



void PS2FSDepthBlur::SetParams(unsigned int blurFlags, float fadeNear, float fadeFar, float power)
{
	if (this)
	{
		if (m_blurDescription != blurFlags || m_blurNear != fadeNear || m_blurFar != fadeFar || (m_blurPower != power && (blurFlags & 2)))
		{



			m_blurDescription = blurFlags;
			m_blurNear = fadeNear;
			m_blurFar = fadeFar;
			m_blurPower = power;
			m_bUpdatePalette = true;
		}
	}
}



// UNWRITTEN: void PS2FSDepthBlur::PrepareForRender()
// {
//   float nearBlurWorld;
//   float nearPlaneClamped;
//   unsigned int iNear;
//   unsigned int iFar;
//   float gradient;
//   float cx;
//   unsigned int* pPalData;
//   int i;
//   int index;
//   int alpha;






































































// }



// UNWRITTEN: void PS2FSDepthBlur::Render()
// {
//   PS2Surface* pBackBuffer;
//   PS2Surface* pRenderTarget1;
//   PS2Surface* pRenderTarget2;
//   PS2Surface* pRenderTarget3;
//   PS2Surface* pRenderTarget4;
//   PS2Surface* pFinalBuffer;























































// }



// UNWRITTEN: void PS2FSDepthBlur::Blend(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface)
// {
//   int srcPwrWidth;
//   int srcPwrHeight;
//   int destPwrWidth;
//   int destPwrHeight;












































// }
