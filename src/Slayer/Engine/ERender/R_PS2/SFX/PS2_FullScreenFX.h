#ifndef PS2_FULLSCREENFX_H
#define PS2_FULLSCREENFX_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;
class TDisplaceProperties;
class DmaRefClass;
class PS2FSDMA
{
public:
	DmaRefClass* dmaTagPtr;
	qwd128* pLastGSDMAHeader;
	qwd128* pCurrentDMAData;
	qwd128* pStartDMAData;
	unsigned int* pCurrentVIFData;
	int numCurrentQWords;
	int estimatedTotalPacketSize;
	void Begin(int packetSize, const char*);
	void End();
	void BeginGSPacked();
	void EndGSPacked();
};

class PS2FSCommon
{
public:
	PS2Surface* m_pClutTextures[3];
	unsigned char m_clutTextureIndex;
	unsigned char m_numPalettes;
	bool m_bZBufferUpdated;
	bool m_bLuminositySet;
	PS2Clut* m_pGreyPalette;
	qwd128* m_pGreyPaletteData;
	qwd128 m_dmaTagBToA;
	qwd128* m_pBToADMA;
	PS2FSDMA dmaMake;
	void BeginFrame()
	{
		m_bLuminositySet = false;
		m_bZBufferUpdated = true;
	}
	void UploadPalettes();
	void UpdatePalette();
	void AddPalette(PS2Clut* pClut);
	void BlurHeight(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int srcWidth, int srcHeight);
	void BlurWidth(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int srcWidth, int srcHeight);
	void CopyZtoA(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, bool bUseDestTest);
	void CalcLuminosity(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface);
	void CopyBtoA(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int pageNum);
	void AddAtoB(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface);
	void AddBtoB(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int pageNum);
	void CopyStripRGtoBA(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int pageNum);
	void CopyRGtoBA(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int writeMask);
	void BufferCopyScale(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int r, int g, int b, bool useTexAlpha, unsigned long alphaBlend, bool bUseAlphaTest, unsigned int pixelMask, const TDisplaceProperties* pDisplacement);
	void ClearBuffer(const PS2Surface* pDestSurface, unsigned int pixelMask, unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha);
	void InitSharedStates();
	void Init();
	~PS2FSCommon();
};

extern PS2FSCommon cmnFSFX;

#endif
