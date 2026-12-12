#include "ps2main.h"
#include "StdString.h"
#include "ps2StdFile.h"
#include <libcdvd.h>
enum { MAX_DISK_PAK_FILES = 10 };
TString* pPS2DiskPakFile;
int ps2PakFileLSN[MAX_DISK_PAK_FILES];

void ConstructPS2FilePakHashTable(const char* filename);




















// InitDiskPakSystem -- Cache the starting sectors up to the first absent pack.
void InitDiskPakSystem()
{
	sceCdlFILE cdFileInfo;
	TString gamePakName(PS2BOOTPARAMS::diskPakFile);
	TString gameHashName(PS2BOOTPARAMS::diskPakHashFile);

	gamePakName.ToUpper();
	gameHashName.ToUpper();

	pPS2DiskPakFile = new TString(gamePakName);


	TString ps2DiskPakHashFileName;

	ps2DiskPakHashFileName.Set("cdrom0:\\%sENGINE\\%s;1", "", gameHashName.pData);



	int* pCurrLSN = ps2PakFileLSN;
	for (unsigned int i = 0; i < MAX_DISK_PAK_FILES; ++i, ++pCurrLSN)
	{
		*pCurrLSN = -1;
	}

	pCurrLSN = ps2PakFileLSN;

	for (unsigned int i = 0; i < MAX_DISK_PAK_FILES; ++i, ++pCurrLSN)
	{
		TString ps2DiskPakFileName("\\%sENGINE\\%s_%d.%s;1", "", gamePakName.pData, i, "PK2");
		if (!sceCdSearchFile(&cdFileInfo, ps2DiskPakFileName.pData))
		{
			break;
		}
		*pCurrLSN = cdFileInfo.lsn;
	}




	ConstructPS2FilePakHashTable(ps2DiskPakHashFileName.pData);


}
