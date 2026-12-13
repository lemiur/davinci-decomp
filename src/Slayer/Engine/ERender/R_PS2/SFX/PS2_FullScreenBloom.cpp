// flags: -inline deferred
// SetType and SetCutOff below are expanded in the constructor.
#include "PS2_FullScreenBloom.h"
#include "ps2lib_clut.h"
#include "PS2_FullScreenFX.h"

static inline int FloorToInt(float value)
{
	int result = (int)value;
	return result > value ? result - 1 : result;
}
#include "ps2_dmahelper.h"

























































































































































































enum { GS_UV = 3, GS_XYZ2 = 5 };

static inline unsigned long BloomUV(int u, int v)
{
	return (unsigned long)((u << 4) + 8) | ((unsigned long)((v << 4) + 8) << 16);
}

static inline unsigned long BloomXYZ(int x, int y)
{
	return (x << 4) | ((unsigned long)(y << 4) << 16);
}









PS2FSBloom::PS2FSBloom() // NONMATCHING: needs sceGifTag in include/libgifpk.h
{



	m_pPaletteData = new qwd128[64];
	m_pPalette = PS2Clut::Create(m_pPaletteData, 0, 256, 0x20);

	if (m_pPaletteData)
	{
		unsigned int* pPalData = (unsigned int*)m_pPaletteData;


		for (int i = 0; i < 256; ++i)
		{

			pPalData[(unsigned char)((i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1))] = (i << 24) + ((i << 16) + (i + (i << 8)));
		}
	}

	cmnFSFX.AddPalette(m_pPalette);





	redTint = 128;
	greenTint = 128;
	blueTint = 128;
	bloomCutOff = -1;
	m_bloomScale = 0;

	active = false;

	bloomType = 255;
	bMaterialUsed = false;

	pRenderTarget1 = 0;
	pRenderTarget2 = 0;
	pRenderTarget4 = pRenderTarget3 = 0;


	SetType(0);




	qwd128* pFalloff = new qwd128[128];

	m_falloffPalette = 0;

	m_pFalloffPaletteData[0] = pFalloff;
	m_pFalloffPaletteData[1] = pFalloff + 64;

	m_pFalloffPalette = PS2Clut::Create(m_pFalloffPaletteData[0], 0, 256, 0x20);

	SetCutOff(0);

	cmnFSFX.AddPalette(m_pFalloffPalette);





	unsigned int numQWords = 0;
	qwd128* pDMAData = 0;

	for (int numPass = 0; numPass < 2; ++numPass)
	{
		if (numPass == 1)
		{

			m_pBToADMA = new qwd128[numQWords + 1];


			m_dmaTagBToA.ui16[0] = numQWords + 1;
			m_dmaTagBToA.ui16[1] = DMA_REF >> 16;
			m_dmaTagBToA.ui32[1] = (unsigned int)m_pBToADMA;
			m_dmaTagBToA.ui32[2] = VIFSTALL_WAIT_FOR_PROG_GS;
			m_dmaTagBToA.ui32[3] = VIFUPLOAD_TO_GS | (numQWords + 1);


			pDMAData = m_pBToADMA;

			pDMAData->ul128 = 0;
			TGifTag* pGifTag = (TGifTag*)pDMAData;


			pGifTag->bits.NLOOP = numQWords;
			pGifTag->bits.EOP = GIFPACKET_CLOSE;
			pGifTag->bits.FLG = GIF_FLG_PACKED;
			pGifTag->bits.NREG = 1;
			pGifTag->bits.REGS0 = GIF_REG_AD;

			++pDMAData;
		}

		for (int y = 0; y < 32; y += 2)
		{
			if (y % 4 == 0)
			{


				for (int x = 0; x < 64; x += 16)
				{


					if (numPass == 1)
					{
						pDMAData[0].ul64[0] = BloomUV(x * 2 + 8, y * 2);
						pDMAData[0].ul64[1] = GS_UV;

						pDMAData[1].ul64[0] = BloomXYZ(x, y);
						pDMAData[1].ul64[1] = GS_XYZ2;

						pDMAData[2].ul64[0] = BloomUV(x * 2 + 24, y * 2 + 2);
						pDMAData[2].ul64[1] = GS_UV;

						pDMAData[3].ul64[0] = BloomXYZ(x + 16, y + 2);
						pDMAData[3].ul64[1] = GS_XYZ2;

						pDMAData += 4;
					}

					else
					{
						numQWords += 4;
					}
				}
			}

			else
			{

				for (int x = 0; x < 64; x += 8)
				{


					if (numPass == 1)
					{
						pDMAData[0].ul64[0] = BloomUV(x * 2 + 4, y * 2);
						pDMAData[0].ul64[1] = GS_UV;

						pDMAData[1].ul64[0] = BloomXYZ(x, y);
						pDMAData[1].ul64[1] = GS_XYZ2;

						pDMAData[2].ul64[0] = BloomUV(x * 2 + 12, y * 2 + 2);
						pDMAData[2].ul64[1] = GS_UV;

						pDMAData[3].ul64[0] = BloomXYZ(x + 8, y + 2);
						pDMAData[3].ul64[1] = GS_XYZ2;

						pDMAData += 4;
					}

					else
					{
						numQWords += 4;
					}
				}
			}
		}
	}
}



