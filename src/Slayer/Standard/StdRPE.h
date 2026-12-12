#ifndef STDRPE_H
#define STDRPE_H

#include "StdDynArray.h"

class TString;

namespace TResourcePack
{
	class TIndexHeader
	{
	public:
		unsigned int version;
		unsigned int entryCount;
		unsigned char pad[24]; // DWARF: TIndexHeader::pad occupies bytes 8 through 31.
	};

	class TIndexEntry
	{
	public:
		char name[32];
		unsigned int fileOffset;
		unsigned int length;
		unsigned int timeAndDate;
	};

	bool ReadIndex(const TString& file, TArray<TIndexEntry>& dRes);
}

#endif
