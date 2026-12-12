#ifndef STDCRCPATHLIST_H
#define STDCRCPATHLIST_H

class TCrc32
{
public:
	unsigned int* crcTable;
	unsigned int generateCrcForString(const char* string, unsigned int crc);
	~TCrc32() { DeinitTable(); }
	void InitTable();
	void DeinitTable()
	{
		if (crcTable)
		{
			delete[] crcTable;
			crcTable = 0;
		}
	}
};

struct _searchListStruct
{
	unsigned int sum;
	char* string;
};

class TCrcPathList : public TCrc32
{
public:
	int numElements;
	int tableSize;
	_searchListStruct* pathList;
	short* sortTable;
	int pathMemUsed;
	int pathMemSaved;
	char nullString[1];
	void CleanUp();
	short AddString(char* string);
	char* GetString(short index);
	int ScanList(unsigned int sum, char* path);
	short InsertList(unsigned int sum, char* path);
	void ExpandTable(int count);



















































































	~TCrcPathList()
	{
		CleanUp();
	}
};
#endif
