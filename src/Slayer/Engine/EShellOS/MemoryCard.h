#ifndef MEMORYCARD_H
#define MEMORYCARD_H

template <class T> class TArray;
class TString;
class TMemCard;
// The progress code and the result of the completed operation are tracked separately.
struct MemCardStatus
{
	enum StatusCode
	{
		kSuccess, kFailure, kInvalidArgument, kPermissionDenied, kNoCard, kIncompatibleCard, kCardBad,
		kCardFull, kCardUnformatted, kFileLimitExceeded, kInvalidFileName, kCompleted, kPending
	};

	bool m_bStatus;
	StatusCode m_StatusCode;
	// MemCardStatus -- Callers fill the result after polling the device.
	MemCardStatus() {}
	// ~MemCardStatus
	~MemCardStatus() {}
	// MemCardStatus
	MemCardStatus(StatusCode code) { Set(code); }
	// Set -- kSuccess and kCompleted both pass the boolean test.
	void Set(StatusCode code)
	{
		m_StatusCode = code;
		m_bStatus = code == kSuccess || code == kCompleted;
	}
	// MemCardStatus -- Copy both fields without reinterpreting the status code.
	MemCardStatus(const MemCardStatus& status)
		: m_bStatus(status.m_bStatus), m_StatusCode(status.m_StatusCode) {}
	// operator= -- Copy the stored flag and status code together.
	MemCardStatus& operator=(const MemCardStatus& status)
	{
		Set(status.m_bStatus, status.m_StatusCode);
		return *this;
	}
	// Set -- Preserve the supplied flag when copying an existing result.
	void Set(bool success, StatusCode code)
	{
		m_bStatus = success;
		m_StatusCode = code;
	}
	// operator==
	bool operator==(StatusCode code) const { return m_StatusCode == code; }
	// operator!=
	bool operator!=(StatusCode code) const { return m_StatusCode != code; }
	// operator bool
	operator bool() const { return m_bStatus; }
	// operator!
	bool operator!() const { return m_bStatus == false; }
};

class TMemCardEventHandler
{
public:
	enum EventType { None, FormatInserted, UnformatInserted, UnusableInserted, ValidRemoved };
	EventType* m_EventRecord;
	TMemCardEventHandler();
};
// A port and the change detected during its most recent poll.
struct TMemCardStatusChangeEvent
{
	int m_CardNum;
	TMemCardEventHandler::EventType m_EventType;
	// TMemCardStatusChangeEvent
	TMemCardStatusChangeEvent() {}
	// TMemCardStatusChangeEvent
	TMemCardStatusChangeEvent(int port, TMemCardEventHandler::EventType type = TMemCardEventHandler::None)
		: m_CardNum(port), m_EventType(type) {}
	// Set -- Reset the event when polling the next port.
	void Set(int port, TMemCardEventHandler::EventType type = TMemCardEventHandler::None)
	{
		m_CardNum = port;
		m_EventType = type;
	}
	// operator=
	TMemCardStatusChangeEvent& operator=(const TMemCardStatusChangeEvent& event)
	{
		m_CardNum = event.m_CardNum;
		m_EventType = event.m_EventType;
		return *this;
	}
};

class TMemCardManager
{
public:
	static TMemCardManager* Create(char* StringID, unsigned int MaxFiles, unsigned int MaxCards);
	virtual unsigned int GetNumSupportedCards() = 0;
	virtual bool GetMemoryCardInfo(int port) = 0;
	virtual bool WaitForAllPendingAsync() = 0;
	virtual bool IsOccupied(unsigned int portNumber) = 0;
	virtual TMemCard* GetCard(unsigned int cardNumber) = 0;
	virtual bool SetEventHandler(TMemCardEventHandler* pHandler) = 0;
	virtual void SetGameName(char* name) = 0;
	virtual char* GetGameName() = 0;
	virtual bool Update(bool waitForResult) = 0;
	virtual MemCardStatus GetAsyncStatus() = 0;
	virtual MemCardStatus GetAsyncReturnStatus() = 0;
	virtual TMemCardEventHandler* GetEventHandler() = 0;














	// TMemCardManager::~TMemCardManager
	virtual ~TMemCardManager() {}
};

