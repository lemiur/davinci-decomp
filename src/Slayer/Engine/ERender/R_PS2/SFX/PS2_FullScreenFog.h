#ifndef PS2_FULLSCREENFOG_H
#define PS2_FULLSCREENFOG_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;

class PS2FSFog
{
public:
	PS2Clut* m_pPalette;
	qwd128* m_pPaletteHeap;
	qwd128* m_pPaletteData[2];
	int m_paletteIndex;
	bool m_bUpdatePalette;
	bool m_bIncludeFarthest;
	PS2Surface* m_pTexture;
	bool m_bActive;
	bool m_bGeneratePalette;
	float m_redTint;
	float m_greenTint;
	float m_blueTint;
	float m_nearDistance;
	float m_farDistance;
	float m_tmpNearDistance;
	float m_tmpFarDistance;
	float m_fogDensity;
	static void BackUpAlpha(const PS2Surface* pSrcBuffer, const PS2Surface* pDestBuffer);
	void PrepareForRender();
	void Render();
	void SetActive(bool isActive);
	void SetParams(float nearDistance, float farDistance, float red, float green, float blue, float fogDensity, bool bIncludeFarthest, PS2Surface* pTexture);
	~PS2FSFog();
	PS2FSFog();
};

#endif
