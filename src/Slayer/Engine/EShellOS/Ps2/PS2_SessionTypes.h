#ifndef PS2_SESSIONTYPES_H
#define PS2_SESSIONTYPES_H

#include "ps2MemoryCard.h"
#include "StdString.h"
#include "StdFile.h"

namespace Sessions
{
enum TFileMode { FILEMODE_Create, FILEMODE_Write, FILEMODE_Read };
enum TError { ERROR_None, ERROR_CannotMakeFile, ERROR_Unknown };
enum TStatus { STATUS_Unavailable, STATUS_Active, STATUS_Corrupt, STATUS_Unformatted, STATUS_Full };
class TSessionPreview
{
public:
	// TSessionPreview
	TSessionPreview(const TString& name) : m_sessionName(name) {}
	TString m_sessionName;
};

// Calendar fields copied from the card directory entry.
class TDateTime
{
public:
	unsigned short m_year;
	unsigned char m_month, m_day, m_hour, m_minute, m_second;
	unsigned char pad[1]; // DWARF: pad at +0x7
};

class TMemoryUnit
{
public:
	// TMemoryUnit -- A detached unit has no assigned port or slot.
	TMemoryUnit() : m_id(0), m_drive(0), m_port(-1), m_slot(-1),
		m_availableBlocks(0), m_totalBlocks(0), m_status(STATUS_Unavailable) {}

	int m_id;
	char m_drive;
	int m_port;
	int m_slot;
	int m_availableBlocks;
	int m_totalBlocks;
	TStatus m_status;
	TString m_personalizedName;
};

class TSessionFile
{
public:
	TSessionFile(TFileInterface* file);
	~TSessionFile();
	TFileInterface* m_file;
	int* m_ref;
};

class TPS2SessionHelperInterface
{
public:
	virtual bool IsCurrentAsyncDone() = 0;
	virtual bool WaitDoneAllAsyncProcesses() = 0;
	virtual void PollMemoryCards() = 0;
	virtual void BeginMemoryCardPolling() = 0;
	virtual void EndMemoryCardPolling() = 0;
	virtual bool IsMemoryCardPolling() const = 0;
	virtual void SetSCEName(const char* name) = 0;
	virtual void SetIconName(const char* name) = 0;
	virtual void SetIconNameBreak(unsigned int index) = 0;
	virtual void SetMaxSessions(unsigned int num) = 0;
};

class TSessionStorageInterface
{
public:
	TSessionStorageInterface();
	void System_Init(int persistentDataSize);
	virtual bool System_InitializeMemoryUnits(TArray<TMemoryUnit>& memoryUnits) = 0;
	virtual bool System_UpdateMemoryUnits(TArray<TMemoryUnit>& memoryUnits) = 0;
	virtual bool System_UpdateMemoryUnit(TMemoryUnit& memoryUnit) = 0;
	virtual bool System_FormatMemoryUnit(TMemoryUnit& memoryUnit);
	virtual TSessionFile Session_Open(const char* sessionName, TFileMode fileMode, const TMemoryUnit& memoryUnit) = 0;
	virtual bool Session_PostCreate(const char* sessionName, const TMemoryUnit& memoryUnit) = 0;
	virtual bool Session_Erase(const char* sessionName, TMemoryUnit& memoryUnit) = 0;
	virtual bool Session_LastModified(TDateTime& output, const char* sessionName, const TMemoryUnit& memoryUnit) const = 0;
	virtual bool Session_UpdateFileDateTime(const char* sessionName, const TMemoryUnit& memoryUnit);
	virtual TSessionFile Persistent_Open(TFileMode) = 0;
	virtual bool Persistent_Close(const TSessionFile& file, unsigned int usedSize);
	virtual void Shell_Reboot(char, unsigned int) = 0;
	virtual bool Query_SessionPreviews(TArray<TSessionPreview>& output, const TMemoryUnit& memoryUnit) = 0;
	virtual int Query_NumPorts() const = 0;
	virtual int Query_NumSlots() const = 0;
	virtual int Query_BytesPerBlock() const = 0;
	virtual int Query_ConvertToBytes(int blocks) = 0;
	virtual int Query_ConvertToBlocks(int bytes) = 0;
	virtual TError Query_LastError() const;
	virtual unsigned int Query_PersistentSaveSize() const = 0;
	virtual bool CalculateSignature(unsigned char* pSignature, const unsigned char& pData, unsigned int dataSize) const = 0;

	bool m_allowBlocking;
	int m_persistentDataSize;
	TError m_lastError;
	TPS2SessionHelperInterface* m_ps2IF;
};
}

#endif
