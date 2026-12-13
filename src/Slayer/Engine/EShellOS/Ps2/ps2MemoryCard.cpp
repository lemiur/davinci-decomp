// Memory card files and directories on PS2.
#include "ps2MemoryCard.h"
#include <sifdev.h>
#include <stdio.h>
#include "StdDynArray.h"


enum { BLOCK_SIZE = 1024, MAX_ROOT_ENTRIES = 200 };

#include "stdMemory.h"
#include <libcdvd.h>
#include <libscf.h>


// FromBCD -- Decode one packed decimal field from the console clock.
static inline int FromBCD(unsigned char value)
{
	return (value & 15) + (value >> 4) * 10;
}














// TPS2MemCard::TPS2MemCard
TPS2MemCard::TPS2MemCard()
	: m_bFormatted(false),
	  m_FreeBlocks(0),
	  m_Port(0),
	  m_Slot(0),
	  m_BlockSize(BLOCK_SIZE),
	  m_bValid(false)
{



}





// TPS2MemCard::~TPS2MemCard
TPS2MemCard::~TPS2MemCard()
{
	if (m_pFiles)
		delete[] m_pFiles;
}





// TPS2MemCard::GetBlockSize
int TPS2MemCard::GetBlockSize(MemCardStatus* pStatus)
{
	if (pStatus)
		pStatus->Set(MemCardStatus::kSuccess);

	return BLOCK_SIZE;
}





// TPS2MemCard::Format
MemCardStatus TPS2MemCard::Format()
{
	int r1 = sceMcFormat(m_Port, m_Slot);

	if (r1 < 0)
		return MemCardStatus::kFailure;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	if (s)
		m_bFormatted = true;

	return s;
}





// TPS2MemCard::FormatAsync
bool TPS2MemCard::FormatAsync()
{
	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;


	int r1 = sceMcFormat(m_Port, m_Slot);

	if (r1 < 0)
		return false;


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}





// TPS2MemCard::Unformat
MemCardStatus TPS2MemCard::Unformat()
{
	int r1 = sceMcUnformat(m_Port, m_Slot);

	if (r1 < 0)
		return MemCardStatus::kFailure;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	if (s)
		m_bFormatted = false;

	return s;
}





// TPS2MemCard::UnformatAsync
bool TPS2MemCard::UnformatAsync()
{
	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;

	int r1 = sceMcUnformat(m_Port, m_Slot);

	if (r1 < 0)
		return false;

	pManager->RegisterAsyncFunction(0, &TPS2MemCard::UnformatAsyncCompletionFunc, this);

	return true;
}








// TPS2MemCard::UnformatAsyncCompletionFunc
bool TPS2MemCard::UnformatAsyncCompletionFunc(int) { return true; }





// TPS2MemCard::GetCardId
unsigned int TPS2MemCard::GetCardId()
{

	return GetValid() ? m_uniqueCardId : 0;


}








// TPS2MemCard::SetCardId
void TPS2MemCard::SetCardId(int id) { m_uniqueCardId = id; }






// TPS2MemCard::GetDirectoryList -- Append the root entries to the caller's array.
int TPS2MemCard::GetDirectoryList(TArray<TString>& entries, MemCardStatus* pStatus)
{
	int r2, NumEntries;
	if (pStatus)
		pStatus->Set(MemCardStatus::kFailure);

	sceMcTblGetDir* foundDirectories = new sceMcTblGetDir[MAX_ROOT_ENTRIES];
	int r1 = sceMcGetDir(m_Port, m_Slot, "/*", 0, MAX_ROOT_ENTRIES, foundDirectories);

	if (r1 < 0)
		return 0; // QUIRK: failures leave the directory buffer allocated.





	_SyncWait(r2, NumEntries, true);

	if (r2 != 1)
		return 0;

	if (NumEntries < 0)
		return 0;

	for (int i = 0; i < NumEntries; ++i)
	{

		entries.Add(TString(static_cast<const char*>(foundDirectories[i].EntryName)));
	}

	delete foundDirectories; // QUIRK: __dl follows __nwa.

	if (pStatus)
		pStatus->Set(MemCardStatus::kSuccess);

	return NumEntries;
}





