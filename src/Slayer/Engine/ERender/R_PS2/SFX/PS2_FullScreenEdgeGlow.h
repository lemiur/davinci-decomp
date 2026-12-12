#ifndef PS2_FULLSCREENEDGEGLOW_H
#define PS2_FULLSCREENEDGEGLOW_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;
class TMaterialDescriptor;

class PS2FSEdgeGlow
{
public:
	int m_red;
	int m_green;
	int m_blue;
	bool m_bActive;
	PS2Surface* m_pFXBuffer0;
	PS2Surface* m_pFXBuffer1;
	TMaterialDescriptor* m_pDescriptor;
	void Render();
	void PreProcess();
	void SetActive(bool isActive);
	void SetParams(float red, float green, float blue);
	~PS2FSEdgeGlow();
	PS2FSEdgeGlow();
};

#endif
