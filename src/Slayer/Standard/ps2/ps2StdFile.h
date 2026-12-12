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

extern TString* pPS2DiskPakFile;
extern int ps2PakFileLSN[10];
extern int gPS2CurrHeadPos;
extern TArray<TPS2PakFileEntryInfo>* pPS2PakFileDirectory;
bool PakFileFind(const char* file, TPS2PakFileEntryInfo& node);
#endif
