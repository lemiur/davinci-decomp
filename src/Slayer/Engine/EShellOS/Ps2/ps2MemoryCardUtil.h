#ifndef PS2MEMORYCARDUTIL_H
#define PS2MEMORYCARDUTIL_H

#include "ps2MemoryCard.h"
#include "StdString.h"

extern "C"
{
	extern unsigned char Icon_start[];
	extern unsigned char Icon_end[];
}

bool SetupPS2Dir(TMemCardManager* pManager, unsigned int port, TString directoryName, TString iconTitle, int iconTitleBreak);
bool PostSetupPS2Dir(TMemCardManager* pManager, unsigned int port, TString directoryName, TString iconTitle, int iconTitleBreak);

#endif
