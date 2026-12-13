#include "StdSTImage.h"
#include "StdFile.h"
#include "StdString.h"
#include "StdSimple.h"
#include "stdMemory.h"
// flags: -inline deferred,auto,level=8,bottomup
struct TSTImageHeader
{
	char m_magicNumber[4];
	unsigned int m_stVersion;

	TSTImageHeader()
	{
		MemSet(m_magicNumber, 0, sizeof(m_magicNumber));
		m_stVersion = 4;
	}

	TSTImageHeader(const TImage& image)
	{
		MemSet(m_magicNumber, 0, sizeof(m_magicNumber));
		m_magicNumber[0] = 'S';
		m_magicNumber[1] = 'T';
		switch (image.m_STFormat)
		{
		case 1: m_magicNumber[2] = 0; break;
		case 2: m_magicNumber[2] = '2'; break;
		case 3: m_magicNumber[2] = 'X'; break;
		}
		m_stVersion = 4;
		m_magicNumber[3] = 0;
	}

	bool IsValid() const
	{
		if (StrICmp(m_magicNumber, "STX") && StrICmp(m_magicNumber, "ST2") && StrICmp(m_magicNumber, "ST"))
			return false;
		if (m_stVersion > 4) return false;
		return true;
	}
	unsigned int ImageSize() const
	{
		unsigned int size = sizeof(TImage);
		if (m_stVersion == 1 || m_stVersion == 2) size = sizeof(TImage) - 16;
		return size;
	}
	void Upgrade(TImage& image) const
	{
		switch (m_stVersion)
		{
		case 1: case 2:
			image.m_PS2MipMapTexelDensity = 2;
			image.m_animatedTextureFPS = 10;
			image.m_flags |= (image.m_flags & 2) ? 16 : 0;
			MemSet(image.m_reserved, 0, sizeof(image.m_reserved));
			image.m_surfaceType = 0;
			break;
		case 3:
			image.m_surfaceType = 0;
			break;
		}
	}
};

static inline unsigned int FrameOffset(const TImage& image, unsigned int frame)
{
	unsigned int offset = 0;
	for (unsigned int i = 0; i < frame; ++i)
		offset += *(unsigned int*)(image.m_pImageBuf + image.m_sizeSectionSize * frame); // QUIRK: Each iteration reads the requested frame's size.
	return offset;
}

static inline bool SetupImage(TImage& image)
{
	image.m_sizeSectionSize = image.m_totalSizeTableSize / image.m_numFrames;
	if (*(unsigned int*)(image.m_pImageBuf + image.m_totalSizeTableSize) != 0x524942)
	{
		TString error("data section stamp not found while setting up TImage structure for \"%s\"\nSource image data section appears to be corrupted.\nIs this an old texture file?", image.m_imageName);
		return false;
	}
	return true;
}




// The archive operator calls both serializers out of line.

















TImage::TImage()
	: m_imageType(0),
	  m_width(0),
	  m_height(0),
	  m_createdWidth(0),
	  m_createdHeight(0),
	  m_cropWidth(0),
	  m_numPalettes(0),
	  m_numFrames(0),
	  m_numMipLevels(0),
	  m_surfaceType(0),
	  m_STFormat(0),
	  m_totalDataSize(0),
	  m_totalSizeTableSize(0),
	  m_flags(0),
	  m_sizeSectionSize(0),
	  m_PS2MipMapSwizzleFlag(0),
	  m_PS2MipMapTexelDensity(2),
	  m_animatedTextureFPS(0),
	  m_pImageBuf(0)

{
	MemSet(m_imageName, 0, sizeof(m_imageName));
	MemSet(m_reserved, 0, sizeof(m_reserved));
}




TImage::~TImage()
{
	if (m_pImageBuf)
	{
		IStandard->base.PhysicalMem_Free(m_pImageBuf);
		m_pImageBuf = 0;
	}
}




bool TImage::IsSameImageType(const TImage& comp) const
{
	if (m_imageType == comp.m_imageType)
		if (m_width == comp.m_width)
			if (m_height == comp.m_height)
				if (m_numPalettes == comp.m_numPalettes)
					if (m_numFrames == comp.m_numFrames)
						if (m_numMipLevels == comp.m_numMipLevels)
							if (m_flags == comp.m_flags)
								if (m_STFormat == comp.m_STFormat)
									return true;
	return false;
}







unsigned char* TImage::GetImageBuf(unsigned int frameNum, unsigned int mipLevel) const
{
	if (frameNum < m_numFrames)
		if (mipLevel < m_numMipLevels)
		{
			unsigned int* sizeTable = (unsigned int*)(m_pImageBuf + m_sizeSectionSize * frameNum);
			unsigned int offset = FrameOffset(*this, frameNum);

			unsigned int index = m_numPalettes + mipLevel + 1;
			return m_pImageBuf + (offset + m_totalSizeTableSize) + sizeTable[index];
		}
	return 0;
}







unsigned char* TImage::GetPaletteBuf(unsigned int frameNum, unsigned int paletteIdx) const
{
	if (frameNum < m_numFrames)
		if (paletteIdx < m_numPalettes)
		{
			unsigned int* sizeTable = (unsigned int*)(m_pImageBuf + m_sizeSectionSize * frameNum);
			unsigned int offset = FrameOffset(*this, frameNum);

			unsigned int index = paletteIdx + 1;
			return m_pImageBuf + (offset + m_totalSizeTableSize) + sizeTable[index];
		}
	return 0;
}


























































































































































