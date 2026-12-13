// PS2 memory card polling and asynchronous command completion.
#include "ps2MemoryCard.h"
#include <stdlib.h>
#include <libgraph.h>

enum { MC_CHANGED = -1, MC_UNFORMATTED = -2, MC_NO_SPACE = -3, MC_NOT_FOUND = -4, MC_DENIED = -5, MC_NOT_EMPTY = -7 };

const unsigned int MAX_CARDS = 2;
MemCardStatus _ConvertStatus(int r);






















// TMemCardEventHandler::TMemCardEventHandler
TMemCardEventHandler::TMemCardEventHandler()
{
	m_EventRecord = new EventType[MAX_CARDS];

	for (int i = 0; i < MAX_CARDS; ++i)
		m_EventRecord[i] = None;
}
// GetCardEvent -- Translate the result of sceMcGetInfo for the specified port.
static inline TMemCardStatusChangeEvent GetCardEvent(int port, int result)
{
	TMemCardStatusChangeEvent event;
	event.m_CardNum = port;
	switch (result)
	{
	case 0: event.m_EventType = TMemCardEventHandler::None; break;
	case MC_CHANGED: event.m_EventType = TMemCardEventHandler::FormatInserted; break;
	case MC_UNFORMATTED: event.m_EventType = TMemCardEventHandler::UnformatInserted; break;
	case MC_DENIED: event.m_EventType = TMemCardEventHandler::UnusableInserted; break;
	default: event.m_EventType = TMemCardEventHandler::ValidRemoved; break;
	}
	return event;
}




// HandleCardEvent -- Refresh the card identity on insertion and invalidate it on removal.
inline bool TPS2MemCardManager::HandleCardEvent(TPS2MemCard* pCard, TMemCardStatusChangeEvent event)
{
	switch (event.m_EventType)
	{
	case TMemCardEventHandler::FormatInserted:
	case TMemCardEventHandler::UnformatInserted:
		GetMemoryCardInfo(pCard->m_Port);
		pCard->SetCardId(rand() % RAND_MAX);
		return true;
	case TMemCardEventHandler::ValidRemoved:
		if (pCard->GetValid())
		{
			pCard->m_bValid = false;
			return true;
		}
		return false;
	}
	return false;
}































































// _SyncWait -- Wait for completion and optionally translate the device result.
MemCardStatus _SyncWait(int& r1, int& r2, bool convertStatus) // NONMATCHING: needs TEInterface::pSound and pInput in EGInterface.h and TSoundInterface::UpdateStatus
{

	MemCardStatus s = MemCardStatus::kFailure;


	bool done = false;
	while (!done)
	{

		sceGsSyncV(0);
		// if (gI->pSound)
		// 	gI->pSound->UpdateStatus(0, 0.0f);

		// if (gI->pInput)
		// 	gI->pInput->HandleDeviceChanges();


		r1 = sceMcSync(1, 0, &r2);
		if (r1 != 0)
			done = true;
	}






	if (r1 != 1)
		return s;


	if (convertStatus)
		return _ConvertStatus(r2);

	return MemCardStatus::kSuccess;


}





// _AsyncWait -- Poll once. A pending command returns kPending.
MemCardStatus _AsyncWait(int& r1, int& r2, bool convertStatus)
{

	r1 = sceMcSync(1, 0, &r2);

	if (r1 == 0)
		return MemCardStatus::kPending;


	if (convertStatus)
		return _ConvertStatus(r2);

	return MemCardStatus::kSuccess;
}






// _ConvertStatus -- Map negative libmc results to the engine status codes.
MemCardStatus _ConvertStatus(int r)
{
	if (r >= 0)
		return MemCardStatus::kSuccess;

	if (r == MC_UNFORMATTED)
		return MemCardStatus::kCardUnformatted;

	if (r == MC_NO_SPACE)
		return MemCardStatus::kCardFull;

	if (r == MC_NOT_FOUND)
		return MemCardStatus::kInvalidFileName;

	if (r == MC_DENIED)
		return MemCardStatus::kPermissionDenied;

	if (r == MC_NOT_EMPTY)
		return MemCardStatus::kFileLimitExceeded;

	if (r < -9)
		return MemCardStatus::kNoCard;

	return MemCardStatus::kFailure;
}





