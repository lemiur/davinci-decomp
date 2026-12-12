#include "ps2_dispmanager.h"
#include "StdMoviePS2.h"
#include <libdma.h>
#include <libdev.h>


unsigned int DisplayManagerClass::sDownloadPalette = 1;

enum { PSMCT16 = 2, PSMCT16S = 10, PSMZ24 = 49, FRAME_FLAGS = 0x1e };

// GS frame addresses use pages of 32 texture blocks.
static inline int SurfaceAddress(PS2Surface* surface)
{
	PS2SimpleCache* cache = *surface->m_ppVRAMMem;
	if (cache)
		return cache->m_address;
	return -1;
}
// flags: -inline deferred
// CreateVideoBuffers expands SetBackToFrontOffsets, defined at line 913.






// UNWRITTEN: void VramControlDisplayHardware::SetFrame(PS2Surface* pSurface)
// {
//   int magh;


























































// }





















bool DisplayManagerClass::InitVideo(bool clearEntireVram) // NONMATCHING: needs sceGsSyncPath timeout corrected in StdMoviePS2.h to include libgraph.h
{























	sceGsResetPath();
	sceDmaReset(1);

	sceDevVif1Reset();

	if (clearEntireVram)
	{

		sceGsResetGraph(0, 1, 2, 0);
	}





	SetVideoRes();

	sDownloadPalette = 1;

	displaySettings.bFullScreenAntiAlias = true;

	frameCount = 0;

	return true;
}

void DisplayManagerClass::CreateVideoBuffers(int backWidth, int backHeight, int backDepth,
	int frontWidth, int frontHeight, int frontDepth, int zDepth)
{









	int trueFrontDepth = frontDepth;
	if (frontDepth == PSMCT16)
	{


		if (zDepth == PSMZ24) trueFrontDepth = PSMCT16S;
	}



	int trueBackDepth = backDepth;
	if (backDepth == PSMCT16)
	{


		if (zDepth == PSMZ24) trueBackDepth = PSMCT16S;
	}










	displayBuffer = &frameBuffers[0];
	drawBuffer = &frameBuffers[1];

	displayBuffer->FrameTexture = PS2Surface::Create("FRONT BUFFER", 0, 0, trueFrontDepth, FRAME_FLAGS, frontWidth, frontHeight, 0, 0, 0, 0, -1, -1);
	drawBuffer->FrameTexture = PS2Surface::Create("BACK BUFFER", 0, 0, trueBackDepth, FRAME_FLAGS, backWidth, backHeight, 0, 0, 0, 0, -1, -1);
	frameZtexture = PS2Surface::Create("DEPTH BUFFER", 0, 0, zDepth, FRAME_FLAGS, backWidth, backHeight, 0, 0, 0, 0, -1, -1);


	drawBuffer->bitDepth = backDepth;
	drawBuffer->frameBuffer = SurfaceAddress(drawBuffer->FrameTexture) >> 5;
	drawBuffer->clearColour = 0x807f0000;
	drawBuffer->clearZ = 0;
	drawBuffer->width = backWidth;
	drawBuffer->height = backHeight;
	drawBuffer->pageWidth = backWidth >> 6;
	drawBuffer->offsetX = 2048 - (backWidth >> 1);
	drawBuffer->offsetY = 2048 - (backHeight >> 1);
	drawBuffer->zBitDepth = zDepth;
	drawBuffer->zBuffer = SurfaceAddress(frameZtexture) >> 5;
	drawBuffer->scissorBRX = backWidth - 1;
	drawBuffer->scissorBRY = backHeight - 1;
	drawBuffer->scissorTLX = 0;
	drawBuffer->scissorTLY = 0;
	drawBuffer->colourWriteMask = 0x7f000000;


	displayBuffer->bitDepth = frontDepth;
	displayBuffer->frameBuffer = SurfaceAddress(displayBuffer->FrameTexture) >> 5;
	displayBuffer->clearColour = 0x807f0000;
	displayBuffer->clearZ = 0;
	displayBuffer->width = frontWidth;
	displayBuffer->height = frontHeight;
	displayBuffer->pageWidth = frontWidth >> 6;
	displayBuffer->offsetX = 2048 - (frontWidth >> 1);
	displayBuffer->offsetY = 2048 - (frontHeight >> 1);
	displayBuffer->zBitDepth = zDepth;
	displayBuffer->zBuffer = SurfaceAddress(frameZtexture) >> 5;
	displayBuffer->scissorBRX = frontWidth - 1;
	displayBuffer->scissorBRY = frontHeight - 1;
	displayBuffer->scissorTLX = 0;
	displayBuffer->scissorTLY = 0;
	displayBuffer->colourWriteMask = 0x7f000000;


	if (backDepth == frontDepth && backWidth == frontWidth && backHeight == frontHeight)
	{
		flipBuffers = true;
	}
	else
		flipBuffers = false;


	SetBackToFrontOffsets(0.5f, 0.5f, 0.5f + backWidth, 0.5f + backHeight, 0, 0, frontWidth, frontHeight);

	m_tickDelta = 0;
	m_lastTicks = 0;
}


// UNWRITTEN: void DisplayManagerClass::SetVideoRes()
// {




















// }






// UNWRITTEN: void DisplayManagerClass::RefreshVideo(unsigned int vsyncActive)
// {
//   int isTimeout;
//   int isTimeout;
//   unsigned int currentTicks;





























































// }





// UNWRITTEN: /* static */ void DisplayManagerClass::ClearFrameBuffer(unsigned int color, ClearEnumType clearType)
// {
//   PS2Surface* pBackBuffer;
//   unsigned int frameMask;
//   unsigned int zWrite;
//   int stripHeight;
//   int num_strips;
//   unsigned int clearColor;
//   unsigned int stripNum;




























































































































// }


// UNWRITTEN: /* static */ void DisplayManagerClass::ClearVram(unsigned int color, unsigned int w, unsigned int h)
// {





































































































// }















// UNWRITTEN: void DisplayManagerClass::CopyFrame()
// {
//   PS2Surface* pBackBuffer;
//   PS2Surface* pFrontBuffer;
//   unsigned int destAddress;
//   unsigned int pageWidth;
//   unsigned int fbWidth;








































































































































































































// }


























































































void DisplayManagerClass::SetBackToFrontOffsets(float srcX0, float srcY0, float srcX1, float srcY1,
	float destX0, float destY0, float destX1, float destY1)
{
	m_backOffsetX0 = (int)(16.0f * srcX0);
	m_backOffsetY0 = (int)(16.0f * srcY0);
	m_backOffsetX1 = (int)(16.0f * srcX1);
	m_backOffsetY1 = (int)(16.0f * srcY1);

	m_frontOffsetX0 = (int)(16.0f * destX0);
	m_frontOffsetY0 = (int)(16.0f * destY0);
	m_frontOffsetX1 = (int)(16.0f * destX1);
	m_frontOffsetY1 = (int)(16.0f * destY1);
}
