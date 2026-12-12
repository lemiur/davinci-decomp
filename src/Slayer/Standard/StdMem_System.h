#ifndef STDMEM_SYSTEM_H
#define STDMEM_SYSTEM_H





















void* _Allocate(unsigned int size) // NONMATCHING: graceful allocation failure branch has extra jump
{



	if (IStandard->base.m_pMemoryPool)
		return IStandard->base.m_pMemoryPool->Allocate(size, 16);






























	void* pData = Heap_Alloc(size);
	if (!pData && s_state.gracefulOutOfMemory) return 0;




	if (!pData)
	{
		char buf[128];
		int allocated, remaining;


		GlobalMemory(&allocated, &remaining);
		sprintf(buf, "Out of memory attempting to alloc %d bytes (%.2f avail, %.2f alloc) (file %s, line %d)",
			size, remaining / 1048576.0f, allocated / 1048576.0f, __allocFile, __allocLine);






		IStandard->base.pAbort(buf);
	}

	int alloc, remaining;


	GlobalMemory(&alloc, &remaining);
	if (alloc > g_memoryPeakAllocation)
		g_memoryPeakAllocation = alloc;







	return pData;
}



















































































void _Free(void* pData)
{
	if (!pData)
		return;

	if (TTrivialMemoryPool::IsAllocationManaged((unsigned int)pData))
		return;





















	Heap_Free(pData);



}






void _Verify(const char*, int) { }


void _Verify_Ext(const char*, int, const char*, int) { }





void _QueryRefinementCategory(short, short, bool (*)(int, short)) { }


void _QueryRefinementCategory_Extended(short, short, bool (*)(int, short, const char*, int)) { }

TMemoryCategory* _QueryCategory(int& debugBytesPerAlloc)
{
	debugBytesPerAlloc = 0;
	return 0;
}


TMemoryCategory* _QueryCurrentCategory()
{
	return 0; }

#endif
