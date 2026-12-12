// StdTrivialMemoryPool.cpp -- streaming allocations and trailing archive data
#include "StdTrivialMemoryPool.h"
#include "StdSimple.h"
#include "StdString.h"

TTrivialMemoryPool* TTrivialMemoryPool::s_dInstances[16];
unsigned int TTrivialMemoryPool::s_dBoundedMemory[16][2];
unsigned int TTrivialMemoryPool::s_nBoundedMemory;
bool TTrivialMemoryPool::s_measurePeak;
bool TTrivialMemoryPool::s_forceDelete;
bool TTrivialMemoryPool::s_dMeasureIsDouble[32];
unsigned int TTrivialMemoryPool::s_dMeasureBytes[32];
int TTrivialMemoryPool::s_iMaxMeasureSegment = -1;

inline void TTrivialMemoryPool::ValidateNode(TAllocationNode* node)
{
	if (m_pStartTrailingBuffer && reinterpret_cast<unsigned char*>(node + 1) > m_pStartTrailingBuffer)
	{
		IStandard->base.m_pMemoryPool = 0;
		IStandard->base.pAbort(*TString("Streaming segment %d error.  Allocation node can't be validated.", m_userData));
	}
}














void TTrivialMemoryPool::MeasureMemory(TTrivialMemoryPool* pPool, int iSegment) // NONMATCHING: chain peak calculation reuses m_pChainNext across tests
{
	static bool initialized = false;
	if (!initialized)
	{
		initialized = true;
		MemSet(s_dMeasureIsDouble, 0, sizeof(s_dMeasureIsDouble));
		MemSet(s_dMeasureBytes, 0, sizeof(s_dMeasureBytes));
	}

	unsigned int bytes = pPool->m_pChainNext ? pPool->m_overview.m_measurePeakUsed + pPool->m_pChainNext->m_overview.m_measurePeakUsed : pPool->m_overview.m_measurePeakUsed;
	if (pPool->m_pChainNext)
	{
		s_dMeasureIsDouble[iSegment] = true;
	}
	s_dMeasureBytes[iSegment] = bytes;

	if (iSegment > s_iMaxMeasureSegment)
		s_iMaxMeasureSegment = iSegment;
}



































































































void TTrivialMemoryPool::MeasureMemory_Output(const TString&, bool) { }




TTrivialMemoryPool::TTrivialMemoryPool(int uniqueIdentifierIndex, unsigned int absoluteLimit, unsigned int monitoredLimit)
{


	m_overview.m_uniqueIdentifier = uniqueIdentifierIndex;
	m_overview.m_absoluteLimit = absoluteLimit;
	m_overview.m_monitoredLimit = monitoredLimit;
	m_overview.m_preAssignedAddress = IStandard->base.PhysicalMem_Allocate(m_overview.m_absoluteLimit, "StdTrivialMemoryPool.cpp", __LINE__, PHYSICAL_MEMORY_DEFAULT);
	m_overview.m_ownedMemory = true;
	m_initialized = false;
	m_trailingBufferSize = 0;
}


TTrivialMemoryPool::TTrivialMemoryPool(int uniqueIdentifierIndex, void* pBaseAddress, void* pTopAddress, unsigned int monitoredLimit)
{
	m_overview.m_uniqueIdentifier = uniqueIdentifierIndex;
	m_overview.m_absoluteLimit = static_cast<char*>(pTopAddress) - static_cast<char*>(pBaseAddress);
	m_overview.m_monitoredLimit = monitoredLimit;


	m_overview.m_preAssignedAddress = pBaseAddress;
	m_overview.m_ownedMemory = false;
	m_initialized = false;
	m_trailingBufferSize = 0;
}


TTrivialMemoryPool::~TTrivialMemoryPool()
{
	UnInit();
}


void TTrivialMemoryPool::Init() // NONMATCHING: Reset called instead of expanded
{
	if (m_initialized) return;


	m_initialized = true;
	s_forceDelete = false;

	m_pRawBlock = m_overview.m_preAssignedAddress;

	m_userData = -1;
	m_pChainNext = 0;

	Reset();


	s_dBoundedMemory[s_nBoundedMemory][0] = reinterpret_cast<unsigned int>(m_pRawBlock);
	s_dBoundedMemory[s_nBoundedMemory][1] = reinterpret_cast<unsigned int>(m_pRawBlock) + m_overview.m_absoluteLimit;
	s_dInstances[s_nBoundedMemory] = this;
	++s_nBoundedMemory;
}


void TTrivialMemoryPool::UnInit() // NONMATCHING: Reset called instead of expanded
{
	if (!m_initialized)
		return;

	Reset();

	m_initialized = false;



	s_forceDelete = true;

	if (m_overview.m_ownedMemory)
		IStandard->base.PhysicalMem_Free(m_pRawBlock);


	for (int i = 0; i < s_nBoundedMemory; ++i)
	{
		if (s_dBoundedMemory[i][0] == reinterpret_cast<unsigned int>(m_pRawBlock))
		{
			--s_nBoundedMemory;
			for (; i < s_nBoundedMemory; ++i)
			{
				s_dBoundedMemory[i][0] = s_dBoundedMemory[i + 1][0];
				s_dBoundedMemory[i][1] = s_dBoundedMemory[i + 1][1];
				s_dInstances[i] = s_dInstances[i + 1];
			}
		}
	}

	s_forceDelete = false;
}



