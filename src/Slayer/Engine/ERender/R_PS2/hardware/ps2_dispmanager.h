#ifndef PS2_DISPMANAGER_H
#define PS2_DISPMANAGER_H

// StdMoviePS2.h and libgraph.h disagree on sceGsSyncPath's timeout type.
extern "C" void sceGsResetPath();
extern "C" void sceGsResetGraph(short mode, short interlace, short videoMode, short frame);

class PS2Surface;

class VramControlDisplayHardware
{
public:
	unsigned long sMode2;
	unsigned long pMode;
	unsigned long dispFB1;
	unsigned long dispFB2;
	unsigned long display1;
	unsigned long display2;
	unsigned long extWrite;
	unsigned long extBuf;
	unsigned long extData;
	bool bFullScreenAntiAlias;

	void SetFrame(PS2Surface* pSurface);
};

class VramFrameInfo
{
public:
	PS2Surface* FrameTexture;
	unsigned int frameBuffer;
	unsigned int zBuffer;
	unsigned int zBitDepth;
	unsigned int bitDepth;
	unsigned int offsetX;
	unsigned int offsetY;
	unsigned int scissorTLX;
	unsigned int scissorTLY;
	unsigned int scissorBRX;
	unsigned int scissorBRY;
	unsigned int width;
	unsigned int height;
	unsigned int pageWidth;
	unsigned int clearZ;
	unsigned int clearColour;
	unsigned int colourWriteMask;
};

class DisplayManagerClass
{
public:
	int m_backOffsetX0;
	int m_backOffsetY0;
	int m_backOffsetX1;
	int m_backOffsetY1;
	int m_frontOffsetX0;
	int m_frontOffsetY0;
	int m_frontOffsetX1;
	int m_frontOffsetY1;
	unsigned int m_tickDelta;
	unsigned int m_lastTicks;
	VramControlDisplayHardware displaySettings;
	VramFrameInfo frameBuffers[2];
	VramFrameInfo* drawBuffer;
	VramFrameInfo* displayBuffer;
	PS2Surface* frameZtexture;
	bool flipBuffers;
	bool scanlineOffset;
	int downloadAddress[16];
	unsigned int frameCount;
	static unsigned int sDownloadPalette;

	bool InitVideo(bool clearEntireVram);
	void CreateVideoBuffers(int backWidth, int backHeight, int backDepth,
		int frontWidth, int frontHeight, int frontDepth, int zDepth);
	void SetVideoRes();
	void RefreshVideo(unsigned int vsyncActive);
	void CopyFrame();
	void SetBackToFrontOffsets(float srcX0, float srcY0, float srcX1, float srcY1,
		float destX0, float destY0, float destX1, float destY1);
};

extern DisplayManagerClass g_DspManager;

#endif
