#ifndef PS2_FULLSCREENGLOOM_H
#define PS2_FULLSCREENGLOOM_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;

class PS2FSGloom
{
public:
	PS2Clut* m_pPalette;
	qwd128* m_pPaletteHeap;
	qwd128* m_pPaletteData[2];
	int m_paletteIndex;
	bool m_bUpdatePalette;
	PS2Clut* m_pFalloffPalette;
	qwd128* m_pFalloffPaletteData;
	float m_density;
	bool m_bActive;
	unsigned char m_red;
	unsigned char m_green;
	unsigned char m_blue;
	float m_nearDistance;
	float m_farDistance;
	float m_tmpNearDistance;
	float m_tmpFarDistance;
	void MaskWithAlphaThreshold(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface);
	void Blend(const PS2Surface* pSrcSurface, const PS2Surface* pDepthSurface, const PS2Surface* pDestSurface);
	void Render();
	void PrepareForRender();
	void SetParams(float fadeNear, float fadeFar, float red, float green, float blue, float density);
	void SetActive(bool isActive);
	~PS2FSGloom();
	PS2FSGloom();
} __attribute__((aligned(16))); // DWARF size and TSFXManager::Init allocation.

#endif