// TPS2MemCard::GetFileList -- Copy the card's directory records into the engine format.
int TPS2MemCard::GetFileList(const char* Name, DirEntryItem* entries, unsigned int MaxEntries, MemCardStatus* pStatus)
{
	int r2, NumEntries;
	MemSet(m_EntryTable, 0, sizeof(m_EntryTable));


	if (pStatus)
		pStatus->Set(MemCardStatus::kFailure);

	if (MaxEntries > PS2_CARD_MAX_ENTRIES)
	{

		printf("Warning: Max Entries for Sony Memory Cards is %d\n", PS2_CARD_MAX_ENTRIES);
		MaxEntries = PS2_CARD_MAX_ENTRIES;
	}

	int r1 = sceMcGetDir(m_Port, m_Slot, Name, 0, MaxEntries, m_EntryTable);

	if (r1 < 0)
		return 0;





	_SyncWait(r2, NumEntries, true);

	if (r2 != 1)
		return 0;

	if (NumEntries < 0)
		return 0;

	for (int i = 0; i < NumEntries; ++i)
	{

		StrCpy(entries[i].Name, m_EntryTable[i].EntryName);


		entries[i].Size = m_EntryTable[i].FileSizeByte;


		if (m_EntryTable[i].AttrFile & sceMcFileAttrSubdir)
			entries[i].Attributes |= ATTR_DIRECTORY; // QUIRK: Only the directory bit is added to the caller's existing flags.


		entries[i].Creation.Year = m_EntryTable[i]._Create.Year;
		entries[i].Creation.Month = m_EntryTable[i]._Create.Month;
		entries[i].Creation.Day = m_EntryTable[i]._Create.Day;
		entries[i].Creation.Hour = m_EntryTable[i]._Create.Hour;
		entries[i].Creation.Minute = m_EntryTable[i]._Create.Min;
		entries[i].Creation.Second = m_EntryTable[i]._Create.Sec;



		entries[i].Modify.Year = m_EntryTable[i]._Modify.Year;
		entries[i].Modify.Month = m_EntryTable[i]._Modify.Month;
		entries[i].Modify.Day = m_EntryTable[i]._Modify.Day;
		entries[i].Modify.Hour = m_EntryTable[i]._Modify.Hour;
		entries[i].Modify.Minute = m_EntryTable[i]._Modify.Min;
		entries[i].Modify.Second = m_EntryTable[i]._Modify.Sec;
	}

	if (pStatus)
		pStatus->Set(MemCardStatus::kSuccess);

	return NumEntries;
}





// TPS2MemCard::GetFileListAsync -- The list is read before the completion is registered.
bool TPS2MemCard::GetFileListAsync(const char* Name, TMemCard::DirEntryItem* Entries, unsigned int MaxEntries, unsigned int* pNumFound)
{

	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;



	*pNumFound = GetFileList(Name, Entries, MaxEntries, 0);

	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}





// TPS2MemCard::SetFileDateTime -- Convert the console clock fields before updating the directory record.
bool TPS2MemCard::SetFileDateTime(const char* filename, bool setModified)
{
	sceCdCLOCK LocalTime;
	sceCdReadClock(&LocalTime);
	sceScfGetLocalTimefromRTC(&LocalTime);
	sceMcTblGetDir info;
	int r1, r2;
	if (setModified)
	{

		info._Modify.Sec = FromBCD(LocalTime.second);
		info._Modify.Min = FromBCD(LocalTime.minute);
		info._Modify.Hour = FromBCD(LocalTime.hour);
		info._Modify.Day = FromBCD(LocalTime.day);
		info._Modify.Month = FromBCD(LocalTime.month);
		info._Modify.Year = FromBCD(LocalTime.year) + 2000;


		sceMcSetFileInfo(m_Port, m_Slot, filename, &info, 2);
	}
	else
	{

		info._Create.Sec = FromBCD(LocalTime.second);
		info._Create.Min = FromBCD(LocalTime.minute);
		info._Create.Hour = FromBCD(LocalTime.hour);
		info._Create.Day = FromBCD(LocalTime.day);
		info._Create.Month = FromBCD(LocalTime.month);
		info._Create.Year = FromBCD(LocalTime.year) + 2000;


		sceMcSetFileInfo(m_Port, m_Slot, filename, &info, 1);
	}


	MemCardStatus status = _SyncWait(r1, r2, true);
	if (status != MemCardStatus::kSuccess)

		return false;

	return true;

}





