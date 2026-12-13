#ifndef STDIMAGEFRAMEPROCESSORENTRY_H
#define STDIMAGEFRAMEPROCESSORENTRY_H

#include "StdDynArray.h"
#include "StdImagingPixelData.h"

enum EAlphaType { IMGALPHA_NONE, IMGALPHA_TRANSLUCENCY, IMGALPHA_CUTOFF };

class TImageFrameProcessorEntry
{
public:
	struct TImagePalette
	{
		int m_numColors;
		TImagingPixelData* m_palette;
		TImagePalette(int num);
		~TImagePalette() { if (m_palette) { delete[] m_palette; m_palette = 0; } }
	};

	TArray<unsigned char*> m_32BitMipBuffers;
	TArray<TImagePalette*> m_palettes;
	unsigned char* m_pBumpBuffer;
	int m_Width, m_Height;
	int m_creationWidth, m_creationHeight;
	EAlphaType m_alphaChannelType;
	char m_filename[32];

	TImageFrameProcessorEntry();
	virtual ~TImageFrameProcessorEntry();
	bool ApplyPaletteToImage(unsigned int mipIndex, unsigned int paletteIndex);
	unsigned int GetNumChannels() const;
	unsigned char* GetImage(unsigned int mipLevel) const;
	unsigned char* GetBumpMap() const;
	bool SetImage(unsigned char* pImageData, int width, int height);
	void EraseBumpBuffer();
	void EraseImageBuffer(bool bDeleteAssociatedPalettes);
	void ErasePaletteBuffer();
};

namespace TImageFrameProcessorHelpers
{
	EAlphaType GetBufferAlphaType(const unsigned char* pBuffer, unsigned int bufferSize);
}

#endif
