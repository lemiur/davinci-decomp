#ifndef PS2_FULLSCREENBLUR_H
#define PS2_FULLSCREENBLUR_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;

class PS2FSBlur
{
public:
	bool m_bActive;
	unsigned int m_red;
	unsigned int m_green;
	unsigned int m_blue;
	unsigned int m_alpha;
	void Render();
	void SetActive(bool isActive);
	void SetParams(float red, float green, float blue, float blendScale);
	~PS2FSBlur();
	PS2FSBlur();
};

#endif
