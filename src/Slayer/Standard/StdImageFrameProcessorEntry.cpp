#include "StdImageFrameProcessorEntry.h"
#include "stdMemory.h"
// flags: -inline deferred,auto,level=8,bottomup
// Both buffer cleanup calls expand their later definitions.




















TImageFrameProcessorEntry::TImagePalette::TImagePalette(int num)
	: m_numColors(num), m_palette(new TImagingPixelData[num])


{
	MemSet(m_palette, 0, sizeof(TImagingPixelData) * num);
}


















































TImageFrameProcessorEntry::TImageFrameProcessorEntry()
	: m_pBumpBuffer(0),
	  m_Width(-1),
	  m_Height(-1),
	  m_creationWidth(-1),
	  m_creationHeight(-1),
	  m_alphaChannelType(IMGALPHA_NONE)

{
	m_32BitMipBuffers.SetAllocLength(4);
	m_palettes.SetAllocLength(2);
	MemSet(m_filename, 0, sizeof(m_filename));
}




TImageFrameProcessorEntry::~TImageFrameProcessorEntry()
{
	EraseBumpBuffer();
	EraseImageBuffer(true);
}
















static inline bool ApplyPalette(int width, int height, unsigned char* image, TImageFrameProcessorEntry::TImagePalette* palette)
{
	for (int y = 0; y < height; ++y)
	{
		for (int x = 0; x < width; ++x)
		{
			unsigned char* pixel = image + (x + y * width) * 4;
			unsigned char index = pixel[2];
			pixel[2] = palette->m_palette[index].red;
			pixel[1] = palette->m_palette[index].green;
			pixel[0] = palette->m_palette[index].blue;
			pixel[3] = palette->m_palette[index].alpha;
		}
	}
	return true;
}


















bool TImageFrameProcessorEntry::ApplyPaletteToImage(unsigned int mipIndex, unsigned int paletteIndex) // NONMATCHING: palette index shift fills a delay slot and changes the pixel loop registers
{
	if (paletteIndex >= m_palettes.Length()) // QUIRK: Both out-of-range checks return success.
		return true;
	if (mipIndex >= m_32BitMipBuffers.Length())
		return true;

	unsigned char* pImageBuffer = m_32BitMipBuffers[mipIndex];
	TImagePalette* pPaletteBuffer = m_palettes[paletteIndex];
	return ApplyPalette(m_Width >> mipIndex, m_Height >> mipIndex, pImageBuffer, pPaletteBuffer);
}
























unsigned int TImageFrameProcessorEntry::GetNumChannels() const
{
	return m_palettes.Length() > 0 ? 1 : 4;
}







unsigned char* TImageFrameProcessorEntry::GetImage(unsigned int mipLevel) const
{
	return mipLevel < m_32BitMipBuffers.Length() ? m_32BitMipBuffers[mipLevel] : 0;

}









unsigned char* TImageFrameProcessorEntry::GetBumpMap() const { return m_pBumpBuffer; }






bool TImageFrameProcessorEntry::SetImage(unsigned char* pImageData, int width, int height)
{
	if (m_32BitMipBuffers.Length() > 0)
	{

		return false;
	}
	if (m_pBumpBuffer)
	{
		if (m_Width != width || m_Height != height)
		{

			return false;
		}
	}
	m_32BitMipBuffers.Add(pImageData);
	m_Width = width;
	m_Height = height;
	return true;
}








































































void TImageFrameProcessorEntry::EraseBumpBuffer()
{
	if (m_pBumpBuffer)
	{
		delete[] m_pBumpBuffer;
		m_pBumpBuffer = 0;

		if (!m_32BitMipBuffers.Length())
			m_Height = m_Width = -1;
	}
}






void TImageFrameProcessorEntry::EraseImageBuffer(bool bDeleteAssociatedPalettes)
{
	if (m_32BitMipBuffers.Length())
	{
		for (unsigned int i = 0; i < m_32BitMipBuffers.Length(); ++i)
			delete[] m_32BitMipBuffers[i];
		m_32BitMipBuffers.Clear();


		if (bDeleteAssociatedPalettes)
			ErasePaletteBuffer();

		m_alphaChannelType = IMGALPHA_NONE;
		if (!m_pBumpBuffer)
			m_Height = m_Width = -1;
	}
}




void TImageFrameProcessorEntry::ErasePaletteBuffer()
{
	if (m_palettes.Length())
	{
		for (unsigned int i = 0; i < m_palettes.Length(); ++i)
			delete m_palettes[i];
		m_palettes.Clear();
	}
}



























































































































































































































































































































































































































































































EAlphaType TImageFrameProcessorHelpers::GetBufferAlphaType(const unsigned char* pBuffer, unsigned int bufferSize)
{
	EAlphaType retVal = IMGALPHA_NONE;
	for (unsigned int i = 0; i < bufferSize; i += 4)
	{

		if (pBuffer[i + 3] != 255)
		{
			if (pBuffer[i + 3] == 0)
				retVal = IMGALPHA_CUTOFF;
			else
				return IMGALPHA_TRANSLUCENCY;
		}
	}
	return retVal;
}
