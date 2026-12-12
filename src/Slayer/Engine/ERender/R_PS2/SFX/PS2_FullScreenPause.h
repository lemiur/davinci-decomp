#ifndef PS2_FULLSCREENPAUSE_H
#define PS2_FULLSCREENPAUSE_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;

class PS2FSPause
{
public:
	bool m_bActive;
	PS2Surface* m_pTexture;
	unsigned int m_alphaVal;
	void Render();
	void SetActive(bool isActive);
	void SetParams(float alphaScale);
	~PS2FSPause();
	PS2FSPause();
};

#endif
