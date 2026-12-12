#ifndef PS2_FULLSCREENDEPTHBLUR_H
#define PS2_FULLSCREENDEPTHBLUR_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;

class PS2FSDepthBlur
{
public:
	PS2Clut* m_pPalette;
	qwd128* m_pPaletteHeap;
	qwd128* m_pPaletteData[2];
	int m_paletteIndex;
	bool m_bUpdatePalette;
	unsigned int m_blurDescription;
	bool m_bActive;
	float m_blurNear;
	float m_blurFar;
	float m_blurPower;
	void Blend(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface);
	void Render();
	void PrepareForRender();
	void SetParams(unsigned int blurFlags, float fadeNear, float fadeFar, float power);
	void SetActive(bool isActive);
	~PS2FSDepthBlur();
	PS2FSDepthBlur();
} __attribute__((aligned(16))); // DWARF size and TSFXManager::Init allocation.

#endif
