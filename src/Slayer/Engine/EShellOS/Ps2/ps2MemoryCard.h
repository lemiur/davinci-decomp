#ifndef PS2MEMORYCARD_H
#define PS2MEMORYCARD_H

#include "MemoryCard.h"
#include <libmc.h>
#include "TModulatorTable.h" // StrCpy
enum { PS2_CARD_MAX_ENTRIES = 18 };
MemCardStatus _SyncWait(int& r1, int& r2, bool convertStatus = false);

class TPS2MemCardFile;

class TPS2MemCard : public TMemCard
{
public:
	enum MemCardBootError { BOOT_OK, BOOT_INFO_FAILED, BOOT_SYNC_FAILED, BOOT_CARD_ERROR, BOOT_UNFORMATTED, BOOT_NO_SPACE };
	virtual int GetBlockSize(MemCardStatus* pStatus);
	virtual MemCardStatus Format();
	virtual bool FormatAsync();
	virtual MemCardStatus Unformat();
	virtual bool UnformatAsync();
	virtual unsigned int GetCardId();
	virtual void SetCardId(int id);
	virtual int GetDirectoryList(TArray<TString>& entries, MemCardStatus* pStatus);
	virtual int GetFileList(const char* Name, TMemCard::DirEntryItem* entries, unsigned int MaxEntries, MemCardStatus* pStatus);
	virtual bool GetFileListAsync(const char* Name, TMemCard::DirEntryItem* Entries, unsigned int MaxEntries, unsigned int* pNumFound);
	virtual bool SetFileDateTime(const char* filename, bool setModified);
	virtual MemCardStatus CreateFile(const char* FileName, unsigned int Attr);
	virtual bool CreateFileAsync(const char* FileName, unsigned int Attr);
	virtual MemCardStatus DeleteFile(const char* FileName);
	virtual bool DeleteFileAsync(const char* FileName);
	virtual TMemCardFile* OpenFile(const char* FileName);
	virtual bool OpenFileAsync(const char* FileName, TMemCardFile** ppFile);
	virtual MemCardStatus CopyFile(const char* SourceName, const char* DestName);
	virtual bool CopyFileAsync(const char* SourceName, const char* DestName);
	virtual MemCardStatus RenameFile(const char* OldName, const char* NewName);
	virtual bool RenameFileAsync(const char* OldName, const char* NewName);
	virtual MemCardStatus GetCurrentDirectory(char* CurrentDirectory, int);
	virtual MemCardStatus CreateDirectory(const char* DirName, int);
	virtual bool CreateDirectoryAsync(const char* DirName, int);
	virtual MemCardStatus DeleteDirectory(const char* DirName);
	virtual bool DeleteDirectoryAsync(const char* DirName);
	virtual MemCardStatus IsValidDirectory(const char* DirName);
	virtual MemCardStatus ChangeDirectory(const char* DirName);
	virtual bool ChangeDirectoryAsync(const char* DirName);
	virtual MemCardStatus RenameDirectory(const char* OldName, const char* NewName);
	virtual bool RenameDirectoryAsync(const char* OldName, const char* NewName);





































































	// TPS2MemCard::GetValid
	virtual bool GetValid() { return m_bValid; }

	unsigned int m_uniqueCardId;
	bool m_bFormatted;
	unsigned int m_FreeBlocks;
	unsigned int m_Port;
	unsigned int m_Slot;
	unsigned int m_BlockSize;
	unsigned int m_MaxFiles;
	TPS2MemCardFile* m_pFiles;
	MemCardStatus m_LastAsyncReturnStatus;
	bool m_bValid;
	TMemCardManager* m_pManager;
	sceMcTblGetDir m_EntryTable[PS2_CARD_MAX_ENTRIES];
	DirEntryItem* m_UserEntryList;
	static MemCardBootError MemCardPortBootCheck(unsigned int memCardSaveSize, unsigned char port, const char*, int& freeSpace);
	static bool ValidSavesExists(unsigned char port, const char* saveDirectoryRoot);
	void _SetMaxFiles(unsigned int MaxFiles);
	MemCardStatus _CreateFile(const char* FileName, unsigned int Attr);
	bool CreateFileAsyncCompletionFunc(int rval);
	bool UnformatAsyncCompletionFunc(int);
	~TPS2MemCard();
	TPS2MemCard();
};

