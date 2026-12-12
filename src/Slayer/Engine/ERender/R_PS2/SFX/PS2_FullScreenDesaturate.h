#ifndef PS2_FULLSCREENDESATURATE_H
#define PS2_FULLSCREENDESATURATE_H

#include "ps2_vu0.h"
#include "StdColor.h"

class PS2Clut;
class PS2Surface;

class PS2FSDesaturate
{
public:
	PS2Clut* m_pPalette;
	qwd128* m_pPaletteHeap;
	qwd128* m_pPaletteData[2];
	int m_paletteIndex;
	bool m_bUpdatePalette;
	PS2Clut* m_pPalette3;
	qwd128* m_pPaletteHeap3;
	qwd128* m_pPaletteData3[2];
	bool m_bActive;
	TRGBA m_loTint;
	float m_loCutOff;
	TRGBA m_hiTint;
	float m_hiCutOff;
	unsigned int m_cutOffType;
	void Blend(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface);
	void Render();
	void PrepareForRender();
	void SetParams(unsigned int cutOffType, float hiCutOff, const TRGBA& hiTint, float loCutOff, const TRGBA& loTint);
	void SetActive(bool isActive);
	~PS2FSDesaturate();
	PS2FSDesaturate();
} __attribute__((aligned(16))); // DWARF size and TSFXManager::Init allocation.

#endif
