#include "StdImageDataBlockSerializer.h"
#include "stdMemory.h"

#define SET_PIXEL(buffer, index, r, g, b, a) \
	do { \
		(buffer)[(index) + 2] = (r); \
		(buffer)[(index) + 1] = (g); \
		(buffer)[(index)] = (b); \
		(buffer)[(index) + 3] = (a); \
	} while (0)















bool TImage_DataBlockSerializer::ValidateInputAgainstOutputFormat(const TImageFrameProcessorEntry& input, const TImage& outputFormat) const
{
	switch (outputFormat.m_imageType)
	{

	case 1:
	case 2:
	case 5:
		if (input.m_palettes.Length() <= 0)
		{

			return false;
		}
		break;

	case 0:
	case 3:
	case 4:

		if (input.m_palettes.Length() > 0)
		{

			return false;
		}
		break;
	}
	return true;
}






bool TImage_DataBlockSerializer::GetTImageHeaderFromFrameEntry(const TImageFrameProcessorEntry& input, TImage& outHeader)
{

	outHeader.m_imageType = 0;
	if (input.m_palettes.Length() > 0)
	{
		int paletteNum = input.m_palettes[0]->m_numColors;
		for (unsigned int i = 1; i < input.m_palettes.Length(); ++i)
		{
			if (input.m_palettes[i]->m_numColors != paletteNum)
			{

				return false;
			}
		}

		switch (paletteNum)
		{

		case 256: outHeader.m_imageType = 1;
			break;

		case 16:
			if (input.m_palettes.Length() == 4) outHeader.m_imageType = 5;
			else
				outHeader.m_imageType = 2;
			break;

		default:
			return false;
		}
		outHeader.m_numPalettes = input.m_palettes.Length();
	}


	outHeader.m_flags = 0;
	if (input.GetBumpMap())
		outHeader.m_flags |= 1;
	if (input.m_alphaChannelType != IMGALPHA_NONE)
	{
		outHeader.m_flags |= 2;

		if (input.m_alphaChannelType == IMGALPHA_CUTOFF)
			outHeader.m_flags |= 0x20;
		else if (input.m_alphaChannelType == IMGALPHA_TRANSLUCENCY)
			outHeader.m_flags |= 0x10;
	}

	outHeader.m_numFrames = 1;
	outHeader.m_numMipLevels = input.m_32BitMipBuffers.Length();
	outHeader.m_createdWidth = outHeader.m_width = input.m_Width;
	outHeader.m_createdHeight = outHeader.m_height = input.m_Height;
	if (input.m_creationWidth != -1)
	{
		outHeader.m_createdHeight = input.m_creationHeight;
		outHeader.m_createdWidth = input.m_creationWidth;
	}
	outHeader.m_STFormat = 0;

	return true;
}








bool TImage_DataBlockSerializer::ConvertTImagePaletteToByteArray(const TImageFrameProcessorEntry::TImagePalette& palette, unsigned char*& outPalBuf, unsigned int& outPalBufSize)
{

	if (!outPalBuf)
	{
		outPalBufSize = palette.m_numColors * 4;
		outPalBuf = new unsigned char[outPalBufSize];
	}
	MemSet(outPalBuf, 0, outPalBufSize);

	for (int paletteEntryIdx = 0; paletteEntryIdx < palette.m_numColors; ++paletteEntryIdx)
	{
		TImagingPixelData& thisPixel = palette.m_palette[paletteEntryIdx];
		unsigned int palBufIdx = paletteEntryIdx * 4;
		SET_PIXEL(outPalBuf, palBufIdx, thisPixel.red, thisPixel.green, thisPixel.blue, thisPixel.alpha);
	}

	return true;
}









bool TImage_DataBlockSerializer::ConvertByteArrayToTImagePalette(const unsigned char* inpPalBuf, unsigned int numColors, TImageFrameProcessorEntry::TImagePalette*& pPalette)
{
	if (!pPalette)
		pPalette = new TImageFrameProcessorEntry::TImagePalette(numColors);


	if (inpPalBuf)
	{
		for (unsigned int i = 0; i < numColors; ++i)
		{
			TImagingPixelData& thisPixel = pPalette->m_palette[i];


			thisPixel.Set(inpPalBuf[i * 4 + 2], inpPalBuf[i * 4 + 1], inpPalBuf[i * 4], inpPalBuf[i * 4 + 3]);



		}
	}
	else
	{

		for (unsigned int i = 0; i < numColors; ++i)
		{
			TImagingPixelData& thisPixel = pPalette->m_palette[i];
			thisPixel.Set(0, 0, 0, 255);
		}
	}
	return true;
}