PS2FSBloom::~PS2FSBloom()
{
	if (m_pPalette)
	{
		delete[] m_pPaletteData;
		m_pPalette->Delete();
	}

	if (m_pFalloffPalette)
	{
		delete[] m_pFalloffPaletteData[0];
		m_pFalloffPalette->Delete();
	}
}



void PS2FSBloom::CalcCutoff()
{
	unsigned int* pPalData = (unsigned int*)m_pFalloffPaletteData[m_falloffPalette];
	unsigned int cutOffStart = bloomCutOff / 2;
	unsigned int cutOffRange = bloomCutOff - cutOffStart;


	m_pFalloffPalette->SetSource(pPalData);

	for (int i = 0; i < 256; ++i)
	{
		int palEntry = (unsigned char)((i & 0xe7) | ((i & 8) << 1) | ((i & 16) >> 1));
		int alphaVal;

		if (i >= bloomCutOff) alphaVal = 128;
		else if (i < cutOffStart) alphaVal = 0;


		else
		{

			float val = 1.0f - (float)(i - cutOffStart) / cutOffRange;

			val *= val;
			val *= 128;

			alphaVal = 128 - (int)val;
		}


		pPalData[palEntry] = (alphaVal << 24) + ((alphaVal << 16) + (alphaVal + (alphaVal << 8)));
	}


	m_falloffPalette = (m_falloffPalette + 1) & 1;
}



void PS2FSBloom::SetTint(float red, float green, float blue)
{
	if (this)
	{
		redTint = FloorToInt(128 * red);
		if (redTint < 0) redTint = 0;
		if (redTint > 255) redTint = 255;

		greenTint = FloorToInt(128 * green);
		if (greenTint < 0) greenTint = 0;
		if (greenTint > 255) greenTint = 255;

		blueTint = FloorToInt(128 * blue);
		if (blueTint < 0) blueTint = 0;
		if (blueTint > 255) blueTint = 255;
	}
}



void PS2FSBloom::SetCutOff(float cutOff)
{
	if (this)
	{
		int newCutOff = FloorToInt(255 * cutOff);


		if (newCutOff < 0) newCutOff = 0;
		if (newCutOff > 255) newCutOff = 255;

		if (bloomCutOff != newCutOff)
		{
			bloomCutOff = newCutOff;
			if (bloomCutOff > 1)
			{
				CalcCutoff();
			}
		}
	}
}



void PS2FSBloom::SetScale(unsigned char bloomScale)
{
	if (this)
	{
		if ((int)bloomScale > 2) m_bloomScale = 2;
		else if ((int)bloomScale < 0) m_bloomScale = 0; // QUIRK: the original lower bound test takes an unsigned byte.
		else m_bloomScale = bloomScale;
	}
}



void PS2FSBloom::SetActive(bool isActive)
{
	if (this)
	{
		active = isActive;
	}
}



void PS2FSBloom::SetType(unsigned int theType)
{
	if (this)
	{
		if (bloomType != theType)
		{
			if (pRenderTarget3) pRenderTarget3->Delete();
			if (pRenderTarget4) pRenderTarget4->Delete();


			pRenderTarget3 = PS2Surface::Create("BLOOM3", 0, 0, 0, 0x41, 128, 256, 0, 0, 0, 0, -1, -1);
			pRenderTarget4 = PS2Surface::Create("BLOOM4", 0, 0, 0, 0x41, 128, 128, 0, 0, 0, 0, -1, -1);

			bloomType = theType;
		}
	}
}



// UNWRITTEN: void PS2FSBloom::Render()
// {
//   PS2Surface* pBSBackBuffer;
//   int redScale;
//   int greenScale;
//   int blueScale;
//   int dmaMem;
//   PS2Surface* pDonkey1;
//   PS2Surface* pDonkey2;
//   PS2Surface* pDonkey3;
//   PS2Surface* pDonkey4;
//   PS2Surface* pFinalImage;





















































































































































// }




// UNWRITTEN: /* static */ void PS2FSBloom::AddBtoB(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface)
// {
//   int num_strips;
//   int tw;
//   int th;
//   int iVertStrip;






























// }




// UNWRITTEN: void PS2FSBloom::AddAtoB(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface)
// {
//   int num_strips;
//   int tw;
//   int th;
//   int iVertStrip;

































// }




// UNWRITTEN: void PS2FSBloom::CopyBtoA(const PS2Surface* pSrcSurface)
// {
//   int tw;
//   int th;
//   int page_addr;
//   int i;
//   int num_pages;
//   PS2ClutDesc* pClutDesc;


























































// }



// UNWRITTEN: void PS2FSBloom::MaskWithAlphaThreshold(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int)
// {
//   int tw;
//   int th;
//   float s1;
//   float s0;



































































// }
