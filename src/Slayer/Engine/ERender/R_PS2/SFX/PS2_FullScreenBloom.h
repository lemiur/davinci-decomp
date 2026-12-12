#ifndef PS2_FULLSCREENBLOOM_H
#define PS2_FULLSCREENBLOOM_H

#include "ps2_vu0.h"

class PS2Surface;
class PS2Clut;
class PS2FSBloom
{
public:
	PS2Clut* m_pPalette;
	qwd128* m_pPaletteData;
	PS2Clut* m_pFalloffPalette;
	qwd128* m_pFalloffPaletteData[2];
	int m_falloffPalette;
	int estimatedTotalPacketSize;
	int bloomCutOff;
	int redTint;
	int greenTint;
	int blueTint;
	unsigned int bloomType;
	bool active;
	bool bMaterialUsed;
	unsigned char m_bloomScale;
	PS2Surface* pRenderTarget1;
	PS2Surface* pRenderTarget2;
	PS2Surface* pRenderTarget3;
	PS2Surface* pRenderTarget4;
	qwd128 m_dmaTagBToA;
	qwd128* m_pBToADMA;

	void MaskWithAlphaThreshold(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int);
	void CopyBtoA(const PS2Surface* pSrcSurface);
	void AddAtoB(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface);
	static void AddBtoB(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface);
	void Render();
	void SetType(unsigned int theType);
	void SetActive(bool isActive);
	void SetScale(unsigned char bloomScale);
	void SetCutOff(float cutOff);
	void SetTint(float red, float green, float blue);
	void CalcCutoff();
	~PS2FSBloom();
	PS2FSBloom();
};

extern PS2FSBloom* pIFSBloom;

#endif