bool TImage_DataBlockSerializer::Flatten4ChannelsTo8Bpp(const unsigned char* inpBuffer, unsigned int width, unsigned int height, unsigned char*& pOutBuffer)
{
	pOutBuffer = new unsigned char[width * height];


	unsigned int k = 0;
	for (unsigned int i = 0; i < height; ++i)
	{
		for (unsigned int j = 0; j < width; ++j)
		{

			pOutBuffer[k++] = inpBuffer[(j + i * width) * 4 + 2];
		}
	}
	return true;
}





bool TImage_DataBlockSerializer::Flatten4ChannelsTo4Bpp(const unsigned char* inpBuffer, unsigned int width, unsigned int height, unsigned char*& pOutBuffer)
{

	pOutBuffer = new unsigned char[width * height / 2];
	unsigned int inpBufferSize = width * height * 4;

	unsigned int k = 0;
	for (unsigned int i = 0; i < inpBufferSize; i += 8)
	{




		pOutBuffer[k++] = (inpBuffer[i + 6] << 4) | inpBuffer[i + 2];
	}
	return true;
}






bool TImage_DataBlockSerializer::ConvertToPixFormat_FromNativeStream(unsigned int targetFormat, const unsigned char* inpBuffer, unsigned int inpBufferSize, unsigned char*& pOutBuffer)
{
	if (!pOutBuffer)
		pOutBuffer = new unsigned char[inpBufferSize];

	unsigned int k = 0;
	for (unsigned int buffIdx = 0; buffIdx < inpBufferSize; buffIdx += 4)
	{
		switch (targetFormat)
		{

		case 2:

			MemCpy(pOutBuffer, inpBuffer, inpBufferSize);
			return true;













		case 1:
			pOutBuffer[k++] = inpBuffer[buffIdx + 2];
			pOutBuffer[k++] = inpBuffer[buffIdx + 1];
			pOutBuffer[k++] = inpBuffer[buffIdx];
			pOutBuffer[k++] = inpBuffer[buffIdx + 3];


			break;





		case 0:
			pOutBuffer[k++] = inpBuffer[buffIdx + 3];
			pOutBuffer[k++] = inpBuffer[buffIdx + 2];
			pOutBuffer[k++] = inpBuffer[buffIdx + 1];
			pOutBuffer[k++] = inpBuffer[buffIdx];
			break;


		}
	}
	return true;
}





bool TImage_DataBlockSerializer::Expand8BppChannelTo4Channels(const unsigned char* inpBuffer, unsigned int inpBufferSize, unsigned char*& pOutBuffer)
{
	if (!pOutBuffer)
		pOutBuffer = new unsigned char[inpBufferSize * 4];

	unsigned int k = 0;
	for (unsigned int i = 0; i < inpBufferSize; ++i)
	{
		unsigned int buffIndex = i * 4;
		SET_PIXEL(pOutBuffer, buffIndex, inpBuffer[k], inpBuffer[k], inpBuffer[k], inpBuffer[k]);
		++k;
	}
	return true;
}





bool TImage_DataBlockSerializer::Expand4BppChannelTo4Channels(const unsigned char* inpBuffer, unsigned int inpBufferSize, unsigned char*& pOutBuffer)
{
	if (!pOutBuffer)
		pOutBuffer = new unsigned char[inpBufferSize * 8];

	unsigned int k = 0;
	for (unsigned int i = 0; i < inpBufferSize; ++i)
	{
		unsigned int buffIndex1 = k * 4;
		unsigned int buffIndex2 = (k + 1) * 4;


		unsigned char pix2 = inpBuffer[i] >> 4, pix1 = inpBuffer[i] & 15;
		SET_PIXEL(pOutBuffer, buffIndex1, pix1, pix1, pix1, pix1);
		SET_PIXEL(pOutBuffer, buffIndex2, pix2, pix2, pix2, pix2);
		k += 2;
	}
	return true;
}







bool TImage_DataBlockSerializer::ConvertToNativeStream_FromPixFormat(unsigned int srcFormat, const unsigned char* inpBuffer, unsigned int inpBufferSize, unsigned char*& pOutBuffer)
{
	if (!pOutBuffer)
		pOutBuffer = new unsigned char[inpBufferSize];

	unsigned char R, G, B, A;
	for (unsigned int buffIndex = 0; buffIndex < inpBufferSize; buffIndex += 4)
	{
		switch (srcFormat)
		{

		case 2:

			MemCpy(pOutBuffer, inpBuffer, inpBufferSize);
			return true;













		case 1:
			R = inpBuffer[buffIndex];
			G = inpBuffer[buffIndex + 1];
			B = inpBuffer[buffIndex + 2];
			A = inpBuffer[buffIndex + 3];


			break;





		case 0:
			A = inpBuffer[buffIndex];
			R = inpBuffer[buffIndex + 1];
			G = inpBuffer[buffIndex + 2];
			B = inpBuffer[buffIndex + 3];
			break;
		}


		SET_PIXEL(pOutBuffer, buffIndex, R, G, B, A); // QUIRK: Unknown formats reach the store without initializing the channels.
	}
	return true;
}
