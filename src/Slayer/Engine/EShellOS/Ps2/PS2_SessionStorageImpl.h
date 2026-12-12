#ifndef PS2_SESSIONSTORAGEIMPL_H
#define PS2_SESSIONSTORAGEIMPL_H

#include "PS2_SessionTypes.h"
#include "ps2main.h"

namespace Sessions
{
class TSessionStorageImpl : public TSessionStorageInterface
{
	void ClearCardEvents();
public:
	TSessionStorageImpl(const char* pSceName, const char* pIconName, unsigned char numCards,
		unsigned char iconBreak, unsigned char maxFiles, unsigned char maxSessions);

	virtual bool System_InitializeMemoryUnits(TArray<TMemoryUnit>& memoryUnits);
	virtual bool System_UpdateMemoryUnits(TArray<TMemoryUnit>& memoryUnits);
	virtual bool System_UpdateMemoryUnit(TMemoryUnit& memoryUnit);
	virtual bool System_FormatMemoryUnit(TMemoryUnit& memoryUnit);
	virtual TSessionFile Session_Open(const char* sessionName, TFileMode fileMode, const TMemoryUnit& memoryUnit);
	virtual bool Session_PostCreate(const char* sessionName, const TMemoryUnit& memoryUnit);
	virtual bool Session_Erase(const char* sessionName, TMemoryUnit& memoryUnit);
	virtual bool Session_LastModified(TDateTime& output, const char* sessionName, const TMemoryUnit& memoryUnit) const;
	virtual bool Session_UpdateFileDateTime(const char* sessionName, const TMemoryUnit& memoryUnit);
	virtual TSessionFile Persistent_Open(TFileMode);
	virtual bool Persistent_Close(const TSessionFile& file, unsigned int usedSize);




	// Sessions::TSessionStorageImpl::Shell_Reboot
	virtual void Shell_Reboot(char, unsigned int) {}
	virtual bool Query_SessionPreviews(TArray<TSessionPreview>& output, const TMemoryUnit& memoryUnit);
	virtual int Query_NumPorts() const;
	virtual int Query_NumSlots() const;
	virtual int Query_BytesPerBlock() const;
	virtual int Query_ConvertToBytes(int blocks);
	virtual int Query_ConvertToBlocks(int bytes);
	virtual bool CalculateSignature(unsigned char* pSignature, const unsigned char& pData, unsigned int dataSize) const;
	virtual bool System_SyncWaitUpdateMemoryUnit(TMemoryUnit& memoryUnit);

	void HandleMemoryDeviceChanges(unsigned int insertions, unsigned int removals, TArray<TMemoryUnit>& memoryUnits);
	bool GetAllGameDirectories(TArray<TString>& directoryList, const TMemoryUnit& memoryUnit);

	TMemCardManager* m_pManager;
	TMemCardEventHandler* m_pEventHandler;
	bool m_pollCards;
	char m_sceName[14];
	char m_iconName[32];
	unsigned int m_iconBreak;
	unsigned int m_maxSessions;











	// Sessions::TSessionStorageImpl::Query_PersistentSaveSize
	virtual unsigned int Query_PersistentSaveSize() const { return PS2BOOTPARAMS::iopSessionBufSize; }
};

class TPS2SessionHelperImpl : public TPS2SessionHelperInterface
{
public:
	// TPS2SessionHelperImpl -- The storage interface owns this helper.
	TPS2SessionHelperImpl(TSessionStorageImpl* sessionIF) : m_sessionIF(sessionIF) {}

	TSessionStorageImpl* m_sessionIF;
	virtual bool IsCurrentAsyncDone();
	virtual bool WaitDoneAllAsyncProcesses();
	virtual void PollMemoryCards();









	// BeginMemoryCardPolling, EndMemoryCardPolling and the settings below share the storage instance.
	virtual void BeginMemoryCardPolling() { m_sessionIF->m_pollCards = true; }
	virtual void EndMemoryCardPolling() { m_sessionIF->m_pollCards = false; }
	virtual bool IsMemoryCardPolling() const { return m_sessionIF->m_pollCards; }
	virtual void SetSCEName(const char* name) { StrCpy(m_sessionIF->m_sceName, name); }
	virtual void SetIconName(const char* name) { StrCpy(m_sessionIF->m_iconName, name); }
	virtual void SetIconNameBreak(unsigned int index) { m_sessionIF->m_iconBreak = index; }
	virtual void SetMaxSessions(unsigned int num) { m_sessionIF->m_maxSessions = num; }
};
}

#endif
