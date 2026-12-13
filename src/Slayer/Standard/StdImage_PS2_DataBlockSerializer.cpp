#include "StdImageDataBlockSerializer.h"
#include "stdMemory.h"

typedef TImage_PS2_DataBlockSerializer TSerializer;
typedef TImageFrameProcessorEntry::TImagePalette TImagePalette;

static inline unsigned int Align16(unsigned int size)
{
	return (size + 15) & ~15;
}

static inline void WriteMipMaps(const TArray<TSerializer::TPS2MipData*>& mipMaps, unsigned char* dest)
{
	for (unsigned int i = 0; i < mipMaps.Length(); ++i)
	{
		MemCpy(dest, mipMaps[i]->m_data, mipMaps[i]->m_size);
		dest += Align16(mipMaps[i]->m_size);
	}
}

static inline void ReadMipMaps(const TImage& image, unsigned int frame, TImageFrameProcessorEntry& output)
{
	TArray<TSerializer::TPS2MipData*> mipMaps;
	TSerializer::GetNativeMipMapArray(image, frame, mipMaps);
	for (unsigned int i = 0; i < mipMaps.Length(); ++i)
		output.m_32BitMipBuffers.Add(mipMaps[i]->m_data);
	ClearAndDelete(mipMaps);
}








bool TImage_PS2_DataBlockSerializer::FrameToDataBlock(const TImageFrameProcessorEntry& input, TImage& outputFormat, unsigned char*& outSerializedBuffer, unsigned char*& outSizeTable, unsigned int& outSerializedBufferSize, unsigned int& outSerializedSizeTableSize) // NONMATCHING: size table calculation reuses the mip count and reloads the palette count
{

	outSerializedSizeTableSize = outSerializedBufferSize = 0;
	outSizeTable = outSerializedBuffer = 0;

	if (!ValidateInputAgainstOutputFormat(input, outputFormat))
		return false;


	TImage outputHeader;
	if (!GetTImageHeaderFromFrameEntry(input, outputHeader))
		return false;
	outputHeader.m_imageType = outputFormat.m_imageType;

	TArray<TPS2MipData*> mipMaps;
	GetPS2MipMapArray(input, mipMaps);
	unsigned int mipmapSwizzleFlag = 0;
	for (unsigned int i = 0; i < mipMaps.Length(); ++i)
	{
		if (mipMaps[i]->m_bIsSwizzled)
		{
			mipmapSwizzleFlag |= 1 << i;
		}
	}
	if (mipmapSwizzleFlag)
	{
		outputHeader.m_flags |= 4;
		outputFormat.m_flags = outputHeader.m_flags;
		outputFormat.m_PS2MipMapSwizzleFlag = outputHeader.m_PS2MipMapSwizzleFlag = mipmapSwizzleFlag;
	}






	unsigned int totalPalSize = outputHeader.m_numPalettes * 1024;
	unsigned int totalMipSize = 0;
	for (unsigned int i = 0; i < outputHeader.m_numMipLevels; ++i)
		totalMipSize += Align16(mipMaps[i]->m_size);




	outSerializedSizeTableSize = (outputHeader.m_numPalettes + outputHeader.m_numMipLevels + 4) * sizeof(unsigned int);
	outSerializedSizeTableSize = Align16(outSerializedSizeTableSize);
	outSizeTable = new unsigned char[outSerializedSizeTableSize];
	MemSet(outSizeTable, 0, outSerializedSizeTableSize);



	outSerializedBufferSize = totalMipSize + (totalPalSize + 16);
	outSerializedBuffer = new unsigned char[outSerializedBufferSize];
	MemSet(outSerializedBuffer, 0, outSerializedBufferSize);



	unsigned int* pHeaderPtr = (unsigned int*)outSizeTable;


	*pHeaderPtr++ = outSerializedBufferSize;


	unsigned int offsetValue = 16;
	*pHeaderPtr++ = offsetValue;
	for (unsigned int i = 0; i < outputHeader.m_numPalettes; ++i)
	{
		offsetValue += 1024;
		*pHeaderPtr++ = offsetValue;
	}
	for (unsigned int i = 0; i < outputHeader.m_numMipLevels; ++i)
	{
		offsetValue += Align16(mipMaps[i]->m_size);
		*pHeaderPtr++ = offsetValue;
	}




	*(unsigned int*)outSerializedBuffer = 0x524942;



	if (outputHeader.IsPalettized())
	{
		unsigned char* pDataSectionPtr = outSerializedBuffer + 16;
		SerializePalette(input, outputHeader.m_numPalettes, pDataSectionPtr, 1024);
	}


	unsigned char* pDataSectionPtr = outSerializedBuffer + (16 + totalPalSize);
	WriteMipMaps(mipMaps, pDataSectionPtr);

	for (unsigned int i = 0; i < mipMaps.Length(); ++i)
		delete[] mipMaps[i]->m_data;
	ClearAndDelete(mipMaps);
	return true;
}







