// flags: -inline deferred
// The constructor inlines SetParams, which follows it.
#include "PS2_FullScreenGloom.h"
#include "ps2lib_clut.h"
#include "PS2_FullScreenFX.h"











































PS2FSGloom::PS2FSGloom() // NONMATCHING: palette multiply operands reversed
{
	m_bActive = false;

	m_nearDistance = 0;
	m_farDistance = 1;
	m_tmpNearDistance = 0;
	m_tmpFarDistance = 1;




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




			int palEntry = (i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1);
			pPalData[palEntry] = (int)(128 - 0.5f * (float)i) << 24;
		}

		cmnFSFX.AddPalette(m_pPalette);
	}




	m_pFalloffPaletteData = new qwd128[64];
	if (m_pFalloffPaletteData)
	{
		m_pFalloffPalette = PS2Clut::Create(m_pFalloffPaletteData, 0, 256, 0x20);

		unsigned int* pPalData = (unsigned int*)m_pFalloffPaletteData;


		m_pFalloffPalette->SetSource(pPalData);

		for (int i = 0; i < 256; ++i)
		{





			pPalData[(unsigned char)((i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1))] = ((i * 128 / 255) << 24) + ((i << 16) + (i + (i << 8)));
		}

		cmnFSFX.AddPalette(m_pFalloffPalette);
	}

	SetParams(200, 1500, 1.2f, 1.2f, 1.0f, 0.6f);
}



PS2FSGloom::~PS2FSGloom()
{
	if (m_pPalette)
	{
		delete[] m_pPaletteHeap;
	}
}



void PS2FSGloom::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}



void PS2FSGloom::SetParams(float fadeNear, float fadeFar, float red, float green, float blue, float density)
{
	if (this)
	{
		if (m_nearDistance != fadeNear || m_farDistance != fadeFar || m_density != density)
		{


			m_tmpNearDistance = fadeNear;
			m_tmpFarDistance = fadeFar;
			m_density = density;
			m_bUpdatePalette = true;
		}

		m_red = (unsigned int)(128 * red);
		m_green = (unsigned int)(128 * green);
		m_blue = (unsigned int)(128 * blue);
	}
}



// UNWRITTEN: void PS2FSGloom::PrepareForRender()
// {
//   TMatrix4x4* pProjectionMtx;
//   float farViewDistance;
//   float nearViewDistance;
//   float correctedFarDistance;
//   float nearFogWorld;
//   float nearPlaneClamped;
//   unsigned int* pPalData;
//   int colArray[256];
//   int colHits[256];
//   float nearFarDist;
//   float tmpdistance;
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



// UNWRITTEN: void PS2FSGloom::Render()
// {
//   PS2Surface* pBackBuffer;
//   PS2Surface* pRenderTarget1;
//   PS2Surface* pRenderTarget2;
//   PS2Surface* pRenderTarget3;
//   PS2Surface* pRenderTarget4;







































































// }



// UNWRITTEN: void PS2FSGloom::Blend(const PS2Surface* pSrcSurface, const PS2Surface* pDepthSurface, const PS2Surface* pDestSurface)
// {
//   int srcPwrWidth;
//   int srcPwrHeight;
//   int destPwrWidth;
//   int destPwrHeight;
//   int src_xoffset2;
//   int dest_xoffset2;
//   int src_strip_width2;
//   unsigned int i;
//   int src_xoffset;
//   int dest_xoffset;
//   int src_strip_width;
//   unsigned int i;
































































// }



// UNWRITTEN: void PS2FSGloom::MaskWithAlphaThreshold(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface)
// {
//   int tw;
//   int th;
//   int destHeight;
//   int src_xoffset;
//   int dest_xoffset;
//   int num_strips;
//   int src_strip_width;
//   unsigned int i;


































// }
