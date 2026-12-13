#ifndef STDIMAGEDATABLOCKSERIALIZER_H
#define STDIMAGEDATABLOCKSERIALIZER_H

#include "StdImageFrameProcessorEntry.h"
#include "StdSTImage.h"

class TImage_DataBlockSerializer
{
public:
	TImage::EImageFormat m_format;
	TImage_DataBlockSerializer(TImage::EImageFormat format) : m_format(format) {}



















	virtual ~TImage_DataBlockSerializer()
	{
	}
	virtual bool FrameToDataBlock(const TImageFrameProcessorEntry& input, TImage& outputFormat, unsigned char*& outSerializedBuffer, unsigned char*& outSizeTable, unsigned int& outSerializedBufferSize, unsigned int& outSerializedSizeTableSize) = 0;
	virtual bool DataBlockToFrame(const TImage& inpImg, int frameIndex, TImageFrameProcessorEntry& output) = 0;

	bool ValidateInputAgainstOutputFormat(const TImageFrameProcessorEntry& input, const TImage& outputFormat) const;
	static bool GetTImageHeaderFromFrameEntry(const TImageFrameProcessorEntry& input, TImage& outHeader);
	static bool ConvertTImagePaletteToByteArray(const TImageFrameProcessorEntry::TImagePalette& palette, unsigned char*& outPalBuf, unsigned int& outPalBufSize);
	static bool ConvertByteArrayToTImagePalette(const unsigned char* inpPalBuf, unsigned int numColors, TImageFrameProcessorEntry::TImagePalette*& pPalette);
	static bool Flatten4ChannelsTo8Bpp(const unsigned char* inpBuffer, unsigned int width, unsigned int height, unsigned char*& pOutBuffer);
	static bool Flatten4ChannelsTo4Bpp(const unsigned char* inpBuffer, unsigned int width, unsigned int height, unsigned char*& pOutBuffer);
	static bool ConvertToPixFormat_FromNativeStream(unsigned int targetFormat, const unsigned char* inpBuffer, unsigned int inpBufferSize, unsigned char*& pOutBuffer);
	static bool Expand8BppChannelTo4Channels(const unsigned char* inpBuffer, unsigned int inpBufferSize, unsigned char*& pOutBuffer);
	static bool Expand4BppChannelTo4Channels(const unsigned char* inpBuffer, unsigned int inpBufferSize, unsigned char*& pOutBuffer);
	static bool ConvertToNativeStream_FromPixFormat(unsigned int srcFormat, const unsigned char* inpBuffer, unsigned int inpBufferSize, unsigned char*& pOutBuffer);
};































































































































class TImage_PS2_DataBlockSerializer : public TImage_DataBlockSerializer
{
public:
	struct TPS2MipData
	{
		unsigned char* m_data;
		int m_size;
		bool m_bIsSwizzled;
		TPS2MipData() : m_data(0), m_size(0), m_bIsSwizzled(false) {}
	};
	TImage_PS2_DataBlockSerializer() : TImage_DataBlockSerializer(TImage::IMGFORMAT_PS2) {}














	virtual ~TImage_PS2_DataBlockSerializer()
	{
	}
	virtual bool FrameToDataBlock(const TImageFrameProcessorEntry& input, TImage& outputFormat, unsigned char*& outSerializedBuffer, unsigned char*& outSizeTable, unsigned int& outSerializedBufferSize, unsigned int& outSerializedSizeTableSize);
	virtual bool DataBlockToFrame(const TImage& inpImg, int frameIndex, TImageFrameProcessorEntry& output);
	static bool UnSwizzleCLUT(const unsigned char* pSwizzledOutputStream, unsigned int, unsigned char*& pOutPS2FormatPalette);
	static bool GetPS2MipMapArray(const TImageFrameProcessorEntry& input, TArray<TImage_PS2_DataBlockSerializer::TPS2MipData*>& mipMapData);
	static bool GetNativeMipMapArray(const TImage& input, unsigned int frameIdx, TArray<TImage_PS2_DataBlockSerializer::TPS2MipData*>& mipMapData);
	bool SerializePalette(const TImageFrameProcessorEntry& input, unsigned int numPalettes, unsigned char*& pDataSectionPtr, unsigned int paletteSize) const;
	bool SerializePalette(const TImage& inpImg, int frameIndex, TImageFrameProcessorEntry& output) const;
};

#endif