// TPS2MemCardManager::TPS2MemCardManager
TPS2MemCardManager::TPS2MemCardManager(unsigned int MaxFilesPerCard, unsigned int numSupportedCards)
	: m_pAsyncCompletionFunction(0),
	  m_pAsyncCompletionFunctionObject(0),
	  m_pCards(0),
	  m_pEventHandler(0),
	  m_MaxFilesPerCard(MaxFilesPerCard),
	  m_bAsyncRunning(false),
	  m_eventUpdatePending(false),
	  m_lastPortUpdated(0),
	  m_pReturnPtr(0)
{



	m_NumCards = numSupportedCards > MAX_CARDS ? MAX_CARDS : numSupportedCards;


	m_pCards = new TPS2MemCard[m_NumCards];

	for (unsigned int i = 0; i < m_NumCards; ++i)
	{
		GetMemoryCardInfo(i);
		m_pCards[i]._SetMaxFiles(m_MaxFilesPerCard);
		m_pCards[i].SetCardId(rand() % RAND_MAX);
	}
}





// TPS2MemCardManager::~TPS2MemCardManager
TPS2MemCardManager::~TPS2MemCardManager()
{

	delete[] m_pCards;








}





// TPS2MemCardManager::GetMemoryCardInfo
bool TPS2MemCardManager::GetMemoryCardInfo(int port)
{
	if (port >= m_NumCards)
		return false;

	int type = 0;
	int free = 0;
	int formatted = 0;
	sceMcGetInfo(port, 0, &type, &free, &formatted);

	int r1, r2;
	_SyncWait(r1, r2, true);


	TPS2MemCard* pCard = &m_pCards[port];
	TMemCardStatusChangeEvent event(port);

	event = GetCardEvent(port, r2);
	HandleCardEvent(pCard, event);




	if (r2 == MC_UNFORMATTED || r2 == MC_CHANGED)
	{
		sceMcGetInfo(port, 0, &type, &free, &formatted);
		_SyncWait(r1, r2, true);
	}

	m_pCards[port].m_bValid = false;

	if (r1 < 0)
		return false;


	if (r2 < -9)
		return false;


	if (r2 == MC_DENIED)
		return false;

	m_pCards[port].m_bFormatted = formatted != 0;
	m_pCards[port].m_FreeBlocks = free;
	m_pCards[port].m_Port = port;
	m_pCards[port].m_bValid = true;

	return true;

}

// TPS2MemCardManager::UpdateMemoryCardStatus
void TPS2MemCardManager::UpdateMemoryCardStatus(int port, TPS2MemCard::MemCardBootError error, int)
{
	TPS2MemCardManager* manager = GetManager();

	if (manager)
	{
		manager->m_pCards[port].m_Port = port;


		if (error == TPS2MemCard::ERR_UNFORMATTEDCARD)
		{
			manager->m_pCards[port].m_bFormatted = false;
		}
		else
			manager->m_pCards[port].m_bFormatted = true;
	}


}








// TPS2MemCardManager::GetNumSupportedCards
unsigned int TPS2MemCardManager::GetNumSupportedCards() { return m_NumCards; }





// TPS2MemCardManager::WaitForAllPendingAsync
bool TPS2MemCardManager::WaitForAllPendingAsync() // NONMATCHING: needs TEInterface::pSound and pInput in EGInterface.h and TSoundInterface::UpdateStatus
{
	int r1, r2;

	while (m_bAsyncRunning || _AsyncWait(r1, r2, false) == MemCardStatus::kPending)
	{



		sceGsSyncV(0);
		// if (gI->pSound)
		// 	gI->pSound->UpdateStatus(0, 0.0f);
		// gI->pInput->HandleDeviceChanges();
	}

	return true;
}





// TPS2MemCardManager::IsOccupied
bool TPS2MemCardManager::IsOccupied(unsigned int portNumber) // NONMATCHING: the compiler folds the formatted test because both paths return true
{
	int type = 0;
	int free = 0;
	int formatted = 0;

	sceMcGetInfo(portNumber, 0, &type, &free, &formatted);

	int r1, r2;
	_SyncWait(r1, r2, true);

	if (r1 < 0)
		return false;


	if (r2 < -9)
		return false;


	if (r2 == MC_DENIED)
		return false;


	if (r2 == MC_UNFORMATTED && formatted == 0) // QUIRK: the unformatted card case and the fallthrough both return true.
		return true;



	return true;


}





// TPS2MemCardManager::GetCard
TMemCard* TPS2MemCardManager::GetCard(unsigned int cardNumber)
{
	if (cardNumber > m_NumCards - 1)
		return 0;

	GetMemoryCardInfo(cardNumber);
	return &m_pCards[cardNumber];
}





// TPS2MemCardManager::SetEventHandler
bool TPS2MemCardManager::SetEventHandler(TMemCardEventHandler* pHandler)
{
	m_pEventHandler = pHandler;

	return true;
}





// TPS2MemCardManager::GetAsyncStatus -- Return the progress of the current request.
MemCardStatus TPS2MemCardManager::GetAsyncStatus()
{
	_UpdateAsync();

	return m_AsyncStatus;
}





