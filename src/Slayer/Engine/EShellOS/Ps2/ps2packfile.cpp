#include "ps2main.h"
#include "StdString.h"
#include "ps2StdFile.h"
#include <libcdvd.h>

TString* pPS2DiskPakFile;
int ps2PakFileLSN[10];

void ConstructPS2FilePakHashTable(const char* filename);





















// void InitDiskPakSystem() // NONMATCHING: needs TString constructors, destructor, Set and ToUpper in StdString.h
// {
// 	sceCdlFILE cdFileInfo;
// 	TString gamePakName(PS2BOOTPARAMS::diskPakFile);
// 	TString gameHashName(PS2BOOTPARAMS::diskPakHashFile);

// 	gamePakName.ToUpper();
// 	gameHashName.ToUpper();

// 	pPS2DiskPakFile = new TString(gamePakName);


// 	TString ps2DiskPakHashFileName;

// 	ps2DiskPakHashFileName.Set("cdrom0:\\%sENGINE\\%s;1", "", gameHashName.pData);



// 	int* pCurrLSN = ps2PakFileLSN;
// 	for (unsigned int i = 0; i < 10; ++i)
// 	{
// 		*pCurrLSN++ = -1;
// 	}

// 	pCurrLSN = ps2PakFileLSN;

// 	for (unsigned int i = 0; i < 10; ++i)
// 	{
// 		TString ps2DiskPakFileName("\\%sENGINE\\%s_%d.%s;1", "", gamePakName.pData, i, "PK2");
// 		if (!sceCdSearchFile(&cdFileInfo, ps2DiskPakFileName.pData))
// 		{
// 			break;
// 		}
// 		*pCurrLSN++ = cdFileInfo.lsn;
// 	}




// 	ConstructPS2FilePakHashTable(ps2DiskPakHashFileName.pData);


// }
