#include "StdImageProcessor.h"
#include "StdImageDataBlockSerializer.h"
#include "stdMemory.h"

static inline TImage_DataBlockSerializer* CreateSerializer(unsigned int format)
{
	TImage_DataBlockSerializer* serializer = 0;
	switch (format)
	{
	case TImage::IMGFORMAT_PS2:
		serializer = new TImage_PS2_DataBlockSerializer;
		break;
	}
	return serializer;
}














TImageProcessor::~TImageProcessor()
{
	ClearAndDelete(m_imageFrames);
}







bool TImageProcessor::AddFrame(TImageFrameProcessorEntry* pFrameData)
{

	TImage validatedImageHeader;
	bool bHeadersMatch = TImage_DataBlockSerializer::GetTImageHeaderFromFrameEntry(*pFrameData, validatedImageHeader);
	if (!bHeadersMatch)
	{

		return false;
	}


	if (!m_imageFrames.Length())
	{

		m_imageFormat = validatedImageHeader;
		m_imageFrames.Add(pFrameData);
		return true;
	}



	if (!m_imageFormat.IsSameImageType(validatedImageHeader))
	{

		return false;
	}

	m_imageFrames.Add(pFrameData);
	return true;

}








struct TDataEntry
{
	unsigned int dataChunkSize;
	unsigned char* dataChunk;
	unsigned int sizeTableSize;
	unsigned char* sizeTable;
	TDataEntry() : dataChunkSize(0), dataChunk(0), sizeTableSize(0), sizeTable(0) {}
	~TDataEntry()
	{
		delete[] dataChunk;
		delete[] sizeTable;
	}
};

static inline void DeleteChunks(TArray<TDataEntry*>& chunks)
{
	for (unsigned int i = 0; i < chunks.Length(); ++i)
		delete chunks[i];
	chunks.Clear();
}

static inline bool EncodeFailed(TArray<TDataEntry*>& chunks, TImage_DataBlockSerializer* encoder)
{
	DeleteChunks(chunks);
	delete encoder;
	return false;
}

static inline TImageFrameProcessorEntry* GetFrame(const TArray<TImageFrameProcessorEntry*>& frames, unsigned int index)
{
	if (index >= frames.Length())
		return 0;
	return frames[index];
}













bool TImageProcessor::EncodeToTImage(TImage& output) const // NONMATCHING: the two Clear calls allocate their empty tag arguments in opposite stack slots
{


	if (!m_imageFrames.Length())
		return false;


	TImage_DataBlockSerializer* pFormatEncoder = CreateSerializer(m_imageFormat.m_STFormat);

	char imgName[32];

	if (output.m_imageName[0])
		StrCpy(imgName, output.m_imageName);
	else
		StrCpy(imgName, m_imageFrames[0]->m_filename);
	output = m_imageFormat;
	output.m_numFrames = m_imageFrames.Length();
	output.SetName(imgName);


	int totalDataChunkSize = 0;
	int totalSizeTableSize = 0;
	TArray<TDataEntry*> frameDataChunks;
	for (unsigned int i = 0; i < m_imageFrames.Length(); ++i)
	{
		TDataEntry* pThisEntry = new TDataEntry;


		if (!pFormatEncoder->FrameToDataBlock(*m_imageFrames[i], output, pThisEntry->dataChunk, pThisEntry->sizeTable,
			pThisEntry->dataChunkSize, pThisEntry->sizeTableSize))
		{

			delete pThisEntry;
			return EncodeFailed(frameDataChunks, pFormatEncoder);
		}

		totalDataChunkSize += pThisEntry->dataChunkSize;
		totalSizeTableSize += pThisEntry->sizeTableSize;
		frameDataChunks.Add(pThisEntry);
	}

	unsigned int alignment = m_imageFormat.m_STFormat == TImage::IMGFORMAT_PS2 ? 16 : 128;
	unsigned int roundedSizeTableSize = (totalSizeTableSize + (alignment - 1)) & ~(alignment - 1);




	unsigned int totalDataBufferSize = roundedSizeTableSize + totalDataChunkSize;
	unsigned char* pCollatedData = new unsigned char[totalDataBufferSize];
	unsigned char* pThisChunkPtr = pCollatedData;
	MemSet(pCollatedData, 0, totalDataBufferSize);


	for (unsigned int i = 0; i < frameDataChunks.Length(); ++i)
	{
		TDataEntry* pThisEntry = frameDataChunks[i];
		MemCpy(pThisChunkPtr, pThisEntry->sizeTable, pThisEntry->sizeTableSize);
		pThisChunkPtr += pThisEntry->sizeTableSize;



	}


	pThisChunkPtr = pCollatedData + roundedSizeTableSize;
	for (unsigned int i = 0; i < frameDataChunks.Length(); ++i)
	{
		TDataEntry* pThisEntry = frameDataChunks[i];
		MemCpy(pThisChunkPtr, pThisEntry->dataChunk, pThisEntry->dataChunkSize);
		pThisChunkPtr += pThisEntry->dataChunkSize;
	}


	output.m_totalDataSize = totalDataChunkSize;
	output.m_totalSizeTableSize = roundedSizeTableSize;
	output.m_pImageBuf = pCollatedData;


	for (unsigned int i = 0; i < frameDataChunks.Length(); ++i)
		delete frameDataChunks[i];
	frameDataChunks.Clear();
	delete pFormatEncoder;

	return true;


}