void TTrivialMemoryPool::BeginAsset(const char* pName, bool lookForRepeats) // NONMATCHING: repeat lookup and current asset branch code differ
{



	if (lookForRepeats)
	{
		for (int i = m_nAsset - 1; i >= 0; --i)
		{
			if (StrCmp(m_dAsset[i].m_pName, pName) == 0)
			{
				m_pCurrentAsset = &m_dAsset[i];
				break;
			}
		}
	}

	if (!m_pCurrentAsset)
	{

		m_pCurrentAsset = &m_dAsset[m_nAsset++];
		m_pCurrentAsset->Init(pName);
	}
}






void TTrivialMemoryPool::EndAsset() { m_pCurrentAsset = 0; }


void* TTrivialMemoryPool::Allocate(unsigned int size, int alignment) // NONMATCHING: alignment and free block split scheduling differ
{





	unsigned int maskForZero = alignment - 1;

	int allocationSize = (size + alignment - 1) & ~maskForZero;

	TAllocationNode* pScan;
	for (pScan = m_pFreeList; pScan; pScan = pScan->m_pNext)
	{
		if (pScan->m_size < allocationSize || (reinterpret_cast<unsigned int>(pScan) & maskForZero))
			continue;

		if (pScan->m_size == allocationSize)
		{

			if (pScan->m_pPrev)
				pScan->m_pPrev->m_pNext = pScan->m_pNext;
			else
				m_pFreeList = pScan->m_pNext;

			if (pScan->m_pNext)
				pScan->m_pNext->m_pPrev = pScan->m_pPrev;

			InitializeMemory(pScan, size, allocationSize);
			return pScan;
		}



		TAllocationNode* pNewTarget = reinterpret_cast<TAllocationNode*>(reinterpret_cast<unsigned char*>(pScan) + allocationSize);

		pNewTarget->m_pPrev = pScan->m_pPrev;
		pNewTarget->m_pNext = pScan->m_pNext;
		pNewTarget->m_size = pScan->m_size - allocationSize;

		if (pScan->m_pPrev)
			pScan->m_pPrev->m_pNext = pNewTarget;
		else
			m_pFreeList = pNewTarget;

		if (pScan->m_pNext)
			pScan->m_pNext->m_pPrev = pNewTarget;

		InitializeMemory(pScan, size, allocationSize);

		ValidateNode(pNewTarget);
		return pScan;
	}









	for (pScan = m_pFreeList; pScan; pScan = pScan->m_pNext)
	{
		unsigned int offset;
		unsigned int mustStartAt;

		mustStartAt = (reinterpret_cast<unsigned int>(pScan) + alignment - 1) & ~maskForZero;

		offset = mustStartAt - reinterpret_cast<unsigned int>(pScan);
		if (!offset)
			continue;

		if (reinterpret_cast<unsigned int>(pScan) + pScan->m_size == mustStartAt + allocationSize)
		{
			void* pReturn = reinterpret_cast<void*>(mustStartAt);
			pScan->m_size -= allocationSize;

			InitializeMemory(pReturn, size, allocationSize);
			return pReturn;
		}
		if (mustStartAt + allocationSize < reinterpret_cast<unsigned int>(pScan) + pScan->m_size)
		{
			TAllocationNode* pNewNode = reinterpret_cast<TAllocationNode*>(mustStartAt + allocationSize);

			pNewNode->m_pPrev = pScan;
			pNewNode->m_pNext = pScan->m_pNext;
			if (pNewNode->m_pNext)
				pNewNode->m_pNext->m_pPrev = pNewNode;

			pScan->m_pNext = pNewNode;

			pNewNode->m_size = reinterpret_cast<unsigned int>(pScan) + pScan->m_size - (mustStartAt + allocationSize);
			pScan->m_size = offset;






			void* pReturn = reinterpret_cast<void*>(mustStartAt);
			InitializeMemory(pReturn, size, allocationSize);

			ValidateNode(pNewNode);

			return pReturn;
		}
	}




	if (m_pChainNext)
	{

		m_pChainNext->BeginAsset(m_pCurrentAsset->m_pName, true);

		void* pData = m_pChainNext->Allocate(size, alignment);
		m_pChainNext->EndAsset();
		return pData;
	}

	IStandard->base.pAbort(*TString("Fixed memory pool %d could not accomodate an allocation request of size %d, alignment %d (total seg size is %d bytes, only %d available)", m_overview.m_uniqueIdentifier, size, alignment, m_overview.m_absoluteLimit, m_overview.m_bytesAvail));
	return 0;
}





