// TPS2MemCard::CreateFile
MemCardStatus TPS2MemCard::CreateFile(const char* FileName, unsigned int Attr)
{
	if (!_CreateFile(FileName, Attr))
		return MemCardStatus::kFailure;

	int r2, r3;
	int rr1, rr2;
	MemCardStatus s = _SyncWait(r2, r3, true);

	if (s)
	{

		if (r3 < 0)
			return MemCardStatus::kFailure;


		sceMcClose(r3);

		_SyncWait(rr1, rr2, true);
	}

	return s;
}





// TPS2MemCard::CreateFileAsync
bool TPS2MemCard::CreateFileAsync(const char* FileName, unsigned int Attr)
{
	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;

	if (!_CreateFile(FileName, Attr))
		return true; // QUIRK: a failed open returns true, registration returns false.


	pManager->RegisterAsyncFunction(0, &TPS2MemCard::CreateFileAsyncCompletionFunc, this);

	return false;
}





// TPS2MemCard::CreateFileAsyncCompletionFunc
bool TPS2MemCard::CreateFileAsyncCompletionFunc(int rval)
{
	int rr1, rr2;


	if (rval >= 0)
	{


		sceMcClose(rval);

		_SyncWait(rr1, rr2, true);
	}

	return true;
}





// TPS2MemCard::_CreateFile -- Translate the access bits and issue the open request.
MemCardStatus TPS2MemCard::_CreateFile(const char* FileName, unsigned int Attr)
{

	int SonyAttr = SCE_CREAT;

	if (Attr & ATTR_WRITE)
	{
		if (Attr & ATTR_READ)
			SonyAttr |= SCE_RDWR;
		else
			SonyAttr |= SCE_WRONLY;
	}
	else if (Attr & ATTR_READ)
	{
		SonyAttr |= SCE_RDONLY;
	}

	int r1 = sceMcOpen(m_Port, m_Slot, FileName, SonyAttr);

	if (r1 < 0)
		return MemCardStatus::kFailure;

	return MemCardStatus::kSuccess;
}





// TPS2MemCard::DeleteFile
MemCardStatus TPS2MemCard::DeleteFile(const char* FileName)
{


	int r1 = sceMcDelete(m_Port, m_Slot, FileName);

	if (r1 < 0)
		return MemCardStatus::kFailure;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	return s;
}





// TPS2MemCard::DeleteFileAsync
bool TPS2MemCard::DeleteFileAsync(const char* FileName)
{
	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;


	int r = sceMcDelete(m_Port, m_Slot, FileName);

	if (r < 0)
		return false;


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}





// TPS2MemCard::OpenFile -- Bind the descriptor to a file object from the card's pool.
TMemCardFile* TPS2MemCard::OpenFile(const char* FileName)
{
	TPS2MemCardFile* pFile; // QUIRK: the scan leaves the last initialized file selected, or no value if m_MaxFiles is zero.


	for (int i = 0; i < m_MaxFiles; i++)
	{
		pFile = &m_pFiles[i];
		if (pFile && !pFile->IsInitialized())
			break;
	}

	if (!pFile)
	{
		printf("Error: %d Max files already opened\n", m_MaxFiles);
		return 0;
	}



	int r1 = sceMcOpen(m_Port, m_Slot, FileName, SCE_RDWR);

	if (r1 < 0)
		return 0;


	int r2, fd;

	MemCardStatus s = _SyncWait(r2, fd, true);

	if (!s)
		return 0;


	pFile->_Initialize(fd);

	return pFile;
}






// TPS2MemCard::OpenFileAsync
bool TPS2MemCard::OpenFileAsync(const char* FileName, TMemCardFile** ppFile)
{
	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;


	*ppFile = OpenFile(FileName);


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}