class TPS2MemCardManager : public TMemCardManager
{
public:
	static TPS2MemCardManager* s_pManager;
	virtual unsigned int GetNumSupportedCards();
	virtual bool GetMemoryCardInfo(int port);
	virtual bool WaitForAllPendingAsync();
	virtual bool IsOccupied(unsigned int portNumber);
	virtual TMemCard* GetCard(unsigned int cardNumber);
	virtual bool SetEventHandler(TMemCardEventHandler* pHandler);
	static TPS2MemCardManager* CreateManager(unsigned int MaxFiles, unsigned int MaxCards);






























	// SetGameName and GetGameName share the manager's name buffer.
	virtual void SetGameName(char* name) { StrCpy(m_gameName, name); }
	virtual char* GetGameName() { return m_gameName; }
	virtual bool Update(bool waitForResult);
	virtual MemCardStatus GetAsyncStatus();
	virtual MemCardStatus GetAsyncReturnStatus();
	virtual TMemCardEventHandler* GetEventHandler();
	virtual ~TPS2MemCardManager();

	bool (TPS2MemCardManager::*m_pAsyncCompletionFunction)(int);
	TPS2MemCardManager* m_pAsyncCompletionFunctionObject;
	unsigned int m_NumCards;
	TPS2MemCard* m_pCards;
	TMemCardEventHandler* m_pEventHandler;
	unsigned int m_MaxFilesPerCard;
	bool m_bAsyncRunning;
	bool m_eventUpdatePending;
	unsigned int m_lastPortUpdated;
	unsigned int* m_pReturnPtr;
	MemCardStatus m_AsyncStatus;
	MemCardStatus m_AsyncReturnStatus;
	char m_gameName[13];
	bool HandleCardEvent(TPS2MemCard* pCard, TMemCardStatusChangeEvent event);
	void _UpdateAsync();
	void _UpdateEventsSync();
	void _UpdateEventsAsync();
	bool RegisterAsyncFunction(unsigned int* pReturn, bool (TPS2MemCard::*)(int), void* ObjPtr);
	static void UpdateMemoryCardStatus(int port, TPS2MemCard::MemCardBootError error, int);
	TPS2MemCardManager(unsigned int MaxFilesPerCard, unsigned int numSupportedCards);
	static TPS2MemCardManager* GetManager();
};

class TPS2MemCardFile : public TMemCardFile
{
public:
	virtual int Read(const unsigned char* Buf, unsigned int NumBytes, MemCardStatus* pStatus);
	virtual bool ReadAsync(const unsigned char* Buf, unsigned int NumBytes, unsigned int* pNumRead);
	virtual int Write(const unsigned char* Buf, unsigned int NumBytes, MemCardStatus* pStatus);
	virtual bool WriteAsync(const unsigned char* Buf, unsigned int NumBytes, unsigned int* pNumWritten);
	virtual MemCardStatus Seek(int Offset, TMemCardFile::SeekMode Mode, int* pos);
	virtual bool SeekAsync(int Offset, TMemCardFile::SeekMode Mode);
	virtual MemCardStatus Flush();
	virtual bool FlushAsync();
	virtual MemCardStatus Close();





































	// TPS2MemCardFile::IsInitialized
	virtual bool IsInitialized() { return m_bInitialized; }
	virtual int GetPosition();
	virtual int Length();
	int m_FileLength;
	int m_AsyncReturnValue;
	int m_FileDescriptor;
	bool m_bInitialized;
	unsigned int* m_puiAsyncSave;
	MemCardStatus m_LastAsyncReturnStatus;
	TMemCardManager* m_pManager;
	bool _Initialize(int FileDescriptor);
	~TPS2MemCardFile();
	TPS2MemCardFile();
};

#endif
