#ifndef PS2STDFILE_H
#define PS2STDFILE_H

#include "StdFile.h"
#include "StdString.h"

struct TRefFile
{
	TString name;
	unsigned int attr;
	unsigned int size;
};

// Heap layout until stdheap.h is available.
class THeap
{
public:
	unsigned int m_base;
	unsigned int m_top;
	unsigned int m_poolSize;
	unsigned char unkC[0x28]; // m_pool, m_large
	unsigned int m_HeapSize;
	bool m_valid;
	unsigned int GetUnusedSize();
};

extern THeap g_Heap;
extern TString* pPS2DiskPakFile;
extern int ps2PakFileLSN[10];
extern int gPS2CurrHeadPos;
extern TArray<TPS2PakFileEntryInfo>* pPS2PakFileDirectory;

bool PakFileFind(const char* file, TPS2PakFileEntryInfo& node);

#endif
