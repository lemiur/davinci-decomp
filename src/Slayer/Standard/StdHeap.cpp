#include "stdheap.h"
#include "StdSimple.h"
#include "StdTrivialMemoryPool.h"

extern "C" int scePrintf(const char*, ...);
extern void DebugLogWindows(const char*, unsigned int);

THeap g_Heap;
THeap g_ReserveHeap;
unsigned int THeap::s_peakAllocation;
bool THeap::s_bBestFit;
unsigned short g_DefaultAllocSizeList[] = { 8, 16, 32, 48, 64, 96, 128, 0 };

static inline void OutOfMemory(unsigned int size)
{
	scePrintf("OUT OF MEMORY: ReqSize %d", size);
	if (g_Heap.m_valid)
	{
		TLargeAlloc* alloc = g_Heap.m_large.m_freeList->m_nextFree;
		for (int index = 0; alloc; ++index, alloc = alloc->m_nextFree)
			scePrintf("Current Free List%d size %d\n", index, alloc->m_size);
	}
	DebugLogWindows("Out of memory:ReqSize %d", size);
}






















































































unsigned int Heap_GetAllocated()
{
	unsigned int allocSize = g_Heap.GetAllocated();

	if (g_ReserveHeap.m_valid)
	{
		allocSize += g_ReserveHeap.GetAllocated();
	}

	return allocSize;
}

unsigned int Heap_GetAvailable()

{
	unsigned int availSize = g_Heap.GetAvailable();

	if (g_ReserveHeap.m_valid)
	{
		availSize += g_ReserveHeap.GetAvailable();
	}

	return availSize;
}













void* Heap_Alloc(unsigned int size)
{
	void* ptr = g_Heap.Alloc(size);

	if (!ptr)
	{
		if (g_ReserveHeap.m_valid) ptr = g_ReserveHeap.Alloc(size);

		if (!ptr)
			OutOfMemory(size);
	}


	unsigned int allocated = Heap_GetAllocated();

	if (allocated > THeap::s_peakAllocation)

		THeap::s_peakAllocation = allocated;




	return ptr;
}


void Heap_Free(void* ptr)
{


	if (g_ReserveHeap.m_valid && !g_Heap.IsInHeap(ptr))
		g_ReserveHeap.Free(ptr);
	else
		g_Heap.Free(ptr);

}

unsigned int Heap_GetPtrSize(void* ptr)

{
	if (g_ReserveHeap.m_valid && !g_Heap.IsInHeap(ptr))
		return g_ReserveHeap.GetPtrSize(ptr);
	else
		return g_Heap.GetPtrSize(ptr);
}
















void* _memAlignAlloc(unsigned int size, unsigned int alignments)
{
	if (IStandard->base.m_pMemoryPool)
		return IStandard->base.m_pMemoryPool->Allocate(size, alignments);

	void* ptr = g_Heap.MemAlignAlloc(size, alignments);

	if (!ptr)
	{
		if (g_ReserveHeap.m_valid) ptr = g_ReserveHeap.MemAlignAlloc(size, alignments);

		if (!ptr)
			OutOfMemory(size);
	}

	return ptr;
}


































void* operator new(unsigned int size) // NONMATCHING: Heap_Alloc inlined instead of called
{
	return IStandard->base.m_pMemoryPool ? IStandard->base.m_pMemoryPool->Allocate(size, 16) : Heap_Alloc(size);
}



void* operator new[](unsigned int size) // NONMATCHING: Heap_Alloc inlined instead of called
{
	return IStandard->base.m_pMemoryPool ? IStandard->base.m_pMemoryPool->Allocate(size, 16) : Heap_Alloc(size);
}



void operator delete(void* ptr) // NONMATCHING: IsAllocationManaged and Heap_Free inlined
{
	if (!TTrivialMemoryPool::IsAllocationManaged((unsigned int)ptr) && ptr) Heap_Free(ptr);
}



void operator delete[](void* ptr) // NONMATCHING: IsAllocationManaged and Heap_Free inlined
{
	if (!TTrivialMemoryPool::IsAllocationManaged((unsigned int)ptr) && ptr) Heap_Free(ptr);
}











































void THeap::Init(unsigned int base, unsigned int top, unsigned int poolSize, unsigned short* allocSizeList)
{

	s_peakAllocation = 0;


	m_base = base;
	m_top = top;
	m_poolSize = poolSize;


	if (base + 64 < top) m_valid = true;
	else m_valid = false;


	m_HeapSize = m_top - m_base;

	if (m_valid)
	{

		m_large.Init(m_top);


		m_pool.Init(m_base, poolSize, allocSizeList ? allocSizeList : g_DefaultAllocSizeList, m_large);

		if (m_pool.m_largestAllocSize >= m_large.m_smallestSize)
			m_large.m_smallestSize = m_pool.m_largestAllocSize + 8;
	}

	s_bBestFit = false;

}
















unsigned int THeap::GetUnusedSize()
{
	return (unsigned int)m_large.m_list - m_pool.m_top;
}


void* THeap::MemAlignAlloc(unsigned int size, unsigned int alignments) // NONMATCHING: large block rounding and padding inlined
{
	if (alignments & 15)
	{

		scePrintf("Invalid alignment size\n");

		return 0;
	}




	return m_large.Alloc(size, m_pool.m_top, alignments);
}


void* THeap::Alloc(unsigned int size) // NONMATCHING: large block allocator inlines RoundSize and Pad
{
	if (size > m_HeapSize)
	{

		scePrintf("Try to aloocate Invalid size %x, heap size %x\n", size, m_HeapSize);



		return 0;
	}





	if (m_poolSize && size <= m_pool.m_largestAllocSize)
	{
		void* mem = m_pool.Alloc(size, (unsigned int)m_large.m_list);
		if (!mem)
			mem = m_large.Alloc(size, m_pool.m_top);

		return mem;
	}
	else
		return m_large.Alloc(size, m_pool.m_top);


}



