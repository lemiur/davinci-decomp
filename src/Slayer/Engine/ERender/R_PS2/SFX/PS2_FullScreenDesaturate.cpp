#include "PS2_FullScreenDesaturate.h"
#include "ps2lib_clut.h"
#include "PS2_FullScreenFX.h"

static inline bool TintChanged(const TRGBA& a, const TRGBA& b)
{
	return a.a != b.a || a.r != b.r || a.g != b.g || a.b != b.b;
}









































PS2FSDesaturate::PS2FSDesaturate()
{
	m_bActive = false;

	m_bUpdatePalette = true;




	m_pPaletteHeap = new qwd128[128];
	if (m_pPaletteHeap)
	{
		m_pPaletteData[0] = m_pPaletteHeap;
		m_pPaletteData[1] = m_pPaletteHeap + 64;
		m_paletteIndex = 1;

		m_pPalette = PS2Clut::Create(m_pPaletteHeap, 0, 256, 0x20);

		unsigned int* pPalData = (unsigned int*)m_pPaletteHeap;

		for (int i = 0; i < 256; ++i)
		{





			pPalData[(unsigned char)((i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1))] = ((i * 128 / 255) << 24) + ((i << 16) + (i + (i << 8)));
		}

		cmnFSFX.AddPalette(m_pPalette);
	}

	SetParams(1, 1, TRGBA(1, 1, 1, 1), 0, TRGBA(0, 0, 0, 0));
}



PS2FSDesaturate::~PS2FSDesaturate()
{
	if (m_pPalette)
	{
		delete[] m_pPaletteHeap;
	}
}



void PS2FSDesaturate::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}



void PS2FSDesaturate::SetParams(unsigned int cutOffType, float hiCutOff, const TRGBA& hiTint, float loCutOff, const TRGBA& loTint)
{
	if (this)
	{
		if (TintChanged(m_loTint, loTint) || TintChanged(m_hiTint, hiTint) ||
			m_loCutOff != loCutOff || m_hiCutOff != hiCutOff || m_cutOffType != cutOffType)
		{



			m_loTint = loTint;
			m_hiTint = hiTint;
			m_loCutOff = loCutOff;
			m_hiCutOff = hiCutOff;
			m_cutOffType = cutOffType;

			m_bUpdatePalette = true;
		}
	}
}



// UNWRITTEN: void PS2FSDesaturate::PrepareForRender()
// {
//   unsigned int* pPalData;
//   int loCutOff;
//   int hiCutOff;
//   float rRange;
//   unsigned int cutofftype;
//   int i;
//   int palEntry;
//   int alphaVal;
//   int redVal;
//   int greenVal;
//   int blueVal;
//   float scale;


























































































// }



// UNWRITTEN: void PS2FSDesaturate::Render()
// {
//   PS2Surface* pBackBuffer;






















// }



// UNWRITTEN: void PS2FSDesaturate::Blend(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface)
// {
//   int srcPwrWidth;
//   int srcPwrHeight;
//   int src_xoffset2;
//   int dest_xoffset2;
//   int num_strips2;
//   int src_strip_width2;
//   unsigned int i;










































// }
