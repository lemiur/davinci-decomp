#include "PS2_FullScreenWipe.h"
#include "ps2_dispmanager.h"
#include "ps2lib_viewport.h"
#include "StdMoviePS2.h"

PS2Surface* GetFrontBuffer();
































PS2FSWipe::PS2FSWipe()
{
	m_bActive = false;


	m_texX = 0;
	m_texY = 0;
	m_texWidth = 0;
	m_texHeight = 0;


	m_bufferX = 0;
	m_bufferY = 0;
	m_bufferWidth = 0;
	m_bufferHeight = 0;

	m_bufferDeltaX = 0;
	m_bufferDeltaY = 0;

	m_alpha[0] = m_alpha[2] = 128;
	m_alpha[1] = m_alpha[3] = 128;

	SetParams(256, 1);
}



PS2FSWipe::~PS2FSWipe()
{
}



// UNWRITTEN: void PS2FSWipe::SetParams(int direction, float durationSeconds)
// {
//   PS2Surface* pBackBuffer;
//   PS2Surface* pTaperTexture;
//   float scaleX;
//   float scaleY;
//   float timeScale;
//   float deltaPerFrame;












































































































































































// }



void PS2FSWipe::SetActive(bool isActive) // NONMATCHING: needs PS2DisplayManager::m_frontBuffer and PS2Surface::m_desc in StdMoviePS2.h
{
	if (this)
	{
		if (isActive)
		{

			if (!m_bActive)
			{
				SetParams(m_direction, m_time);
			}
		}
		else
		{


			PS2Surface* pBackBuffer = g_display.m_backBuffer.m_pSurface;
			PS2Surface* pFrontBuffer = GetFrontBuffer();


			g_DspManager.SetBackToFrontOffsets(0.5f, 0.5f, 0.5f + (SurfaceWidthField(pBackBuffer) + 1), 0.5f + (SurfaceHeightField(pBackBuffer) + 1), 0, 0, SurfaceWidthField(pFrontBuffer) + 1, SurfaceHeightField(pFrontBuffer) + 1);
		}


		m_bActive = isActive;
	}
}



// UNWRITTEN: void PS2FSWipe::Render()
// {
//   PS2Surface* pBackBuffer;
//   float ticksElapsed;
//   float bufferDeltaX;
//   float bufferDeltaY;
//   float texDeltaX;
//   float texDeltaY;
//   PS2Surface* pTaperTexture;
//   unsigned int destPageWidth;































































































// }