bool TImage_PS2_DataBlockSerializer::DataBlockToFrame(const TImage& inpImg, int frameIndex, TImageFrameProcessorEntry& output)
{
	if (m_format != inpImg.m_STFormat)
	{

		return false;
	}


	output.EraseBumpBuffer();
	output.EraseImageBuffer(true);


	output.m_alphaChannelType = (inpImg.m_flags & 0x20) ? IMGALPHA_CUTOFF : (inpImg.m_flags & 0x10) ? IMGALPHA_TRANSLUCENCY : IMGALPHA_NONE;
	output.m_Width = inpImg.m_width;
	output.m_Height = inpImg.m_height;


	SerializePalette(inpImg, frameIndex, output);


	ReadMipMaps(inpImg, frameIndex, output);

	return true;
}












static inline void ConvertToPS2(const unsigned char* input, unsigned int size, unsigned char*& output)
{
	if (TSerializer::ConvertToPixFormat_FromNativeStream(1, input, size, output))
	{
		for (unsigned int i = 0; i < size; i += 4)
			output[i + 3] = (output[i + 3] + 1U) >> 1;
	}
}

static inline void ConvertFromPS2(const unsigned char* input, unsigned int size, unsigned char*& output)
{
	if (TSerializer::ConvertToNativeStream_FromPixFormat(1, input, size, output))
	{
		for (unsigned int i = 0; i < size; i += 4)
		{
			int alpha = output[i + 3] * 2 - 1;
			output[i + 3] = alpha < 0 ? 0 : alpha;
		}
	}
}































































static inline unsigned char SwizzleIndex(unsigned int index)
{
	return (index & 0xe7) | ((index & 8) << 1) | ((index & 16) >> 1);
}

static inline void SwizzleCLUT(const unsigned char* input, unsigned int numColors, unsigned char*& output)
{
	output = new unsigned char[1024];
	MemSet(output, 255, 1024);
	for (unsigned int i = 0; i < numColors; ++i)
	{
		unsigned int index = SwizzleIndex(i);
		for (unsigned int j = 0; j < 4; ++j)
			output[index * 4 + j] = input[i * 4 + j];
	}
}

























bool TImage_PS2_DataBlockSerializer::UnSwizzleCLUT(const unsigned char* pSwizzledOutputStream, unsigned int, unsigned char*& pOutPS2FormatPalette)
{
	if (!pOutPS2FormatPalette)
	{
		pOutPS2FormatPalette = new unsigned char[1024];
		MemSet(pOutPS2FormatPalette, 255, 1024);
	}

	unsigned char lookBackTbl[256];

	for (unsigned int i = 0; i < 256; ++i)
	{

		lookBackTbl[SwizzleIndex(i)] = i;
	}

	for (unsigned int palEntry = 0; palEntry < 256; ++palEntry)
	{
		unsigned int unswizzledIndex = lookBackTbl[palEntry];
		for (unsigned int j = 0; j < 4; ++j)
			pOutPS2FormatPalette[unswizzledIndex * 4 + j] = pSwizzledOutputStream[palEntry * 4 + j];
	}

	return true;
}




bool TImage_PS2_DataBlockSerializer::GetPS2MipMapArray(const TImageFrameProcessorEntry& input, TArray<TImage_PS2_DataBlockSerializer::TPS2MipData*>& mipMapData)
{
	unsigned int numMipChannels = input.GetNumChannels();
	for (unsigned int i = 0; i < input.m_32BitMipBuffers.Length(); ++i)
	{
		TPS2MipData* pThisMip = new TPS2MipData;


		unsigned int nBytes = numMipChannels * ((input.m_Width >> i) * (input.m_Height >> i));
		pThisMip->m_size = nBytes;

		if (input.m_palettes.Length() > 0)
		{
			unsigned short bitDepth = input.m_palettes[0]->m_numColors == 256 ? 8 : 4;
			unsigned int outSize = (input.m_Width >> i) * (input.m_Height >> i);
			if (bitDepth == 8)
				Flatten4ChannelsTo8Bpp(input.GetImage(i), input.m_Width >> i, input.m_Height >> i, pThisMip->m_data);
			else
			{
				Flatten4ChannelsTo4Bpp(input.GetImage(i), input.m_Width >> i, input.m_Height >> i, pThisMip->m_data);
				outSize /= 2;
			}











			pThisMip->m_size = outSize;
		}

		else
		{

			ConvertToPS2(input.GetImage(i), nBytes, pThisMip->m_data);
		}
		mipMapData.Add(pThisMip);
	}
	return true;
}



