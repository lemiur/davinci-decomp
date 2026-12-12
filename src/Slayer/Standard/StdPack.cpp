#include "StdPack.h"
#include "stdMemory.h"

inline int TPackFile::GetIndex(const char* fileName)
{
	int low = 0;
	int high = GetHeader()->m_count - 1;
	while (low <= high)
	{
		int mid = low + ((high - low) >> 1);
		int cmp = StrICmp(fileName, GetName(mid));
		if (cmp == 0)
			return mid;
		if (cmp > 0)
			low = mid + 1;
		else
			high = mid - 1;
	}
	return -1;
}



















void* TPackFile::GetData(const char* fileName)
{
	int index = GetIndex(fileName);
	if (index == -1)
		return 0;

	return GetData(static_cast<unsigned int>(index));
}







void TPackFile::Verify() { }
