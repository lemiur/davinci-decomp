#ifndef STDSTIMAGE_H
#define STDSTIMAGE_H

class TArchive;
class TFileName;
class TImage;

struct TImageMip
{
	unsigned int m_frameNum;
	unsigned int m_mipLevel;
	const TImage* m_pParentImage;
	TImageMip(unsigned int frame, unsigned int level, const TImage* image)
		: m_frameNum(frame), m_mipLevel(level), m_pParentImage(image) {}
};

class TImage
{
public:
	enum EImageFormat { IMGFORMAT_PS2 = 2 };
	unsigned int m_imageType;
	unsigned int m_width;
	unsigned int m_height;
	unsigned int m_createdWidth;
	unsigned int m_createdHeight;
	unsigned int m_cropWidth;
	unsigned int m_numPalettes;
	unsigned int m_numFrames;
	unsigned int m_numMipLevels;
	unsigned int m_surfaceType;
	unsigned int m_STFormat;
	unsigned int m_totalDataSize;
	unsigned int m_totalSizeTableSize;
	unsigned int m_flags;
	char m_imageName[32];
	unsigned int m_sizeSectionSize;
	unsigned int m_PS2MipMapSwizzleFlag;
	unsigned int m_PS2MipMapTexelDensity;
	unsigned int m_animatedTextureFPS;
	unsigned int m_reserved[4];
	unsigned char* m_pImageBuf;

	TImage();
	~TImage();
	bool IsSameImageType(const TImage& comp) const;
	unsigned char* GetImageBuf(unsigned int frameNum, unsigned int mipLevel) const;
	unsigned char* GetPaletteBuf(unsigned int frameNum, unsigned int paletteIdx) const;
	unsigned int GetImageBufSize(unsigned int, unsigned int mipLevel) const;
	unsigned int GetPaletteNumColors(unsigned int, unsigned int) const;
	unsigned int GetPaletteBufSize(unsigned int, unsigned int) const;
	TImageMip GetMipMap(unsigned int frameNum, unsigned int mipLevel) const;
	bool IsSwizzled(unsigned int mipLevel) const;
	void SetName(const char* filename);
	static TImage* LoadTImageFromFile(const TFileName& filename);
	static TImage* LoadTImageFromArchive(TArchive& archive);
	static bool SaveTImageToArchive(TImage& image, TArchive& archive);
	unsigned int DataSize() const { return m_totalDataSize + m_totalSizeTableSize; }
	bool IsPalettized() const
	{
		return m_imageType == 1 || m_imageType == 2 || m_imageType == 5;
	}
};

TArchive& operator<<(TArchive& archive, TImage*& pImage);
bool Image_TGA_Save(const TFileName& outPath, unsigned int* pData, int width, int height, bool alphaChannel);
#endif
