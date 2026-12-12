#include "PS2_FullScreenFog.h"
#include "ps2lib_clut.h"
#include "PS2_FullScreenFX.h"








































PS2FSFog::PS2FSFog() // NONMATCHING: palette multiply operands reversed
{



	m_bActive = false;
	m_bUpdatePalette = false;

	m_nearDistance = 0;
	m_farDistance = 0;
	m_tmpNearDistance = 0;
	m_tmpFarDistance = 100;
	m_bIncludeFarthest = false;

	m_redTint = 0;
	m_greenTint = 0;
	m_blueTint = 0;
	m_pTexture = 0;


	m_pPaletteHeap = new qwd128[128];
	m_pPaletteData[0] = m_pPaletteHeap;
	m_pPaletteData[1] = m_pPaletteHeap + 64;
	m_paletteIndex = 1;

	m_pPalette = PS2Clut::Create(m_pPaletteHeap, 0, 256, 0x20);

	unsigned int* pPalData = (unsigned int*)m_pPaletteHeap;



	for (int i = 0; i < 256; ++i)
	{




		int palEntry = (i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1);
		pPalData[palEntry] = (int)(0.5f * (float)i) << 24;
	}


	pPalData[0] = 0x80000000;


	cmnFSFX.AddPalette(m_pPalette);
}



PS2FSFog::~PS2FSFog()
{
	if (m_pPalette)
	{
		delete[] m_pPaletteHeap;
		m_pPalette->Delete();
	}
}



void PS2FSFog::SetParams(float nearDistance, float farDistance, float red, float green, float blue, float fogDensity, bool bIncludeFarthest, PS2Surface* pTexture)
{
	if (this)
	{
		if (m_nearDistance != nearDistance || m_farDistance != farDistance || m_redTint != red ||
			m_greenTint != green || m_blueTint != blue || m_pTexture != pTexture || m_fogDensity != fogDensity)
		{





			m_tmpNearDistance = nearDistance;
			m_tmpFarDistance = farDistance;

			m_redTint = red;
			m_greenTint = green;
			m_blueTint = blue;
			m_bUpdatePalette = true;
			m_pTexture = pTexture;
			m_bIncludeFarthest = bIncludeFarthest; // QUIRK: changing only this flag does not invalidate the palette.
			m_fogDensity = fogDensity;
		}
	}
}



void PS2FSFog::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}



// UNWRITTEN: void PS2FSFog::Render()
// {
//   PS2Surface* pBackBuffer;
//   unsigned int vramAddress;
//   int tw;
//   int th;
//   int src_xoffset;
//   int dest_xoffset;
//   unsigned int i;



























































// }



// UNWRITTEN: void PS2FSFog::PrepareForRender()
// {
//   TMatrix4x4* pProjectionMtx;
//   float farViewDistance;
//   float nearViewDistance;
//   float correctedFarDistance;
//   unsigned int color;
//   float nearFogWorld;
//   float nearPlaneClamped;
//   unsigned int* pPalData;
//   int colArray[256];
//   int colHits[256];
//   float nearFarDist;
//   float distance;
//   int fogDensity;
//   int i;
//   int minIndex;
//   int maxIndex;
//   int fogVal;
//   int greenIndex;
//   int i;
//   int i;
//   float prevVal;
//   int i;
//   int j;
//   float nextVal;
//   float scale;
//   float diff;
//   int interp;
//   int i;































































































































































// }



// UNWRITTEN: /* static */ void PS2FSFog::BackUpAlpha(const PS2Surface* pSrcBuffer, const PS2Surface* pDestBuffer)
// {
//   int pwrWidth;
//   int pwrHeight;
//   int numStrips;
//   int uDelta;
//   int uOffset;
//   int uNext;
//   int x;









































// }
