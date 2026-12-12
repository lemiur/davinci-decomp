#ifndef STDHEAP_H
#define STDHEAP_H
unsigned int Heap_GetAllocated();
unsigned int Heap_GetAvailable();
unsigned int Heap_GetPtrSize(void* ptr);
void* Heap_Alloc(unsigned int size);
void Heap_Free(void* ptr);
void* _memAlignAlloc(unsigned int size, unsigned int alignments);
class TLargeManager;
class TPool
{
public:
	TPool* m_prev;
	TPool* m_next;
	short* m_freeIndexData;
	unsigned int m_allocData;
	unsigned short m_numAllocs;
	unsigned short m_allocSize;
	unsigned short m_allocsUsed;
	short m_freeIndex;
	void ResetAllocations(unsigned int poolSize, unsigned short allocSize)
	{
		m_freeIndex = 0;
		m_allocData = (unsigned int)this + poolSize - m_numAllocs * allocSize;
	}

	void Init(unsigned int poolSize, unsigned short allocSize)
	{
		m_allocSize = allocSize;
		m_allocsUsed = 0;
		if (allocSize)
		{
			m_numAllocs = (poolSize - sizeof(TPool)) / (allocSize + sizeof(short));
			m_numAllocs &= ~1;
			m_freeIndexData = (short*)(this + 1);
			short* p = m_freeIndexData;
			for (short i = 1; i < m_numAllocs; ++i)
				*p++ = i;
			*p = -1;
			ResetAllocations(poolSize, allocSize);
		}
		else
		{
			m_numAllocs = 0;
			m_freeIndexData = 0;
			ResetAllocations(poolSize, allocSize);
		}
	}

	void Remove(TPool*& head)
	{
		if (m_next)
			m_next->m_prev = m_prev;
		if (m_prev)
			m_prev->m_next = m_next;
		if (this == head)
			head = m_next;
	}

	void Add(TPool*& head)
	{
		if (head)
			head->m_prev = this;
		m_next = head;
		m_prev = 0;
		head = this;
	}

	void* Alloc()
	{
		void* p = (void*)(m_allocData + m_freeIndex * m_allocSize);
		m_freeIndex = m_freeIndexData[m_freeIndex];
		++m_allocsUsed;
		return p;
	}

	void Free(void* p)
	{
		unsigned short index = ((unsigned int)p - m_allocData) / m_allocSize;
		m_freeIndexData[index] = m_freeIndex;
		m_freeIndex = index;
		--m_allocsUsed;
	}
};

class TPoolList
{
public:
	TPool* m_freeList;
	unsigned short m_allocSize;
	unsigned short pad; // DWARF: unsigned short pad at +0x6 in TPoolList.
	void RemovePool(TPool* pool);
	bool Free(TPool* pool, void* p);
	void* Alloc(TPool* pool);
};

class TPoolManager
{
public:
	TPoolList* m_poolList;
	TPool* m_pmfreeList;
	unsigned short* m_allocSizeLookupTable;
	unsigned int m_top;
	unsigned short m_allocSizeNum;
	unsigned short m_largestAllocSize;
	unsigned short m_poolSize;
	unsigned short pad; // DWARF: unsigned short pad at +0x16 in TPoolManager.
	void Init(unsigned int base, unsigned int poolSize, unsigned short* allocSizeList, TLargeManager& large);
	void AddPoolToFreeList(TPool* pool);
	TPoolList* GetPoolListFromSize(unsigned int size);
	TPool* AllocPool(TPoolList* poolList, unsigned int top);

	TPool* GetPool(void* p)
	{
		return (TPool*)((unsigned int)p & ~(m_poolSize - 1));
	}

	void Free(void* p)
	{
		TPool* pool = GetPool(p);
		TPoolList* list = GetPoolListFromSize(pool->m_allocSize);
		if (list->Free(pool, p) && list->m_freeList)
		{
			list->RemovePool(pool);
			AddPoolToFreeList(pool);
		}
	}

	void* Alloc(unsigned int size, unsigned int top)
	{
		TPoolList* list = GetPoolListFromSize(size);
		TPool* pool = list->m_freeList;
		if (!pool)
		{
			pool = AllocPool(list, top);
			if (!pool)
				return 0;
		}
		return list->Alloc(pool);
	}
};

class TLargeAlloc
{
public:
	unsigned int m_size;
	TLargeAlloc* m_prev;
	TLargeAlloc* m_prevFree;
	TLargeAlloc* m_nextFree;

	void Init(unsigned int size, TLargeAlloc* prev, TLargeAlloc* next);
	TLargeAlloc* SplitFreeBlock(unsigned int size);
	void RemoveFromFreeList();
	void RemoveFromList();

	TLargeAlloc* GetStart()
	{
		TLargeAlloc* p = this;
		while (p->m_size == 0)
			--p;
		return p;
	}


	bool IsFree() { return m_prevFree != 0; } // NONMATCHING: inlined in coalescing, no standalone copy

	void AddToFreeList(TLargeAlloc* head)
	{
		TLargeAlloc* next = GetNext();
		if (next->IsFree())
		{
			next->RemoveFromList();
			next->RemoveFromFreeList();
		}
		TLargeAlloc* alloc = this;
		if (m_prev && m_prev->IsFree())
		{
			RemoveFromList();
			alloc = m_prev;
			alloc->RemoveFromFreeList();
		}
		alloc->Insert(head);
	}
	TLargeAlloc* GetNext() { return (TLargeAlloc*)((unsigned int)GetStart() + m_size); } // NONMATCHING: inlined in coalescing, no standalone copy