void THeap::Free(void* p) // NONMATCHING: GetPointer inlined into large block free
{
	if ((unsigned int)p < (unsigned int)m_large.m_list)
		m_pool.Free(p);
	else
		m_large.Free(p);
}




















































































































void TPoolList::RemovePool(TPool* pool)

{

	if (pool->m_next)
		pool->m_next->m_prev = pool->m_prev;
	if (pool->m_prev)
		pool->m_prev->m_next = pool->m_next;
	if (pool == m_freeList)

		m_freeList = pool->m_next;

}




void* TPoolList::Alloc(TPool* pool) // NONMATCHING: free index update scheduling differs

{
	void* p = pool->Alloc();
	if (pool->m_freeIndex == -1)
		RemovePool(pool);
	return p;
}








bool TPoolList::Free(TPool* pool, void* p) // NONMATCHING: free list insertion and index calculation scheduling differ
{

	if (pool->Free(p))
		pool->Add(m_freeList);

	return pool->m_allocsUsed == 0;
}





TPool* TPoolManager::AllocPool(TPoolList* poolList, unsigned int top) // NONMATCHING: pool index initialization loop emits fewer instructions

{
	TPool* newPool;
	if (m_pmfreeList)
	{

		newPool = m_pmfreeList;
		newPool->Remove(m_pmfreeList);
	}
	else
	{
		if (m_top + m_poolSize > top)
			return 0;


		newPool = (TPool*)m_top;
		m_top += m_poolSize;
	}

	newPool->Add(poolList->m_freeList);

	newPool->Init(poolList->m_allocSize, m_poolSize);

	return newPool;
}







void TPoolManager::AddPoolToFreeList(TPool* pool)
{
	if ((unsigned int)pool + m_poolSize == m_top)
	{
		m_top = (unsigned int)pool;
	}

	else
	{
		if (m_pmfreeList)
			m_pmfreeList->m_prev = pool;
		pool->m_next = m_pmfreeList;
		pool->m_prev = 0;

		m_pmfreeList = pool;
	}
}























void TPoolManager::Init(unsigned int base, unsigned int poolSize, unsigned short* allocSizeList, TLargeManager& large) // NONMATCHING: large block allocation inlines rounding and padding
{
	m_pmfreeList = 0;
	m_poolSize = poolSize;
	m_allocSizeNum = 0;
	m_largestAllocSize = 0;
	m_allocSizeLookupTable = 0;


	if (poolSize)

		m_top = (base + poolSize - 1) & ~(poolSize - 1);
	else
		m_top = base;


	if (!poolSize || !allocSizeList)
		return;

	unsigned short* p = allocSizeList;
	while (*p)
	{
		++m_allocSizeNum;
		if (*p > m_largestAllocSize)
			m_largestAllocSize = *p;
		++p;
	}

	if (m_allocSizeNum > 0)
	{

		m_allocSizeLookupTable = (unsigned short*)large.Alloc(m_largestAllocSize * sizeof(unsigned short), m_top);

		p = allocSizeList;
		unsigned short* b = m_allocSizeLookupTable;
		unsigned short index = 0;
		for (unsigned short i = 1; i < m_largestAllocSize + 1; ++i)
		{
			*b++ = index;
			if (i == *p)
			{
				++index;
				++p;
			}
		}

		m_poolList = (TPoolList*)large.Alloc(m_allocSizeNum * sizeof(TPoolList), m_top);


		for (unsigned int i = 0; i < m_allocSizeNum; ++i)
		{
			m_poolList[i].m_freeList = 0;
			m_poolList[i].m_allocSize = *allocSizeList++;
		}
	}

}






TPoolList* TPoolManager::GetPoolListFromSize(unsigned int size)
{
	if (size > m_largestAllocSize)
	{

		return 0;
	}


	unsigned short index = m_allocSizeLookupTable[size - 1];




	if (index >= m_allocSizeNum) return 0;

	return &m_poolList[index];


}






































































void TLargeAlloc::Init(unsigned int size, TLargeAlloc* prev, TLargeAlloc* next)
{
	m_size = size;
	m_prev = prev;

	if (next)
		next->m_prev = this;
	m_prevFree = 0;
	m_nextFree = 0;
}





void TLargeAlloc::RemoveFromList()
{
	TLargeAlloc* next = GetNext();
	if (m_prev)
		m_prev->m_size += m_size;

	if (next)
		next->m_prev = m_prev;
}



void TLargeAlloc::RemoveFromFreeList()

{

	if (m_prevFree)
		m_prevFree->m_nextFree = m_nextFree;
	if (m_nextFree)
		m_nextFree->m_prevFree = m_prevFree;
	m_prevFree = m_nextFree = 0;
}






TLargeAlloc* TLargeAlloc::SplitFreeBlock(unsigned int size) {
	TLargeAlloc* next = GetNext();

	m_size -= size;
	TLargeAlloc* alloc = GetNext();

	alloc->Init(size, this, next);
	return alloc;
}























































void TLargeManager::AddToFreeList(TLargeAlloc* alloc) { // NONMATCHING: coalescing inlines GetNext and RemoveFromList too early
	alloc->AddToFreeList(m_freeList);
	if (alloc == m_list)
	{


		alloc->RemoveFromList();
		alloc->RemoveFromFreeList();
		m_list = alloc->GetNext();
	}
}