// TPS2MemCardManager::GetAsyncReturnStatus -- Return the device result of the completed request.
MemCardStatus TPS2MemCardManager::GetAsyncReturnStatus()
{
	return m_AsyncReturnStatus;
}





// TPS2MemCardManager::RegisterAsyncFunction -- Reserve the shared completion slot until the command finishes.
bool TPS2MemCardManager::RegisterAsyncFunction(unsigned int* pReturn, bool (TPS2MemCard::*func)(int), void* ObjPtr)
{

	if (m_bAsyncRunning)
	{
		return false;
	}
	m_AsyncStatus = MemCardStatus::kPending;


	m_bAsyncRunning = true;


	m_pReturnPtr = pReturn;


	m_pAsyncCompletionFunction = reinterpret_cast<bool (TPS2MemCardManager::*)(int)>(func);


	m_pAsyncCompletionFunctionObject = static_cast<TPS2MemCardManager*>(ObjPtr); // QUIRK: Card callbacks pass this as a TPS2MemCard, but the stored receiver is typed as a manager.

	return true;
}





// TPS2MemCardManager::Update
bool TPS2MemCardManager::Update(bool waitForResult)
{

	_UpdateAsync();

	if (waitForResult)
		_UpdateEventsSync();
	else
		_UpdateEventsAsync();

	return true;
}



































// TPS2MemCardManager::_UpdateEventsAsync -- Alternate between starting a query and collecting its result.
void TPS2MemCardManager::_UpdateEventsAsync()
{

	if (m_bAsyncRunning)
		return;


	if (m_eventUpdatePending)
	{
		int r1, r2;
		MemCardStatus syncStatus;

		syncStatus = _AsyncWait(r1, r2, true);


		if (syncStatus == MemCardStatus::kPending)
			return;





		TPS2MemCard* pCard = &m_pCards[m_lastPortUpdated];

		TMemCardStatusChangeEvent event;
		event = GetCardEvent(m_lastPortUpdated, r2);
		if (HandleCardEvent(pCard, event))
		{

			if (event.m_EventType && m_pEventHandler)
				m_pEventHandler->m_EventRecord[event.m_CardNum] = event.m_EventType;
		}


		m_eventUpdatePending = false;
	}

	else
	{
		m_lastPortUpdated++;
		m_lastPortUpdated %= m_NumCards;

		sceMcGetInfo(m_lastPortUpdated, 0, 0, 0, 0);

		m_eventUpdatePending = true;
	}
}





// TPS2MemCardManager::_UpdateEventsSync -- Check every port while the card interface is idle.
void TPS2MemCardManager::_UpdateEventsSync()
{

	if (m_bAsyncRunning)
		return;

	TMemCardStatusChangeEvent event;


	for (unsigned int i = 0; i < m_NumCards; ++i)
	{
		TPS2MemCard* pCard = &m_pCards[i];

		sceMcGetInfo(i, 0, 0, 0, 0);

		int r1, r2;
		_SyncWait(r1, r2, true);

		event.Set(i);
		event = GetCardEvent(i, r2);
		if (HandleCardEvent(pCard, event))
		{

			if (event.m_EventType && m_pEventHandler)
				m_pEventHandler->m_EventRecord[event.m_CardNum] = event.m_EventType;
		}
	}
}





// TPS2MemCardManager::_UpdateAsync -- Publish the command result before calling the completion handler.
void TPS2MemCardManager::_UpdateAsync() // NONMATCHING: the compiler fills the sync branch delay slot and reuses the callback address
{

	if (!m_bAsyncRunning)
		return;






	int r2;
	int r1 = sceMcSync(1, 0, &r2);

	if (r1 == 0)
		return;



	if (r1 == -1)
	{



		m_bAsyncRunning = false;
		m_pReturnPtr = 0;
		m_pAsyncCompletionFunction = 0;
		m_AsyncStatus = MemCardStatus::kCompleted;

		return;
	}


	m_bAsyncRunning = false;
	m_AsyncStatus = MemCardStatus::kCompleted;

	m_AsyncReturnStatus = _ConvertStatus(r2);

	if (m_AsyncReturnStatus == MemCardStatus::kSuccess)
	{
		if (m_pReturnPtr)
		{
			*m_pReturnPtr = r2;
		}


		if (m_pAsyncCompletionFunction && m_pAsyncCompletionFunctionObject)
		{
			(m_pAsyncCompletionFunctionObject->*m_pAsyncCompletionFunction)(r2);
		}
	}


}








// TPS2MemCardManager::GetEventHandler
TMemCardEventHandler* TPS2MemCardManager::GetEventHandler() { return m_pEventHandler; }
