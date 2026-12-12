#ifndef PS2_FULLSCREENFEEDBACK_H
#define PS2_FULLSCREENFEEDBACK_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;

class PS2FSFeedback
{
public:
	int m_alphaScale;
	bool m_bActive;
	void Render();
	void SetActive(bool isActive);
	void SetParams(float scale);
	~PS2FSFeedback();
	PS2FSFeedback();
};

#endif
