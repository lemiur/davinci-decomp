#ifndef PS2LIB_SIMPLECACHE_H
#define PS2LIB_SIMPLECACHE_H

#include "StdMoviePS2.h"

class PS2SimpleCacheBuffer
{
public:
	unsigned short m_cacheID;
	unsigned short m_addressCurrent;
	unsigned short m_addressBottom;
	unsigned short m_addressTop;

	void Init(int address, int size)
	{
		m_cacheID = 0;
		Update(address, size);
	}
	void Update(int address, int size);
};

class PS2SimpleCacheManager
{
public:
	unsigned char m_allocCount;
	unsigned char m_newAllocCnt;
	unsigned short m_handleCount;
	unsigned short m_baseAddress;
	unsigned short m_topAddress;
	unsigned short m_bStall;
	unsigned short m_alignExtra;
	PS2SimpleCache* m_cacheAlloc[16];
	PS2SimpleCache* m_pNextFree;
	PS2SimpleCacheManager* m_pNext;
	PS2SimpleCache* m_pHandleHeap;
	PS2SimpleCacheBuffer m_cacheBuffer;

	static PS2SimpleCacheManager* s_pManagerList[4];
	static int s_managerCount;

	void ResetHandles()
	{
		PS2SimpleCache* pHandle = m_pHandleHeap;
		for (int i = 0; i < m_handleCount; ++pHandle, ++i)
		{
			if (pHandle->m_pBuffer)
			{
				pHandle->m_address = -1;
				pHandle->m_cacheID = 0x8000;
				pHandle->m_cacheStatus = 0;
			}
		}
	}

	void FreeHandle(PS2SimpleCache* pHandle)
	{
		if (!pHandle->m_pBuffer)
		{
			int address = m_cacheBuffer.m_addressBottom - pHandle->m_size;
			m_cacheBuffer.Update(address, m_topAddress - address);
			Invalidate();
		}
		pHandle->m_pNext = m_pNextFree;
		pHandle->m_pBuffer = &m_cacheBuffer;
		pHandle->m_address = -1;
		pHandle->m_cacheID = 0x8000;
		m_pNextFree = pHandle;
	}

	void Allocate(PS2SimpleCache*& pHandle, unsigned int size)
	{
		if (!pHandle)
		{
			m_pNextFree->m_size = (size + m_alignExtra) & ~m_alignExtra;
			pHandle = m_pNextFree;
			m_pNextFree = m_pNextFree->m_pNext;
		}
		AllocPersistent(pHandle);
	}

	void AllocPersistent(PS2SimpleCache* pHandle);
	void Invalidate();
	void UpdateCacheInternal();
	bool GetDefragState(unsigned int& allocCount);
	void Init(const char*, unsigned int, unsigned int, unsigned int, unsigned int, char*, bool);
	static PS2SimpleCacheManager* Create(const char*, unsigned int, unsigned int, unsigned int, unsigned int, bool);
};

#endif