// TPS2MemCard::CopyFile -- Copy through a single card block.
MemCardStatus TPS2MemCard::CopyFile(const char* SourceName, const char* DestName)
{





	TMemCardFile* Source = OpenFile(SourceName);

	// QUIRK: The seek status byte supplies the count, and the file remains at the end.
	int FileByteSize = Source->Seek(0, TMemCardFile::SeekEnd, 0);



	if (static_cast<int>(m_FreeBlocks) < (FileByteSize + BLOCK_SIZE - 1) / BLOCK_SIZE)
	{
		Source->Close();
		return MemCardStatus::kCardFull;
	}


	MemCardStatus s = CreateFile(DestName, ATTR_READ | ATTR_WRITE);
	if (!s)
		return s;

	TMemCardFile* Dest = OpenFile(DestName);
	unsigned char buf[BLOCK_SIZE];






	for (int i = 0; i < FileByteSize; ++i)
	{
		Source->Read(buf, 1, 0);
		Dest->Write(buf, 1, 0);
	}

	Source->Close();
	Dest->Close();

	return MemCardStatus::kSuccess;
}





// TPS2MemCard::CopyFileAsync
bool TPS2MemCard::CopyFileAsync(const char* SourceName, const char* DestName)
{
	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;


	CopyFile(SourceName, DestName);


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}





// TPS2MemCard::RenameFile
MemCardStatus TPS2MemCard::RenameFile(const char* OldName, const char* NewName)
{
	int r1 = sceMcRename(m_Port, m_Slot, OldName, NewName);

	if (r1 < 0)
		return MemCardStatus::kFailure;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	return s;
}





// TPS2MemCard::RenameFileAsync
bool TPS2MemCard::RenameFileAsync(const char* OldName, const char* NewName)
{
	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;


	RenameFile(OldName, NewName);


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}





// TPS2MemCard::GetCurrentDirectory
MemCardStatus TPS2MemCard::GetCurrentDirectory(char* CurrentDirectory, int)
{



	int r1 = sceMcChdir(m_Port, m_Slot, ".", CurrentDirectory);

	if (r1 < 0)
		return MemCardStatus::kFailure;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	return s;
}





// TPS2MemCard::CreateDirectory
MemCardStatus TPS2MemCard::CreateDirectory(const char* DirName, int)
{


	int r1 = sceMcMkdir(m_Port, m_Slot, DirName);

	if (r1 < 0)
		return MemCardStatus::kFailure;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	return s;
}





// TPS2MemCard::CreateDirectoryAsync
bool TPS2MemCard::CreateDirectoryAsync(const char* DirName, int)
{


	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;

	int r1 = sceMcMkdir(m_Port, m_Slot, DirName);

	if (r1 < 0)
		return false;


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}





// TPS2MemCard::DeleteDirectory -- Remove the directory contents before deleting the directory itself.
MemCardStatus TPS2MemCard::DeleteDirectory(const char* DirName)
{
	MemCardStatus status;
	DirEntryItem entries[PS2_CARD_MAX_ENTRIES];

	TString workingDirectory;
	if (DirName[0] != '/')
	{
		workingDirectory.Set("/%s", DirName);
	}
	else
	{
		workingDirectory.Set("%s", DirName);
	}


	status = ChangeDirectory(workingDirectory.pData);
	if (status == MemCardStatus::kFailure)
		return status;

	TString searchString("%s/*", workingDirectory.pData);
	unsigned int numFiles = GetFileList(searchString.pData, entries, PS2_CARD_MAX_ENTRIES, 0);

	if (!numFiles)
	{

		return DeleteFile(workingDirectory.pData);
	}


	TString fullFilename;
	for (int i = 0; i < numFiles; ++i)
	{

		fullFilename.Set("%s/%s", workingDirectory.pData, entries[i].Name);

		status = DeleteFile(fullFilename.pData);
		if (status == MemCardStatus::kFailure)
			return status;
	}


	return DeleteFile(workingDirectory.pData);
}





// TPS2MemCard::DeleteDirectoryAsync
bool TPS2MemCard::DeleteDirectoryAsync(const char* DirName)
{

	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;



	MemCardStatus status;
	status = DeleteDirectory(DirName);

	if (status == MemCardStatus::kFailure)
		return false;

	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}





