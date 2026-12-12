#ifndef PS2LIB_SURFACE_H
#define PS2LIB_SURFACE_H

#include "ps2lib_simpleCache.h"

class PS2SurfaceUploadData
{
public:
	unsigned int m_srcAddress;
	unsigned short m_blockOffset;
	unsigned char m_pageWidth;
	unsigned char m_pixelType;

	PS2SurfaceUploadData();
	void Reset();
	static unsigned int GetUploadSize(unsigned int bufferSize, unsigned int explicitSource)
	{
		unsigned int count = 7;
		if (!explicitSource)
			count = (bufferSize >> 4) + 5;
		return count;
	}
	void CalcSrcAddressAndCopy(u_long128*& pLocalSrc, u_long128*& pMipSrc, int width, int height,
		int xOffset, int yOffset, int trxWidth, int trxHeight, int bpp, unsigned int uploadFlags);
};

#endif
