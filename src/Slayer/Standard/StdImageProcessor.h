#ifndef STDIMAGEPROCESSOR_H
#define STDIMAGEPROCESSOR_H

#include "StdImageFrameProcessorEntry.h"
#include "StdSTImage.h"

class TImageProcessor
{
	TArray<TImageFrameProcessorEntry*> m_imageFrames;
	TImage m_imageFormat;
public:
	TImageProcessor() { m_imageFrames.SetAllocLength(3); }
















	virtual TImageFrameProcessorEntry* CreateNewProcessorEntry() const { return new TImageFrameProcessorEntry; }
	virtual ~TImageProcessor();
	bool AddFrame(TImageFrameProcessorEntry* pFrameData);
	virtual bool EncodeToTImage(TImage& output) const;
	virtual bool DecodeFromTImage(const TImage& input, bool bDecodeToNativeTrueColor);
	static TImage* CreateSTImage(unsigned char* pSrc_Buffer, unsigned int width, unsigned int height, unsigned int srcFormatType, TImage::EImageFormat imageFormat, bool bDXTCompress);
};

#endif