	TLargeAlloc* Pad(int numPad) // NONMATCHING: inlined into alignment, no standalone copy
	{
		TLargeAlloc* pointer = this;
		while (numPad > 0) {
			pointer->m_size = 0;
			--numPad;
			++pointer;
		}

		return pointer;
	}
	void Insert(TLargeAlloc* head)
	{
		m_prevFree = head;
		m_nextFree = head->m_nextFree;
		if (m_nextFree)
			m_nextFree->m_prevFree = this;
		head->m_nextFree = this;
	}
	void* Align(unsigned int alignments)
	{
		unsigned int addr = (unsigned int)(this + 1);
		unsigned int mask = alignments - 1;
		return ((TLargeAlloc*)addr)->Pad((((addr + mask) & ~mask) - addr) / sizeof(TLargeAlloc));
	}
};
class TLargeManager
{
public:
	TLargeAlloc* m_list;
	TLargeAlloc* m_freeList;
	unsigned int m_smallestSize;
	unsigned int m_allocated;
	void AddToFreeList(TLargeAlloc* alloc);
	void* Alloc(unsigned int size, unsigned int base, unsigned int alignments = 16);
	void Free(void* p)
	{
		TLargeAlloc* alloc = (TLargeAlloc*)GetPointer(p);
		m_allocated -= alloc->m_size;
		AddToFreeList(alloc);
	}

	void* GetPointer(void* p) // NONMATCHING: inlined in Free, no standalone copy
	{
		return ((TLargeAlloc*)p - 1)->GetStart();


	}







	unsigned int RoundSize(unsigned int size, unsigned int alignments) { return (size + (alignments - 1)) & ~(alignments - 1); } // NONMATCHING: inlined into allocation, no standalone copy

	void Init(unsigned int top)
	{
		m_smallestSize = 8;
		m_list = (TLargeAlloc*)(top & ~15) - 1;
		m_freeList = m_list;
		TLargeAlloc* head = m_list;
		head->m_size = 0;
		head->m_prev = 0;
		head->m_prevFree = 0;
		head->m_nextFree = 0;
		m_allocated = sizeof(TLargeAlloc);
	}
};

class THeap
{
public:
	unsigned int m_base;
	unsigned int m_top;
	unsigned int m_poolSize;
	TPoolManager m_pool;
	TLargeManager m_large;
	unsigned int m_HeapSize;
	bool m_valid;
	static unsigned int s_peakAllocation;
	static bool s_bBestFit;
	void Free(void* p);
	void* Alloc(unsigned int size);
	void* MemAlignAlloc(unsigned int size, unsigned int alignments);
	unsigned int GetUnusedSize();
	void Init(unsigned int base, unsigned int top, unsigned int poolSize, unsigned short* allocSizeList);










	~THeap() {} // NONMATCHING: operator delete inlined into destructor

	unsigned int GetAllocated()
	{
		if (!m_valid)
			return 0;
		unsigned int poolSize = m_pool.m_top - m_base;
		return poolSize + m_large.m_allocated;
	}

	unsigned int GetAvailable()
	{
		if (!m_valid)
			return 0;
		return m_top - m_base - GetAllocated();
	}

	bool IsInHeap(void* ptr)
	{
		return (unsigned int)ptr < m_top && (unsigned int)ptr >= m_base;
	}

	unsigned int GetPtrSize(void* ptr)
	{
		if (!ptr)
			return 0;
		if (!m_valid)
			return 0;
		if ((unsigned int)ptr < (unsigned int)m_large.m_list)
			return m_pool.GetPool(ptr)->m_allocSize;
		return ((TLargeAlloc*)m_large.GetPointer(ptr))->m_size;
	}
};

extern THeap g_Heap;
extern THeap g_ReserveHeap;
inline void* TLargeManager::Alloc(unsigned int size, unsigned int base, unsigned int alignments)
{
	size = RoundSize(size, alignments) + (alignments & ~(sizeof(TLargeAlloc) - 1));
	TLargeAlloc* alloc = m_freeList->m_nextFree;
	if (THeap::s_bBestFit)
	{
		TLargeAlloc* best = 0;
		for (; alloc; alloc = alloc->m_nextFree)
		{
			if (alloc->m_size < size)
				continue;
			if (alloc->m_size - size <= 64)
			{
				m_allocated += alloc->m_size;
				alloc->RemoveFromFreeList();
				return alloc->Align(alignments);
			}
			if (!best || alloc->m_size < best->m_size)
				best = alloc;
		}
		if (best)
		{
			m_allocated += size;
			return best->SplitFreeBlock(size)->Align(alignments);
		}
	}
	else
	{
		for (; alloc; alloc = alloc->m_nextFree)
		{
			if (alloc->m_size < size)
				continue;
			if (alloc->m_size - size < m_smallestSize)
			{
				m_allocated += alloc->m_size;
				alloc->RemoveFromFreeList();
				return alloc->Align(alignments);
			}
			m_allocated += size;
			return alloc->SplitFreeBlock(size)->Align(alignments);
		}
	}

	if (base + size < (unsigned int)m_list)
	{
		alloc = (TLargeAlloc*)((unsigned int)m_list - size);
		m_allocated += size;
		alloc->Init(size, 0, m_list);
		m_list = alloc;
		return alloc->Align(alignments);
	}
	return 0;
}
#endif

