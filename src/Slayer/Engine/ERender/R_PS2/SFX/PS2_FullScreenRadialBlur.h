#ifndef PS2_FULLSCREENRADIALBLUR_H
#define PS2_FULLSCREENRADIALBLUR_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;

class PS2FSRadialBlur
{
public:
	int m_accumulatedAlpha;
	int m_lastAlphaScale;
	int m_alphaScale;
	float m_zoomx;
	float m_zoomy;
	bool m_bActive;
	PS2Surface* m_pFXBuffer;
	PS2Surface* m_pBlurTexture;
	void Render();
	void SetTexture(PS2Surface* pBlurTexture);
	void SetActive(bool isActive);
	void SetParams(float zoomx, float zoomy);
	~PS2FSRadialBlur();
	PS2FSRadialBlur();
};

#endif
