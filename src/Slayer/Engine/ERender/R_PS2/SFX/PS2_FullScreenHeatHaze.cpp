// flags: -inline deferred
// The constructor expands SetParams below.
#include "PS2_FullScreenHeatHaze.h"
#include "ps2_dmahelper.h"
#include "PS2_FullScreenFX.h"
#include "StdMoviePS2.h"






























PS2FSHaze::PS2FSHaze()
{
	m_bActive = true;
	m_currentTicks = 0;

	m_amplitudeX = 1;
	m_amplitudeY = 1;
	m_sTickScale = 0;

	m_sCurrentTicks = 0;
	m_sVelocityX = m_sVelocityY = 0;




	m_tickScale = 0.0000002f;




	SetParams(1, 1.4f, 0.7855f, 3.14159265f / 16, 3.14159265f / 6, 3.14159265f / 8); // the displacement folds to 8192: 32767 * d / pi truncates to 8192 only for d in [0.78542, 0.78552), so not pi / 4 (8191); 0.7855 is the short decimal there
}



PS2FSHaze::~PS2FSHaze()
{
}



void PS2FSHaze::SetParams(float amplitudeX, float amplitudeY, float displacement, float frameVelocity, float velocityX, float velocityY)
{
	if (this)
	{



		m_amplitudeX = amplitudeX;
		m_amplitudeY = amplitudeY;
		float radiansPerFrame = frameVelocity;
		if (radiansPerFrame > 3.14159265f) radiansPerFrame = 3.14159265f;
		else if (radiansPerFrame < -3.14159265f) radiansPerFrame = -3.14159265f;



		m_sTickScale = (short)(32767 * ((1.0f / 3.14159265f) * radiansPerFrame));
		m_sVelocityX = (short)(32767 * ((1.0f / 3.14159265f) * velocityX));
		m_sVelocityY = (short)(32767 * ((1.0f / 3.14159265f) * velocityY));
		m_displacement = (short)(32767 * ((1.0f / 3.14159265f) * displacement));
	}
}



void PS2FSHaze::SetActive(bool)
{
	if (this)
	{
		m_bActive = true; // QUIRK: this setter ignores its argument and always enables the effect.
	}
}







void PS2FSHaze::PrepareForRender()
{
	if (this && m_bActive)
	{
		cmnFSFX.dmaMake.Begin(52, "Hayes1");


		cmnFSFX.ClearBuffer(g_display.m_backBuffer.m_pSurface, 0xffffff, 0, 0, 0, 0);

		cmnFSFX.dmaMake.End();
	}
}



// UNWRITTEN: void PS2FSHaze::Render()
// {
//   PS2Surface* pBackBuffer;
//   PS2Surface* pWobbleBuffer1;
//   PS2Surface* pWobbleBuffer2;
//   int numColumns;
//   int numRows;
//   unsigned int destPageWidth;
//   TGifDesc dummyGifTag;
//   VUProgramPassBatch hazeShader;
//   signed char @17093;
























































































































































// }
