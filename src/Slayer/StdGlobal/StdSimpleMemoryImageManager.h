#ifndef STDSIMPLEMEMORYIMAGEMANAGER_H
#define STDSIMPLEMEMORYIMAGEMANAGER_H

#include "StdDynArray.h"

class TFileName;
class TArchive;

class TSimpleMemoryImageManager
{
public:
	TSimpleMemoryImageManager();
	~TSimpleMemoryImageManager();
	static unsigned int GenerateChecksum(void* pStart, int length);
	static void BufferPointerFixup(void* pStart, int length);
	void PrepareFileImage();
	void Block_Range_Begin(void** ptr);
	void Block_Range_Define(void* pAddress, int len);
	void Block_Range_End();
	void MemOutput(void* pSrc, int bytes, int align);
	static void AssertValidAddress(void*);

private:
	class TStackEntry
	{
	public:
		int addressBegin;
		int blockLen;
		int imageBegin;
	};

	unsigned char* m_pBuffer;
	int m_length;
	int m_allocLength;
	TArray<int> m_dOffsetToPointer;
	TArray<TStackEntry> m_dStack;
	TStackEntry m_address;
};

class TMemoryImageAsset_Base
{
public:
	TMemoryImageAsset_Base* m_pNext;
	static TMemoryImageAsset_Base* s_pAllList;
	unsigned int m_resourceType;

	virtual void* LoadStandard(const TFileName& filename);
	virtual void* LoadStandard(TArchive&) = 0;
	virtual void Delete(void*) = 0;
	virtual void CreateImage(void*, TSimpleMemoryImageManager*) = 0;
	virtual void PostLoadImage(void*, int) = 0;
	virtual bool IsSuitableForImaging(void*) = 0;
};

#endif