void* TTrivialMemoryPool::AssignMarkedTrailingBufferForSerialize(int bytes)
{


	if (bytes > m_overview.m_monitoredLimit)
		IStandard->base.pAbort(*TString("You have a single-block file serialize of %d bytes, but the limit is only %d bytes!  You must reduce your sector poly count, instance lighting, or lightmap memory to fit...", bytes, m_overview.m_monitoredLimit));

	if (m_pChainNext)
		return m_pChainNext->AssignMarkedTrailingBufferForSerialize(bytes);

	m_pStartTrailingBuffer = static_cast<unsigned char*>(m_pRawBlock) + m_overview.m_absoluteLimit - bytes;
	m_trailingBufferBytesRead = 0;
	m_trailingBufferSize = bytes;

	for (TAllocationNode* pScan = m_pFreeList; pScan; pScan = pScan->m_pNext)
	{
		if (reinterpret_cast<unsigned char*>(pScan + 1) > m_pStartTrailingBuffer)
		{
			IStandard->base.pAbort(*TString("Out of streaming segment memory in segment %d, as we have free-blocks overlapping the trailing buffer.\nTrailingBufferSize=%d\nBytes available=%d\n", m_userData, bytes, m_overview.m_bytesAvail));
		}



	}

	return m_pStartTrailingBuffer;
}




















inline void TTrivialMemoryPool::Reset()
{
	m_overview.Reset();




	ClearTrailingBuffer();

	m_pFreeList = static_cast<TAllocationNode*>(m_pRawBlock);
	m_pFreeList->m_size = m_overview.m_absoluteLimit;
	m_pFreeList->m_pNext = m_pFreeList->m_pPrev = 0;

	m_pCurrentAsset = 0;
	m_nAsset = 0;





}






























































































void TTrivialMemoryPool::InitializeMemory(void* pData, int size, int sizeIncludingAlignment)
{
	if (m_pStartTrailingBuffer && static_cast<unsigned char*>(pData) + size > m_pStartTrailingBuffer)
	{
		IStandard->base.m_pMemoryPool = 0;
		IStandard->base.pAbort(*TString("Streaming segment %d error.  During load, it is requesting an allocation size of %d, and this is overrunning memory via the 'TrailingBuffer' scheme by %d bytes (size of trailing buffer = %d bytes).  Report to Nathan.", m_userData, size, static_cast<unsigned char*>(pData) + size - m_pStartTrailingBuffer, m_trailingBufferSize));
	}

	unsigned int bytesUsed = static_cast<unsigned char*>(pData) - static_cast<unsigned char*>(m_pRawBlock) + size;
	if (bytesUsed > m_overview.m_monitoredLimit)
	{

		m_overview.m_limitViolated = true;
	}

	m_overview.m_bytesUsed += size;
	m_overview.m_bytesUsed_IncludingAlignment += sizeIncludingAlignment;
	m_overview.m_bytesAvail -= sizeIncludingAlignment;
	++m_overview.m_allocations;

	if (s_measurePeak)
	{

		bytesUsed = m_overview.m_bytesUsed_IncludingAlignment;
		bytesUsed += m_trailingBufferSize;
		if (bytesUsed > m_overview.m_measurePeakUsed)
			m_overview.m_measurePeakUsed = bytesUsed;
	}

	++m_pCurrentAsset->m_totalAllocations;
	m_pCurrentAsset->m_totalBytes += size;





}





















TArchiveMemoryPoolTrailingBlock::TArchiveMemoryPoolTrailingBlock() // NONMATCHING: needs TArchive constructor and virtual slots in StdArchive.h
{
}
TArchiveMemoryPoolTrailingBlock::~TArchiveMemoryPoolTrailingBlock() // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
{
}
void TArchiveMemoryPoolTrailingBlock::Init(TTrivialMemoryPool* pPool, int bytes)
{
	if (pPool->m_pChainNext)
		pPool = pPool->m_pChainNext;

	m_size = bytes;
	m_pos = 0;
	m_pPool = pPool;
	m_pSource = static_cast<unsigned char*>(pPool->AssignMarkedTrailingBufferForSerialize(bytes));
}



void* TArchiveMemoryPoolTrailingBlock::GetStartBuffer() { return m_pSource; }
void TArchiveMemoryPoolTrailingBlock::Done()
{
	m_pPool->ClearTrailingBuffer();
	m_pSource = 0;
}
TArchive& TArchiveMemoryPoolTrailingBlock::operator<<(bool& b) // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
{
	unsigned int v;
	MemCpy(&v, m_pSource, sizeof(v));
	m_pSource += sizeof(v);
	m_pPool->AdvanceTrailingBuffer(sizeof(v));
	m_pos += sizeof(v);
	b = v != 0;
	return *this;
}
void TArchiveMemoryPoolTrailingBlock::Serialize(void* pBuffer, int len) // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
{
	MemCpy(pBuffer, m_pSource, len);
	m_pSource += len;
	m_pos += len;
	m_pPool->AdvanceTrailingBuffer(len);
}

bool TArchiveMemoryPoolTrailingBlock::SeekPosition(int offset) // MATCH-PENDING: R13, needs TArchive virtual order in StdArchive.h
{
	int ahead = offset - m_pos;

	m_pos += ahead;
	m_pSource += ahead;
	m_pPool->AdvanceTrailingBuffer(ahead);
	return true;
}
