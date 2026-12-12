#ifndef PS2_FULLSCREENHEATHAZE_H
#define PS2_FULLSCREENHEATHAZE_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;

class PS2FSHaze
{
public:
	float m_amplitudeX;
	float m_amplitudeY;
	float m_tickScale;
	float m_currentTicks;
	bool m_bActive;
	short m_sTickScale;
	short m_sCurrentTicks;
	short m_sVelocityX;
	short m_sVelocityY;
	short m_displacement;
	void Render();
	void PrepareForRender();
	void SetActive(bool);
	void SetParams(float amplitudeX, float amplitudeY, float displacement, float frameVelocity, float velocityX, float velocityY);
	~PS2FSHaze();
	PS2FSHaze();
};

#endif
