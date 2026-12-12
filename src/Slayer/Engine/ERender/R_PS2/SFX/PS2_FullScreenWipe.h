#ifndef PS2_FULLSCREENWIPE_H
#define PS2_FULLSCREENWIPE_H

#include "ps2_vu0.h"

class PS2Clut;
class PS2Surface;

class PS2FSWipe
{
public:
	float m_timeLeft;
	float m_time;
	float m_timeScale;
	int m_direction;
	float m_totalDeltaX;
	float m_totalDeltaY;
	float m_absDeltaX;
	float m_absDeltaY;
	float m_texDeltaX;
	float m_texDeltaY;
	float m_texX;
	float m_texY;
	float m_texWidth;
	float m_texHeight;
	float m_bufferDeltaX;
	float m_bufferDeltaY;
	float m_bufferX;
	float m_bufferY;
	float m_bufferWidth;
	float m_bufferHeight;
	float m_gubbinsX;
	float m_gubbinsY;
	float m_srcX0;
	float m_srcY0;
	float m_srcOffsetX;
	float m_srcOffsetY;
	float m_destX0;
	float m_destY0;
	float m_destOffsetX;
	float m_destOffsetY;
	float m_errSrcX0;
	float m_errSrcX1;
	float m_errSrcY0;
	float m_errSrcY1;
	float m_errDestX0;
	float m_errDestX1;
	float m_errDestY0;
	float m_errDestY1;
	bool m_bActive;
	unsigned char m_alpha[4];
	void Render();
	void SetActive(bool isActive);
	void SetParams(int direction, float durationSeconds);
	~PS2FSWipe();
	PS2FSWipe();
};

#endif
