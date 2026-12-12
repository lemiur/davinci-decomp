// flags: -inline deferred
// The constructor expands the parameter setters defined below.
#include "PS2_FullScreenCCTV.h"
#include <stdlib.h>







































PS2FSCCTV::PS2FSCCTV()
{
	m_currentOffset = 0;
	m_barSpeed = 0;
	m_bActive = false;
	m_pNoiseData = new unsigned short[64];


	TUVOffset* pOffset = (TUVOffset*)m_pNoiseData;
	{
		for (int i = 0; i < 64; ++i)
		{
			unsigned short offset = i * 2;

			pOffset[i].m_u = offset;
			pOffset[i].m_v = offset;
		}
	}
	{
		for (int i = 0; i < 64; ++i)
		{
			int swapIndexU = ((rand() & 0x7fff) * 64) >> 15;
			int swapIndexV = ((rand() & 0x7fff) * 64) >> 15;
			unsigned char swapValU = pOffset[swapIndexU].m_u;
			unsigned char swapValV = pOffset[swapIndexV].m_v;


			pOffset[swapIndexU].m_u = pOffset[i].m_u;
			pOffset[i].m_u = swapValU;

			pOffset[swapIndexV].m_v = pOffset[i].m_v;
			pOffset[i].m_v = swapValV;
		}
	}
	SetParams(1, 1, 60);
	SetTextures(0, 0);
}



PS2FSCCTV::~PS2FSCCTV()
{
	delete[] m_pNoiseData;
}



void PS2FSCCTV::SetParams(float noiseScale, float barScale, float barSpeed)
{
	if (this)
	{
		m_noiseScale = (int)(128 * noiseScale);
		m_barsScale = (int)(128 * barScale);

		if (m_noiseScale > 128) m_noiseScale = 128;
		if (m_barsScale > 128) m_barsScale = 128;

		m_barSpeed = barSpeed;
	}
}



void PS2FSCCTV::SetTextures(PS2Surface* pNoiseTexture, PS2Surface* pBarsTexture)
{
	if (this)
	{
		m_pNoiseTexture = pNoiseTexture;
		m_pBarsTexture = pBarsTexture;
	}
}



void PS2FSCCTV::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}



// UNWRITTEN: void PS2FSCCTV::Render()
// {
//   unsigned char textureLoaded;
//   PS2Surface* pBackBuffer;
//   int srcWidth;
//   int srcHeight;
//   int numBlocksY;
//   int numBlocksX;
//   int y;
//   int x;
//   TUVOffset* pOffset;
//   int numStrips;
//   int x0;
//   int y0;
//   int i;
//   int x1;
//   PS2Surface* pBackBuffer;
//   int destHeight;
//   int numStrips;
//   unsigned int v0;
//   unsigned int v1;
//   int band;
//   unsigned int srcIndex;












































































































































// }