bool TImage_PS2_DataBlockSerializer::GetNativeMipMapArray(const TImage& input, unsigned int frameIdx, TArray<TImage_PS2_DataBlockSerializer::TPS2MipData*>& mipMapData)
{
	for (unsigned int i = 0; i < input.m_numMipLevels; ++i)
	{
		TPS2MipData* pThisData = new TPS2MipData;
		pThisData->m_size = (input.m_width >> i) * (input.m_height >> i) * 4;
		bool bDeallocateSrcData = false;

		if (input.IsPalettized())
		{
			unsigned char* pSrcData = 0;
			unsigned short bitDepth = input.m_imageType == 1 ? 8 : 4;
			if (input.IsSwizzled(i))
			{

				input.GetImageBuf(frameIdx, i); // QUIRK: The swizzled path discards the returned buffer.
				bDeallocateSrcData = true; }
			else
				pSrcData = input.GetImageBuf(frameIdx, i);

			if (bitDepth == 8)
				Expand8BppChannelTo4Channels(pSrcData, input.GetImageBufSize(frameIdx, i), pThisData->m_data);
			else
				Expand4BppChannelTo4Channels(pSrcData, input.GetImageBufSize(frameIdx, i), pThisData->m_data);

			if (bDeallocateSrcData)
				delete[] pSrcData;
		}
		else
		{

			ConvertFromPS2(input.GetImageBuf(frameIdx, i), pThisData->m_size, pThisData->m_data);
		}
		mipMapData.Add(pThisData);
	}
	return true;
}






bool TImage_PS2_DataBlockSerializer::SerializePalette(const TImageFrameProcessorEntry& input, unsigned int numPalettes, unsigned char*& pDataSectionPtr, unsigned int paletteSize) const
{
	for (unsigned int i = 0; i < numPalettes; ++i)
	{
		unsigned int thisPaletteSize = paletteSize;
		unsigned char* pBytePalette = new unsigned char[thisPaletteSize];
		MemSet(pBytePalette, 255, thisPaletteSize);
		ConvertTImagePaletteToByteArray(*input.m_palettes[i], pBytePalette, thisPaletteSize);


		unsigned char* pPS2Palette = 0;


		ConvertToPS2(pBytePalette, thisPaletteSize, pPS2Palette);


		unsigned char* pSwizzledPS2Palette = 0;
		SwizzleCLUT(pPS2Palette, input.m_palettes[i]->m_numColors, pSwizzledPS2Palette);

		MemCpy(pDataSectionPtr, pSwizzledPS2Palette, paletteSize);
		delete[] pBytePalette;
		delete[] pPS2Palette;
		delete[] pSwizzledPS2Palette;

		pDataSectionPtr += Align16(paletteSize);
	}
	return true;
}






bool TImage_PS2_DataBlockSerializer::SerializePalette(const TImage& inpImg, int frameIndex, TImageFrameProcessorEntry& output) const
{
	for (unsigned int i = 0; i < inpImg.m_numPalettes; ++i)
	{
		unsigned char* pPaletteBuffer = inpImg.GetPaletteBuf(frameIndex, i);
		unsigned int numColors = inpImg.m_imageType == 1 ? 256 : 16;


		unsigned char* pPS2Palette = 0;
		UnSwizzleCLUT(pPaletteBuffer, numColors, pPS2Palette);


		unsigned char* pNativeBuffer = 0;
		ConvertFromPS2(pPS2Palette, inpImg.GetPaletteBufSize(frameIndex, i), pNativeBuffer);


		TImagePalette* pPalette = 0;
		ConvertByteArrayToTImagePalette(pNativeBuffer, numColors, pPalette);

		output.m_palettes.Add(pPalette);

		delete[] pNativeBuffer;
		delete[] pPS2Palette;
	}
	return true;
}
