// StdSimpleMemoryImageManager.cpp -- build and relocate serialized memory images
#include "StdSimpleMemoryImageManager.h"
#include "StdFile.h"
#include "stdMemory.h"

TMemoryImageAsset_Base* TMemoryImageAsset_Base::s_pAllList;











TSimpleMemoryImageManager::TSimpleMemoryImageManager()
{
	m_pBuffer = 0;
	m_length = m_allocLength = 0;
	m_address.addressBegin = m_address.blockLen = 0;
	m_address.imageBegin = 0;
}


TSimpleMemoryImageManager::~TSimpleMemoryImageManager()
{
	delete m_pBuffer; // QUIRK: scalar delete for the array allocated by MemOutput (__dl__FPv).
}












unsigned int TSimpleMemoryImageManager::GenerateChecksum(void* pStart, int length)
{
	int count = length / static_cast<int>(sizeof(unsigned short));
	unsigned int value = 0;
	unsigned int shift = 1;
	unsigned short* pData = static_cast<unsigned short*>(pStart);
	while (count)
	{
		value += *pData << shift;

		shift++;
		if (shift >= 15)
			shift = 0;

		pData++;
		count--;
	}
	return value;
}


void TSimpleMemoryImageManager::BufferPointerFixup(void* pStart, int length)
{
	int nPointer = reinterpret_cast<int*>(static_cast<unsigned char*>(pStart) + length)[-1];
	int* dPointer = reinterpret_cast<int*>(static_cast<unsigned char*>(pStart) + length - sizeof(int)) - nPointer;

	for (int i = 0; i < nPointer; i++)
	{
		*reinterpret_cast<int*>(static_cast<unsigned char*>(pStart) + dPointer[i]) += reinterpret_cast<int>(pStart);
	}
}



void TSimpleMemoryImageManager::PrepareFileImage()
{
	MemOutput(m_dOffsetToPointer.Begin(), m_dOffsetToPointer.Length() * sizeof(int), sizeof(int));
	int length = m_dOffsetToPointer.Length();
	MemOutput(&length, sizeof(length), sizeof(int));
}


void TSimpleMemoryImageManager::Block_Range_Begin(void** ptr)
{
	m_dStack.Add(m_address);

	int offsetInBlock = reinterpret_cast<int>(ptr) - m_address.addressBegin;

	m_dOffsetToPointer.Add(offsetInBlock + m_address.imageBegin);

	*reinterpret_cast<int*>(m_pBuffer + m_address.imageBegin + offsetInBlock) = m_length;

	m_address.imageBegin = m_length;
}


void TSimpleMemoryImageManager::Block_Range_Define(void* pAddress, int len)
{
	m_address.addressBegin = reinterpret_cast<int>(pAddress);
	m_address.blockLen = len;

	MemOutput(pAddress, len, 16);
}


void TSimpleMemoryImageManager::Block_Range_End() // NONMATCHING: needs inline TArrayImpl::Pop in StdDynArray.hpp
{
	m_address = m_dStack.Pop();
}













void TSimpleMemoryImageManager::MemOutput(void* pSrc, int bytes, int align)
{
	int alignedBytes = (bytes + align - 1) & ~(align - 1);

	if (alignedBytes + m_length > m_allocLength)
	{
		while (m_allocLength < alignedBytes + m_length)
		{

			if (!m_allocLength)
				m_allocLength = 4096;
			else
				m_allocLength *= 2;
		}

		unsigned char* pDst = new unsigned char[m_allocLength];
		MemSet(pDst, 0, m_allocLength);
		MemCpy(pDst, m_pBuffer, m_length);
		delete[] m_pBuffer;
		m_pBuffer = pDst;
	}

	MemCpy(m_pBuffer + m_length, pSrc, bytes);
	m_length += alignedBytes;
}





void TSimpleMemoryImageManager::AssertValidAddress(void*) {}









void* TMemoryImageAsset_Base::LoadStandard(const TFileName& filename)
{
	TFileRead file(filename);
	if (!file.Open())
		return 0;

	TArchiveReadFile archive(file, false);
	void* pDst = LoadStandard(archive);

	file.Close();
	return pDst;
}