// TPS2MemCard::ChangeDirectory
MemCardStatus TPS2MemCard::ChangeDirectory(const char* DirName)
{
	int r1 = sceMcChdir(m_Port, m_Slot, DirName, 0);
	if (r1 < 0)
		return MemCardStatus::kFailure;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	return s;
}





// TPS2MemCard::IsValidDirectory -- Change to the directory and check for its browser icon descriptor.
MemCardStatus TPS2MemCard::IsValidDirectory(const char* DirName)
{
	int r1 = sceMcChdir(m_Port, m_Slot, DirName, 0);
	if (r1 < 0)
		return MemCardStatus::kFailure;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);


	char buff[40];

	sprintf(buff, "%s/icon.sys", DirName);
	TMemCardFile* pFile = OpenFile(buff);

	if (!pFile)
	{
		return MemCardStatus::kFailure;
	}


	int len = pFile->Length();
	pFile->Close();
	if (!len)
	{
		return MemCardStatus::kFailure;
	}


	return s;
}





// TPS2MemCard::ChangeDirectoryAsync
bool TPS2MemCard::ChangeDirectoryAsync(const char* DirName)
{
	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();
	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;


	int r1 = sceMcChdir(m_Port, m_Slot, DirName, 0);
	if (r1 < 0)
		return false;


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}








// TPS2MemCard::RenameDirectory
MemCardStatus TPS2MemCard::RenameDirectory(const char* OldName, const char* NewName) { return RenameFile(OldName, NewName); }









// TPS2MemCard::RenameDirectoryAsync
bool TPS2MemCard::RenameDirectoryAsync(const char* OldName, const char* NewName) { return RenameFileAsync(OldName, NewName); }






// TPS2MemCard::_SetMaxFiles
void TPS2MemCard::_SetMaxFiles(unsigned int MaxFiles)
{
	m_MaxFiles = MaxFiles;

	m_pFiles = new TPS2MemCardFile[MaxFiles];
}





// TPS2MemCard::ValidSavesExists -- Check the root for a save belonging to this title.
bool TPS2MemCard::ValidSavesExists(unsigned char port, const char* saveDirectoryRoot)
{
	int r1, r2;

	// QUIRK: The error exits below leave the directory buffer allocated.
	sceMcTblGetDir* foundDirectories = new sceMcTblGetDir[MAX_ROOT_ENTRIES];
	r1 = sceMcGetDir(port, 0, "/*", 0, MAX_ROOT_ENTRIES, foundDirectories);

	if (r1 < 0)
		return false;

	do
	{
		r1 = sceMcSync(1, 0, &r2);
	} while (r1 == 0);



	if (r1 != 1)
		return false;

	if (r2 < 0)
		return false;

	int saveExists = 0;
	for (int i = 0; i < r2; ++i)
	{

		if (StrStr(foundDirectories[i].EntryName, saveDirectoryRoot))
		{
			saveExists = 1;
			break;
		}
	}

	delete foundDirectories; // QUIRK: The retail call is scalar __dl after array allocation.

	if (!saveExists)
		return false;
	return true;

}





// TPS2MemCard::MemCardPortBootCheck -- Determine whether the port can accept a save.
TPS2MemCard::MemCardBootError TPS2MemCard::MemCardPortBootCheck(unsigned int memCardSaveSize, unsigned char port, const char*, int& freeSpace)
{
	int type, formatted;
	int r2;

	freeSpace = 0;

	int r1 = sceMcGetInfo(port, 0, &type, &freeSpace, &formatted);

	if (r1 < 0)
		return ERR_MCGETINFO;

	do
	{
		r1 = sceMcSync(1, 0, &r2);
	} while (r1 == 0);




	if (r1 != 1)
		return ERR_CARDREAD;


	if (r2 < -1)
		return ERR_NOCARD;


	if (!formatted)
		return ERR_UNFORMATTEDCARD;


	if (formatted && freeSpace < memCardSaveSize)
		return ERR_NOFREESPACE;

	return ERR_NONE;
}