bool TImageProcessor::DecodeFromTImage(const TImage& input, bool bDecodeToNativeTrueColor)
{
	ClearAndDelete(m_imageFrames);


	TImage_DataBlockSerializer* pFormatDecoder = CreateSerializer(input.m_STFormat);

	for (unsigned int frame = 0; frame < input.m_numFrames; ++frame)
	{
		TImageFrameProcessorEntry* pThisFrame = CreateNewProcessorEntry();
		StrCpy(pThisFrame->m_filename, input.m_imageName);
		pFormatDecoder->DataBlockToFrame(input, frame, *pThisFrame);

		AddFrame(pThisFrame);
	}
	m_imageFormat = input;
	m_imageFormat.m_pImageBuf = 0;
	delete pFormatDecoder;


	if (bDecodeToNativeTrueColor && m_imageFormat.IsPalettized())
	{
		TArray<TImageFrameProcessorEntry*> modifiedFrames;
		for (unsigned int frame = 0; frame < m_imageFrames.Length(); ++frame)
		{
			TImageFrameProcessorEntry* pThisFrame = GetFrame(m_imageFrames, frame);
			for (unsigned int mip = 0; mip < pThisFrame->m_32BitMipBuffers.Length(); ++mip)
			{


				pThisFrame->ApplyPaletteToImage(mip, 0);
			}




			pThisFrame->ErasePaletteBuffer();
			modifiedFrames.Add(pThisFrame);
		}


		m_imageFrames.Clear();
		for (unsigned int frame = 0; frame < modifiedFrames.Length(); ++frame)
			AddFrame(modifiedFrames[frame]);
		modifiedFrames.Clear();
	}

	return true;
}











static inline void SetFormat(TImage& image, TImage::EImageFormat format, bool compress)
{
	if (compress && format != TImage::IMGFORMAT_PS2 && !image.IsPalettized())
		image.m_imageType = (image.m_flags & 2) ? 4 : 3;
	image.m_STFormat = format;
}
















TImage* TImageProcessor::CreateSTImage(unsigned char* pSrc_Buffer, unsigned int width, unsigned int height, unsigned int srcFormatType, TImage::EImageFormat imageFormat, bool bDXTCompress) // NONMATCHING: bytes exact, the native buffer test starts at +0xe4 instead of +0xe0
{
	TImageProcessor processor;
	TImageFrameProcessorEntry* pFrame = new TImageFrameProcessorEntry;

	unsigned int bufSize = width * height * 4;
	unsigned char* pNativeBuffer = new unsigned char[bufSize];
	MemSet(pNativeBuffer, 0, bufSize);
	if (pSrc_Buffer)
	{

		TImage_DataBlockSerializer::ConvertToNativeStream_FromPixFormat(srcFormatType, pSrc_Buffer, bufSize, pNativeBuffer);
	}

	if (pNativeBuffer)
		pFrame->m_alphaChannelType = TImageFrameProcessorHelpers::GetBufferAlphaType(pNativeBuffer, bufSize);

	if (!pFrame->SetImage(pNativeBuffer, width, height))
		return 0;

	TImage* pImage = new TImage;
	if (processor.AddFrame(pFrame))
	{
		SetFormat(processor.m_imageFormat, imageFormat, bDXTCompress);
		if (processor.EncodeToTImage(*pImage))
			return pImage;
	}
	delete pImage;
	return 0;
}
