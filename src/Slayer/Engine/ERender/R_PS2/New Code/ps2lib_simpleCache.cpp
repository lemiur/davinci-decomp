#include "ps2lib_simpleCache.h"

PS2SimpleCacheManager* PS2SimpleCacheManager::s_pManagerList[4];
int PS2SimpleCacheManager::s_managerCount;

static inline void InitHandle(PS2SimpleCache* pHandle, int managerIndex, PS2SimpleCacheBuffer* pBuffer)
{
	pHandle->m_size = 0;
	pHandle->m_managerIndex = managerIndex;
	pHandle->m_address = -1;
	pHandle->m_cacheID = 0x8000;
	pHandle->m_cacheStatus = 0;
	pHandle->m_pNext = 0;
	pHandle->m_pBuffer = pBuffer;
}




















PS2SimpleCacheManager* PS2SimpleCacheManager::Create(const char* theName, unsigned int baseAddress, unsigned int heapSize, unsigned int unitScaleShift, unsigned int numHandles, bool bDoubleBuffered)
{

	char* pNewMemory = new char[sizeof(PS2SimpleCacheManager) + numHandles * sizeof(PS2SimpleCache)];

	if (pNewMemory)
	{
		PS2SimpleCacheManager* pNewManager = (PS2SimpleCacheManager*)pNewMemory;



		pNewManager->Init(theName, baseAddress, heapSize, unitScaleShift, numHandles, pNewMemory + sizeof(PS2SimpleCacheManager), bDoubleBuffered);


		s_pManagerList[s_managerCount++] = pNewManager;

		return pNewManager;
	}

	return 0;
}

























































void PS2SimpleCacheBuffer::Update(int address, int size)
{
	m_addressCurrent = address;
	m_addressBottom = address;
	m_addressTop = address + size;
}








void PS2SimpleCacheManager::Init(const char*, unsigned int baseAddress, unsigned int heapSize, unsigned int unitScaleShift, unsigned int numHandles, char* pHandlesAddress, bool)
{
	m_alignExtra = (1 << unitScaleShift) - 1;

	m_pHandleHeap = (PS2SimpleCache*)pHandlesAddress;
	m_handleCount = numHandles;


	for (int index = 0; index < numHandles; ++index)
	{
		InitHandle(&m_pHandleHeap[index], s_managerCount, &m_cacheBuffer);
	}

	for (int index = 0; index < numHandles - 1; ++index)
	{
		m_pHandleHeap[index].m_pNext = &m_pHandleHeap[index + 1];
	}

	m_pNextFree = m_pHandleHeap;

	m_newAllocCnt = 0;

	m_baseAddress = baseAddress;
	m_topAddress = baseAddress + heapSize;

	m_bStall = 0;
	m_pNext = 0;
	m_allocCount = 0;

	m_cacheBuffer.Init(baseAddress, heapSize);





}































void PS2SimpleCacheManager::Invalidate()
{
	m_cacheBuffer.m_cacheID = (m_cacheBuffer.m_cacheID + 1) & 0x7fff;
	m_cacheBuffer.m_addressCurrent = m_cacheBuffer.m_addressBottom;

	if (!m_cacheBuffer.m_cacheID)
	{

		ResetHandles();
	}




}















































void FreeCacheHandle(PS2SimpleCache* pHandle) // NONMATCHING: needs PS2SimpleCache::Free in StdMoviePS2.h
{
	PS2SimpleCacheManager* pManager = PS2SimpleCacheManager::s_pManagerList[pHandle->m_managerIndex];


	pManager->FreeHandle(pHandle);
}











void PS2SimpleCacheManager::AllocPersistent(PS2SimpleCache* pHandle)
{
	int memAddress = m_cacheBuffer.m_addressBottom;
	if (pHandle->m_address == -1)
	{

		int size = pHandle->m_size;





		pHandle->m_address = memAddress;
		pHandle->m_cacheID = m_cacheBuffer.m_cacheID;
		pHandle->m_cacheStatus = 2;
		pHandle->m_pBuffer = 0;


		memAddress += size;

		m_allocCount++;
	}

	if (m_allocCount)
	{
		int bufferSize = m_topAddress - memAddress;


		m_cacheBuffer.Update(memAddress, bufferSize);

		Invalidate();
	}
}








void PS2SimpleCacheManager::UpdateCacheInternal()
{
	{
		PS2SimpleCache** ppCurrent = m_cacheAlloc;
		int count = m_newAllocCnt;


		while (count--)
		{
			(*ppCurrent)->m_cacheStatus = 0;

			++ppCurrent;
		}
	}

	for (;;)
	{
		PS2SimpleCache** ppCurrent = m_cacheAlloc;
		int count = m_newAllocCnt;
		int memoryLoc = m_cacheBuffer.m_addressCurrent;
		int memoryTop = m_cacheBuffer.m_addressTop;
		int currentID = m_cacheBuffer.m_cacheID;
		int totalAlloc = 0;
		bool bReAlloc = false;




		while (count--)
		{
			PS2SimpleCache* pHandle = *ppCurrent;




			if (pHandle->m_pBuffer->m_cacheID != pHandle->m_cacheID)
			{


				int alignSize = pHandle->m_size;



				++totalAlloc;
				if (memoryTop - memoryLoc < alignSize)
				{
					bReAlloc = true;
					break;

				}


				pHandle->m_address = memoryLoc;
				pHandle->m_cacheID = currentID;
				pHandle->m_cacheStatus = 2;
				pHandle->m_pBuffer = &m_cacheBuffer;


				memoryLoc += alignSize;
			}





			++ppCurrent;
		}


		if (!totalAlloc)
			break;
		m_allocCount += totalAlloc;




		if (bReAlloc)
		{

			m_bStall = 1;

			Invalidate();




		}
		else
		{
			m_cacheBuffer.m_addressCurrent = memoryLoc;
			break;
		}
	}

























































	m_newAllocCnt = 0;
}








bool PS2SimpleCacheManager::GetDefragState(unsigned int& allocCount)
{
	bool doStall = m_bStall != 0;

	m_bStall = 0;
	allocCount = m_allocCount;
	m_allocCount = 0;

	return doStall;
}
