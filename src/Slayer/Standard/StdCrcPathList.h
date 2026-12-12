#ifndef STDCRCPATHLIST_H
#define STDCRCPATHLIST_H

class TCrc32
{
public:
	unsigned int* crcTable;

	~TCrc32()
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
























































































	~TCrcPathList()
	{
		CleanUp();
	}
};
#endif
