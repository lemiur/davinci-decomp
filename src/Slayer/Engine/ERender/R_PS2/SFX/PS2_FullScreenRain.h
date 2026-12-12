#ifndef PS2_FULLSCREENRAIN_H
#define PS2_FULLSCREENRAIN_H

#include "ps2_vu0.h"
#include "StdMathVector.h"

class PS2Clut;
class PS2Surface;

class PS2FSRain
{
public:
	bool m_bActive;
	PS2Surface* m_pRainTexture1;
	PS2Surface* m_pRainTexture2;
	PS2Surface* m_pClutTexture;
	PS2Clut* m_pPalette;
	qwd128* m_pPaletteHeap;
	TVector m_windDir;
	float m_windSpeed;
	float m_density;
	void Render();
	void SetParams(float fogDensity);
	void SetActive(bool isActive);
	~PS2FSRain();
	PS2FSRain();
};

#endif
