#include "StdCrcPathList.h"
#include "StdSimple.h"
#include "stdMemory.h"

enum { PATHLIST_NOT_FOUND = 0x80000000, PATHLIST_EXPAND_SIZE = 256 };
static const unsigned int CRC32_POLYNOMIAL = 0x04c11db7;

inline void TCrc32::InitTable()
{
	if (crcTable)
		return;
	crcTable = new unsigned int[256];
	for (int i = 0; i < 256; ++i)
	{
		unsigned int crc = i << 24;
		for (int j = 0; j < 8; ++j)
		{
			if (crc & 0x80000000UL)
				crc = (crc << 1) ^ 0x04c11db7UL;
			else
				crc <<= 1;
		}
		crcTable[i] = crc;
	}
}

inline unsigned int TCrc32::generateCrcForString(const char* string, unsigned int crc)
{
	if (!crcTable)
		InitTable();
	while (*string) {
		unsigned int i = ((crc >> 24) ^ *string++) & 0xff;
		crc = (crc << 8) ^ crcTable[i];
	}
	return crc;
}

















void TCrcPathList::CleanUp()
{
	if (pathList)
	{
		for (int a = 0; a < numElements; ++a)
		{
			delete[] pathList[a].string;
		}

		delete[] pathList;
		delete[] sortTable;
		pathList = 0;
		sortTable = 0;
	}











	IStandard->base.SetRoot("");


	DeinitTable();
	numElements = 0;
	tableSize = 0;
	pathMemUsed = 0;
}



inline void TCrcPathList::ExpandTable(int count)
{

	if (!pathList)
	{
		tableSize = 1280;
		pathList = new _searchListStruct[tableSize];
		sortTable = new short[tableSize];
		pathMemUsed = tableSize * (sizeof(_searchListStruct) + sizeof(short));
		pathList[0].sum = 0;
		sortTable[0] = 0;
		return;
	}
	int newSize = tableSize + count;
	_searchListStruct* newList = new _searchListStruct[newSize];
	short* newSortTable = new short[newSize];
	MemCpy(newList, pathList, tableSize * sizeof(_searchListStruct));
	MemCpy(newSortTable, sortTable, tableSize * sizeof(short));
	delete[] pathList;
	delete[] sortTable;
	sortTable = newSortTable;
	pathList = newList;
	tableSize = newSize;
	pathMemUsed += count * (sizeof(_searchListStruct) + sizeof(short));
}

















short TCrcPathList::AddString(char* string)
{
	unsigned int sum = generateCrcForString(string, CRC32_POLYNOMIAL);

	return InsertList(sum, string);
}


int TCrcPathList::ScanList(unsigned int sum, char* path)
{
	int low, high, index;

	if (!numElements) return PATHLIST_NOT_FOUND;

	low = 0;
	high = numElements - 1;
	do
	{

		index = (high + low) >> 1;

		if (sum == pathList[sortTable[index]].sum)
		{

			if (!StrCmp(path, pathList[sortTable[index]].string)) return sortTable[index];


			int i = index - 1;
			while (sum == pathList[sortTable[i]].sum && i--) // BUG: checks the neighbor before the lower bound.
			{
				if (!StrCmp(path, pathList[sortTable[i]].string)) return sortTable[i];
			}


			i = index + 1;
			while (sum == pathList[sortTable[i]].sum && i++ < numElements) // BUG: checks the neighbor before the upper bound.
			{
				if (!StrCmp(path, pathList[sortTable[i]].string)) return sortTable[i];
			}

			return index | PATHLIST_NOT_FOUND;
		}
		if (sum < pathList[sortTable[index]].sum)
		{
			high = index - 1;
		}

		else
			low = index + 1;


	} while (low <= high);

	return index | PATHLIST_NOT_FOUND;
}


short TCrcPathList::InsertList(unsigned int sum, char* path)
{
	int index = ScanList(sum, path);

	if (index >= 0)
	{




		return index;
	}


	index &= ~PATHLIST_NOT_FOUND;


	if (numElements + 1 >= tableSize) ExpandTable(PATHLIST_EXPAND_SIZE);


	if (numElements)
	{

		if (pathList[sortTable[index]].sum < sum) ++index;


		for (int a = numElements; a >= index; --a) sortTable[a + 1] = sortTable[a]; // QUIRK: shifts the spare entry at numElements too.

	}
	int len = StrLen(path) + 1;

	pathMemUsed += len;


	int newIndex = numElements++;
	pathList[newIndex].sum = sum;
	pathList[newIndex].string = new char[len];


	StrCpy(pathList[newIndex].string, path);


	sortTable[index] = newIndex;























	return newIndex;
}







char* TCrcPathList::GetString(short index)
{
	if (index > numElements || index < 0) return nullString; // QUIRK: accepts index equal to numElements.

	return pathList[index].string;
}
