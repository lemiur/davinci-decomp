#ifndef PS2_FULLSCREENCCTV_H
#define PS2_FULLSCREENCCTV_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;
class TUVOffset
{
public:
	unsigned char m_u, m_v;
};

class PS2FSCCTV
{
public:
	bool m_bActive;
	unsigned int m_noiseScale;
	unsigned int m_barsScale;
	unsigned short* m_pNoiseData;
	PS2Surface* m_pNoiseTexture;
	PS2Surface* m_pBarsTexture;
	float m_barSpeed;
	float m_currentOffset;
	void Render();
	void SetActive(bool isActive);
	void SetTextures(PS2Surface* pNoiseTexture, PS2Surface* pBarsTexture);
	void SetParams(float noiseScale, float barScale, float barSpeed);
	~PS2FSCCTV();
	PS2FSCCTV();
};

#endif