class TMemCardFile
{
public:
	enum SeekMode { SeekSet, SeekEnd, SeekCur };
	virtual int Read(const unsigned char* Buf, unsigned int NumBytes, MemCardStatus* pStatus) = 0;
	virtual bool ReadAsync(const unsigned char* Buf, unsigned int NumBytes, unsigned int* pNumRead) = 0;
	virtual int Write(const unsigned char* Buf, unsigned int NumBytes, MemCardStatus* pStatus) = 0;
	virtual bool WriteAsync(const unsigned char* Buf, unsigned int NumBytes, unsigned int* pNumWritten) = 0;
	virtual MemCardStatus Seek(int Offset, TMemCardFile::SeekMode Mode, int* pos) = 0;
	virtual bool SeekAsync(int Offset, TMemCardFile::SeekMode Mode) = 0;
	virtual MemCardStatus Flush() = 0;
	virtual bool FlushAsync() = 0;
	virtual MemCardStatus Close() = 0;
	virtual bool IsInitialized() = 0;
	virtual int GetPosition() = 0;
	virtual int Length() = 0;
};

class TMemCard
{
public:
	enum FileAttribute { ATTR_DIRECTORY = 1, ATTR_WRITE = 2, ATTR_READ = 4 };
	struct DirEntryItem;
	virtual int GetBlockSize(MemCardStatus* pStatus) = 0;
	virtual MemCardStatus Format() = 0;
	virtual bool FormatAsync() = 0;
	virtual MemCardStatus Unformat() = 0;
	virtual bool UnformatAsync() = 0;
	virtual unsigned int GetCardId() = 0;
	virtual void SetCardId(int id) = 0;
	virtual int GetDirectoryList(TArray<TString>& entries, MemCardStatus* pStatus) = 0;
	virtual int GetFileList(const char* Name, TMemCard::DirEntryItem* entries, unsigned int MaxEntries, MemCardStatus* pStatus) = 0;
	virtual bool GetFileListAsync(const char* Name, TMemCard::DirEntryItem* Entries, unsigned int MaxEntries, unsigned int* pNumFound) = 0;
	virtual bool SetFileDateTime(const char* filename, bool setModified) = 0;
	virtual MemCardStatus CreateFile(const char* FileName, unsigned int Attr) = 0;
	virtual bool CreateFileAsync(const char* FileName, unsigned int Attr) = 0;
	virtual MemCardStatus DeleteFile(const char* FileName) = 0;
	virtual bool DeleteFileAsync(const char* FileName) = 0;
	virtual TMemCardFile* OpenFile(const char* FileName) = 0;
	virtual bool OpenFileAsync(const char* FileName, TMemCardFile** ppFile) = 0;
	virtual MemCardStatus CopyFile(const char* SourceName, const char* DestName) = 0;
	virtual bool CopyFileAsync(const char* SourceName, const char* DestName) = 0;
	virtual MemCardStatus RenameFile(const char* OldName, const char* NewName) = 0;
	virtual bool RenameFileAsync(const char* OldName, const char* NewName) = 0;
	virtual MemCardStatus GetCurrentDirectory(char* CurrentDirectory, int) = 0;
	virtual MemCardStatus CreateDirectory(const char* DirName, int) = 0;
	virtual bool CreateDirectoryAsync(const char* DirName, int) = 0;
	virtual MemCardStatus DeleteDirectory(const char* DirName) = 0;
	virtual bool DeleteDirectoryAsync(const char* DirName) = 0;
	virtual MemCardStatus IsValidDirectory(const char* DirName) = 0;
	virtual MemCardStatus ChangeDirectory(const char* DirName) = 0;
	virtual bool ChangeDirectoryAsync(const char* DirName) = 0;
	virtual MemCardStatus RenameDirectory(const char* OldName, const char* NewName) = 0;
	virtual bool RenameDirectoryAsync(const char* OldName, const char* NewName) = 0;
	virtual bool GetValid() = 0;
};

// Engine directory record. Creation and modification times use calendar fields.
struct TMemCard::DirEntryItem
{
	struct TimeInfo
	{
		unsigned short Year;
		char Month;
		char Day;
		char Hour;
		char Minute;
		char Second;
	};

	char Name[64];
	unsigned int Size;
	TimeInfo Creation;
	TimeInfo Modify;
	int Attributes;
};

#endif
