#ifndef MEMORYCARD_H
#define MEMORYCARD_H

#include "StdFilePS2MemCard.h"

// StatusCode and SeekMode are declared without enumerators in StdFilePS2MemCard.h.
namespace MemCard
{
	const MemCardStatus::StatusCode SUCCESS = static_cast<MemCardStatus::StatusCode>(0);
	const MemCardStatus::StatusCode ERROR = static_cast<MemCardStatus::StatusCode>(1);
	const MemCardStatus::StatusCode INVALID_ARGUMENT = static_cast<MemCardStatus::StatusCode>(2);
	const MemCardStatus::StatusCode DENIED = static_cast<MemCardStatus::StatusCode>(3);
	const MemCardStatus::StatusCode IO_ERROR = static_cast<MemCardStatus::StatusCode>(4);
	const MemCardStatus::StatusCode NO_SPACE = static_cast<MemCardStatus::StatusCode>(7);
	const MemCardStatus::StatusCode UNFORMATTED = static_cast<MemCardStatus::StatusCode>(8);
	const MemCardStatus::StatusCode NOT_EMPTY = static_cast<MemCardStatus::StatusCode>(9);
	const MemCardStatus::StatusCode NOT_FOUND = static_cast<MemCardStatus::StatusCode>(10);
	const MemCardStatus::StatusCode COMPLETE = static_cast<MemCardStatus::StatusCode>(11);
	const MemCardStatus::StatusCode BUSY = static_cast<MemCardStatus::StatusCode>(12);

	const TMemCardFile::SeekMode FROM_START = static_cast<TMemCardFile::SeekMode>(0);
	const TMemCardFile::SeekMode FROM_END = static_cast<TMemCardFile::SeekMode>(1);
	const TMemCardFile::SeekMode FROM_CURRENT = static_cast<TMemCardFile::SeekMode>(2);

	inline void SetStatus(MemCardStatus& status, MemCardStatus::StatusCode code)
	{
		status.m_StatusCode = code;
		status.m_bStatus = code == SUCCESS || code == COMPLETE;
	}

	inline MemCardStatus Status(MemCardStatus::StatusCode code)
	{
		MemCardStatus status;
		SetStatus(status, code);
		return status;
	}
}

class TMemCardEventHandler
{
public:
	enum EventType { NO_EVENT, INSERTED, UNFORMATTED_CARD, DENIED_ACCESS, REMOVED };
	EventType* m_EventRecord;
	TMemCardEventHandler();
};

struct TMemCardStatusChangeEvent
{
	int m_CardNum;
	TMemCardEventHandler::EventType m_EventType;

	void Set(int port, int result)
	{
		m_CardNum = port;
		switch (result)
		{
		case 0: m_EventType = TMemCardEventHandler::NO_EVENT; break;
		case -1: m_EventType = TMemCardEventHandler::INSERTED; break;
		case -2: m_EventType = TMemCardEventHandler::UNFORMATTED_CARD; break;
		case -5: m_EventType = TMemCardEventHandler::DENIED_ACCESS; break;
		default: m_EventType = TMemCardEventHandler::REMOVED; break;
		}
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




































	virtual ~TMemCardManager() {}
};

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
