#include "stdMemory.h"
#include "stdheap.h"













extern "C" void* StdMalloc(unsigned int size)
{
	return size ? new char[size] : 0;






}







extern "C" void* StdRealloc(void* ptr, unsigned int size)
{
	if (!size) return 0; // QUIRK: a zero size leaves ptr allocated.













	void* nptr = new char[size];

	if (ptr)
	{
		unsigned int copySize = Heap_GetPtrSize(ptr);

		if (size < copySize) copySize = size;

		MemCpy(nptr, ptr, copySize);

		operator delete(ptr);
	}

	return nptr;

}















extern "C" char* StdStrDup(const char* str)
{
	if (!str) return 0;


	char* pDst = new char[StrLen(str) + 1];
	StrCpy(pDst, str);
	return pDst;



}

extern "C" void StdFree(void* ptr)
{
	if (ptr)
	{

		operator delete(ptr); // QUIRK: the allocator uses array new but frees through scalar delete.

	}

}
