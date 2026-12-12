#ifndef PS2_FULLSCREENFADE_H
#define PS2_FULLSCREENFADE_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;

class PS2FSFade
{
public:
	float m_timeLeft;
	float m_time;
	float m_timeScale;
	int m_alpha;
	PS2Surface* m_pFXBuffer;
	bool m_bActive;
	void Render();
	void SetActive(bool isActive);
	void SetParams(float timeSeconds);
	~PS2FSFade();
	PS2FSFade();
};

#endif