unsigned int TImage::GetImageBufSize(unsigned int, unsigned int mipLevel) const
{
	switch (m_imageType)
	{
	case 0:
		return (m_width >> mipLevel) * (m_height >> mipLevel) * 4;
	case 1:
		return (m_width >> mipLevel) * (m_height >> mipLevel);
	case 2:
	case 5:
		return (m_width >> mipLevel) * (m_height >> mipLevel) / 2;
	case 3:
		return (m_width >> mipLevel) * (m_height >> mipLevel) / 2;
	case 4:
		return (m_width >> mipLevel) * (m_height >> mipLevel);
	}


	return (m_width >> mipLevel) * (m_height >> mipLevel);
}
















unsigned int TImage::GetPaletteNumColors(unsigned int, unsigned int) const
{
	if (m_imageType == 2 || m_imageType == 5)
	{
		if (m_STFormat == IMGFORMAT_PS2)
			return 256;
		else
			return 16;
	}
	else
		return 256;


}




unsigned int TImage::GetPaletteBufSize(unsigned int, unsigned int) const
{
	return GetPaletteNumColors(0, 0) * 4;
}




















TImageMip TImage::GetMipMap(unsigned int frameNum, unsigned int mipLevel) const
{
	return TImageMip(frameNum, mipLevel, this);
}







bool TImage::IsSwizzled(unsigned int mipLevel) const
{
	switch (m_STFormat)
	{
	case 1:
	case 3:
		return (m_flags & 4) != 0;
	case IMGFORMAT_PS2:
		return (m_PS2MipMapSwizzleFlag & (1 << mipLevel)) != 0;
	}
	return false;
}






void TImage::SetName(const char* filename)
{
	if (StrLen(filename) < sizeof(m_imageName))
		StrCpy(m_imageName, filename);
	else
	{

		TString fname(filename);
		StrCpy(m_imageName, *fname.Left(31));
	}
}






























































TImage* TImage::LoadTImageFromFile(const TFileName& filename) // NONMATCHING: the version field address is recomputed after image allocation
{

	TFileReadStream file(filename, -1);
	if (!file.Open())
		return 0;







	TSTImageHeader imgHeader;
	file.Read(&imgHeader, sizeof(imgHeader));
	if (!imgHeader.IsValid())
		return 0;

	TImage* pImage = new TImage;
	file.Read(pImage, imgHeader.ImageSize());
	imgHeader.Upgrade(*pImage);


	pImage->m_pImageBuf = (unsigned char*)IStandard->base.PhysicalMem_Allocate(pImage->DataSize(), "StdSTImage.cpp", __LINE__, (EPhysicalMemoryType)2);
	file.Read(pImage->m_pImageBuf, pImage->DataSize());
	IStandard->base.PhysicalMem_Protect(pImage->DataSize(), pImage->m_pImageBuf);

	file.Close();

	if (SetupImage(*pImage))
		return pImage;

	delete pImage;
	return 0;
}




























TImage* TImage::LoadTImageFromArchive(TArchive& archive) // NONMATCHING: the version field address is recomputed after image allocation
{

	TSTImageHeader imgHeader;
	archive.Serialize(&imgHeader, sizeof(imgHeader));
	if (!imgHeader.IsValid())
		return 0;

	TImage* pImage = new TImage;
	archive.Serialize(pImage, imgHeader.ImageSize());
	imgHeader.Upgrade(*pImage);


	pImage->m_pImageBuf = (unsigned char*)IStandard->base.PhysicalMem_Allocate(pImage->DataSize(), "StdSTImage.cpp", __LINE__, (EPhysicalMemoryType)2);
	archive.Serialize(pImage->m_pImageBuf, pImage->DataSize());
	IStandard->base.PhysicalMem_Protect(pImage->DataSize(), pImage->m_pImageBuf);

	if (SetupImage(*pImage))
		return pImage;

	delete pImage;
	return 0;
}































































bool TImage::SaveTImageToArchive(TImage& image, TArchive& archive)
{
	if (!image.m_pImageBuf)
		return false;


	TSTImageHeader imgHeader(image);


	TImage imageInfoStruct;
	imageInfoStruct = image;
	imageInfoStruct.m_pImageBuf = 0;

	archive.Serialize(&imgHeader, sizeof(imgHeader));
	archive.Serialize(&imageInfoStruct, sizeof(imageInfoStruct));
	archive.Serialize(image.m_pImageBuf, image.DataSize());
	return true;
}




























TArchive& operator<<(TArchive& archive, TImage*& pImage)
{
	if (archive.IsReading())
		pImage = TImage::LoadTImageFromArchive(archive);
	else
		TImage::SaveTImageToArchive(*pImage, archive);
	return archive;
}



bool Image_TGA_Save(const TFileName& outPath, unsigned int* pData, int width, int height, bool alphaChannel)
{
	TFileWrite file(outPath);
	if (!file.Create())
		return false;

	int pixelSize = alphaChannel ? 4 : 3;
	unsigned char dummy[5];

	file.WriteByte(0);
	file.WriteByte(0);
	file.WriteByte(2);
	file.Write(dummy, 5); // QUIRK: The unused colour map descriptor is written uninitialized.
	file.WriteShort(0);
	file.WriteShort(0);
	file.WriteShort(width);
	file.WriteShort(height);
	file.WriteByte(alphaChannel ? 32 : 24);
	file.WriteByte(32);
	for (int i = 0; i < height; ++i)
	{
		unsigned int* pTransfer = (unsigned int*)((unsigned char*)pData + i * (width * 4));
		for (int j = 0; j < width; ++j)
		{
			file.Write(pTransfer, pixelSize);
			++pTransfer;
		}
	}
	file.Close();

	return true;
}
