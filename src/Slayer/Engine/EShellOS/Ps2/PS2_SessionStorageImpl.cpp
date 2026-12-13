#include "StdDynArray.h"
#include "PS2_SessionStorageImpl.h"
#include "crc32.h"
using namespace Sessions;
enum { BLOCK_SHIFT = 10, CARD_BLOCKS = 8000, SESSION_NAME_BUFFER_SIZE = 32 };
// TSessionStorageImpl -- Set up the shared manager and register the event handler.
TSessionStorageImpl::TSessionStorageImpl(const char* pSceName, const char* pIconName, unsigned char numCards, unsigned char iconBreak, unsigned char maxFiles, unsigned char maxSessions)
	: m_iconBreak(iconBreak), m_maxSessions(maxSessions)
{
	StrCpy(m_sceName, pSceName);
	StrCpy(m_iconName, pIconName);
	m_pEventHandler = new TMemCardEventHandler;
	m_pManager = TMemCardManager::Create("ps2", maxFiles, numCards);
	m_pManager->SetEventHandler(m_pEventHandler);
	m_pollCards = false;
	m_ps2IF = new TPS2SessionHelperImpl(this);
}
TSessionStorageInterface* ShellCreateSessionStorageInterface(const char* pSceName, const char* pIconName, unsigned char numCards, unsigned char iconBreak, unsigned char maxFiles, unsigned char maxSessions)
{
	return new TSessionStorageImpl(pSceName, pIconName, numCards, iconBreak, maxFiles, maxSessions);
}





// ClearCardEvents
inline void TSessionStorageImpl::ClearCardEvents()
{
	TMemCardEventHandler* handler = m_pManager->GetEventHandler();
	unsigned int count = m_pManager->GetNumSupportedCards();
	for (unsigned int i = 0; i < count; ++i)
		handler->m_EventRecord[i] = TMemCardEventHandler::None;
}


#include "StdFilePS2MemCard.h"
#include "ps2MemoryCardUtil.h"
#include "stdMemory.h"
// ReplaceCharacter -- Translate the session name in place.
static inline void ReplaceCharacter(char* text, char from, char to)
{
	while (*text != 0)
	{
		if (*text == from)
			*text = to;
		++text;
	}
}
// Find -- Return the first matching index or -1.
static inline int Find(const char* text, const char* search)
{
	const char* found = StrStr(text, search);
	return found ? found - text : -1;
}
// Sessions::TSessionStorageImpl::HandleMemoryDeviceChanges -- Remove missing units and append the newly available ones.
void TSessionStorageImpl::HandleMemoryDeviceChanges(unsigned int insertions, unsigned int removals, TArray<TMemoryUnit>& memoryUnits)
{
	TMemCard* pCard;
	TPS2MemCard* pPS2Card;

	unsigned int maxCards = m_pManager->GetNumSupportedCards();
	for (int iPort = 0; iPort < maxCards; ++iPort)
	{

		pCard = m_pManager->GetCard(iPort);
		if (!pCard)
			return;

		pPS2Card = static_cast<TPS2MemCard*>(pCard);

		if (removals & (iPort + 1))
		{
			memoryUnits.Remove(iPort);
		}
		else if (insertions & (iPort + 1))
		{

			TMemoryUnit memoryUnit;
			memoryUnit.m_port = iPort;
			memoryUnit.m_slot = 0;

			if (System_UpdateMemoryUnit(memoryUnit))
			{
				memoryUnits.Add(memoryUnit);
			}

			pPS2Card->m_bValid = true;
		}
	}
}






















































// Sessions::TSessionStorageImpl::System_InitializeMemoryUnits -- Probe slot zero on each supported port.
bool TSessionStorageImpl::System_InitializeMemoryUnits(TArray<TMemoryUnit>& memoryUnits)
{
	TMemoryUnit memUnit;

	memoryUnits.Clear();

	memUnit.m_slot = 0;
	for (unsigned char i = 0; i < m_pManager->GetNumSupportedCards(); ++i)
	{
		memUnit.m_port = i;

		if (System_UpdateMemoryUnit(memUnit))
		{
			memoryUnits.Add(memUnit);
		}
	}

	return true;
}
// Sessions::TSessionStorageImpl::System_UpdateMemoryUnits -- Apply pending insertions and removals to the unit list.
bool TSessionStorageImpl::System_UpdateMemoryUnits(TArray<TMemoryUnit>& memoryUnits)
{
	TMemCardEventHandler* pEventHandler = m_pManager->GetEventHandler();


	int insertions = 0, removals = 0;

	unsigned int maxCards = m_pManager->GetNumSupportedCards();
	for (int i = 0; i < maxCards; ++i)
	{
		if (pEventHandler->m_EventRecord[i] == TMemCardEventHandler::FormatInserted ||
			pEventHandler->m_EventRecord[i] == TMemCardEventHandler::UnformatInserted)
			insertions |= i + 1;
		else if (pEventHandler->m_EventRecord[i] == TMemCardEventHandler::ValidRemoved)
			removals |= i + 1;
	}


	if (insertions)
	{
		int targetPort = -1;
		for (int iPort = 0; iPort < maxCards; ++iPort)
		{
			if (insertions & (iPort + 1))
				targetPort = iPort;
		}


		if (targetPort != -1 && !m_pManager->IsOccupied(targetPort))
		{
			insertions = 0;

			ClearCardEvents();
		}
	}
	else if (removals)
	{
		int targetPort = -1;
		for (int iPort = 0; iPort < maxCards; ++iPort)
		{
			if (removals & (iPort + 1))
				targetPort = iPort;
		}


		if (targetPort != -1 && m_pManager->IsOccupied(targetPort))
		{
			removals = 0;

			ClearCardEvents();
		}
	}


	if (insertions || removals)
	{
		ClearCardEvents();

		HandleMemoryDeviceChanges(insertions, removals, memoryUnits);
		return true;
	}

	return false;
}
// Sessions::TSessionStorageImpl::System_UpdateMemoryUnit
bool TSessionStorageImpl::System_UpdateMemoryUnit(TMemoryUnit& memoryUnit)
{
	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);

	if (!pCard || !pCard->GetValid())
	{
		memoryUnit.m_personalizedName.Set("Removed");
		memoryUnit.m_status = STATUS_Unavailable;
		memoryUnit.m_availableBlocks = 0;
		memoryUnit.m_totalBlocks = 0;
		return false;
	}

	TPS2MemCard* pPS2Card = static_cast<TPS2MemCard*>(pCard);


	memoryUnit.m_drive = 'F' + 2 * memoryUnit.m_port;



	if (!pPS2Card->m_bFormatted)
	{
		memoryUnit.m_personalizedName.Set("Unformatted");
		memoryUnit.m_status = STATUS_Unformatted;
		memoryUnit.m_availableBlocks = 0;
		memoryUnit.m_totalBlocks = 0;
		memoryUnit.m_id = pCard->GetCardId();
	}
	else if (!pPS2Card->m_FreeBlocks)
	{
		memoryUnit.m_personalizedName.Set("Full");
		memoryUnit.m_status = STATUS_Full;
		memoryUnit.m_availableBlocks = 0;
		memoryUnit.m_totalBlocks = 0;
		memoryUnit.m_id = pCard->GetCardId();
	}
	else if (!pCard->GetValid())
	{
		memoryUnit.m_personalizedName.Set("Unusable");
		memoryUnit.m_status = STATUS_Corrupt;
		memoryUnit.m_availableBlocks = 0;
		memoryUnit.m_totalBlocks = 0;
		memoryUnit.m_id = pCard->GetCardId();
	}
	else
	{


		memoryUnit.m_personalizedName.Set("MU%d", memoryUnit.m_port + 1);
		memoryUnit.m_status = STATUS_Active;
		memoryUnit.m_availableBlocks = pPS2Card->m_FreeBlocks;
		memoryUnit.m_totalBlocks = CARD_BLOCKS;
		memoryUnit.m_id = pCard->GetCardId();
	}

	return true;
}
// Sessions::TSessionStorageImpl::System_SyncWaitUpdateMemoryUnit
bool TSessionStorageImpl::System_SyncWaitUpdateMemoryUnit(TMemoryUnit& memoryUnit)
{


	m_pManager->GetMemoryCardInfo(memoryUnit.m_port);
	return System_UpdateMemoryUnit(memoryUnit);
}
// Sessions::TSessionStorageImpl::System_FormatMemoryUnit
bool TSessionStorageImpl::System_FormatMemoryUnit(TMemoryUnit& memoryUnit)
{

	if (!m_pManager->IsOccupied(memoryUnit.m_port))
		return false;

	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);
	if (!pCard)
		return false;

	if (pCard->Format() != MemCardStatus::kSuccess)
		return false;


	m_pManager->GetMemoryCardInfo(memoryUnit.m_port);
	System_UpdateMemoryUnit(memoryUnit);

	return true;
}
// Sessions::TSessionStorageImpl::Session_UpdateFileDateTime
bool TSessionStorageImpl::Session_UpdateFileDateTime(const char* sessionName, const TMemoryUnit& memoryUnit)
{

	if (!m_pManager->IsOccupied(memoryUnit.m_port))
		return false;


	char formattedName[SESSION_NAME_BUFFER_SIZE];
	StrCpy(formattedName, sessionName);
	ReplaceCharacter(formattedName, ' ', '_');

	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);
	if (!pCard)
		return false;

	TString fullFilePath("/%s%s/%s.%s", m_sceName, formattedName, formattedName, "bin");

	if (!pCard->SetFileDateTime(fullFilePath.pData, true))
	{
		return false;
	}

	return true;
}
// Sessions::TSessionStorageImpl::Session_Open -- Resolve the card directory and open the session file in the requested mode.
TSessionFile TSessionStorageImpl::Session_Open(const char* sessionName, TFileMode fileMode, const TMemoryUnit& memoryUnit)
{

	unsigned int sessionNameLength = StrLen(sessionName);
	if (sessionNameLength > 8)
	{
		return TSessionFile(0);
	}

	char formattedName[SESSION_NAME_BUFFER_SIZE];
	StrCpy(formattedName, sessionName);
	ReplaceCharacter(formattedName, ' ', '_');


	if (!m_pManager->IsOccupied(memoryUnit.m_port))
		return TSessionFile(0);

	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);
	if (!pCard)
		return TSessionFile(0);

	TString fullGameDirectory("/%s%s", m_sceName, formattedName);

	switch (fileMode)
	{
	case FILEMODE_Read:
	case FILEMODE_Write:
	{

		MemCardStatus status = pCard->ChangeDirectory(fullGameDirectory.pData);
		if (!status)


			return TSessionFile(0);

		status = pCard->IsValidDirectory(fullGameDirectory.pData);
		if (!status)


			return TSessionFile(0);
		break;
	}
	case FILEMODE_Create:
	{


		if (pCard->ChangeDirectory(fullGameDirectory.pData) != MemCardStatus::kSuccess)
		{

			if (pCard->CreateDirectory(fullGameDirectory.pData, 0) != MemCardStatus::kSuccess)




				return TSessionFile(0);
		}


		TString fullSaveGameName("%s/%s.%s", fullGameDirectory.pData, formattedName, "bin");


		if (!pCard->CreateFile(fullSaveGameName.pData, TMemCard::ATTR_READ | TMemCard::ATTR_WRITE))
		{



			return TSessionFile(0);
		}



		TString iconTitle("%s%s", m_iconName, formattedName);
		if (!SetupPS2Dir(m_pManager, memoryUnit.m_port, fullGameDirectory, iconTitle, m_iconBreak))




			return TSessionFile(0);


		MemCardStatus status = pCard->ChangeDirectory(fullGameDirectory.pData);
		if (!status)
		{



			return TSessionFile(0);
		}
		break;
	}
	}

	TFileName filename(TString("%s.%s", formattedName, "bin"), DONT_MODIFYCASE);
	TFilePS2MemCard* file = new TFilePS2MemCard(true, filename);

	file->m_pMemCard = pCard;
	unsigned int openMode = 2;
	if (fileMode == FILEMODE_Read)

		openMode = 1;


	if (!file->Open(openMode))
	{



		return TSessionFile(0);
	}

	return TSessionFile(file);
}
// Sessions::TSessionStorageImpl::Session_PostCreate
bool TSessionStorageImpl::Session_PostCreate(const char* sessionName, const TMemoryUnit& memoryUnit)
{
	if (StrLen(sessionName) > 8)
	{
		return false;
	}

	if (!m_pManager->IsOccupied(memoryUnit.m_port))
		return false;

	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);

	if (!pCard)
		return false;

	char formattedName[SESSION_NAME_BUFFER_SIZE];
	StrCpy(formattedName, sessionName);
	ReplaceCharacter(formattedName, ' ', '_');

	TString fullGameDirectory("/%s%s", m_sceName, formattedName);
	TString iconTitle("%s%s", m_iconName, formattedName);

	if (!PostSetupPS2Dir(m_pManager, memoryUnit.m_port, fullGameDirectory, iconTitle, m_iconBreak))
	{
		return false;
	}

	pCard = m_pManager->GetCard(memoryUnit.m_port);

	if (!pCard)
		return false;

	return true;
}
// Sessions::TSessionStorageImpl::GetAllGameDirectories
bool TSessionStorageImpl::GetAllGameDirectories(TArray<TString>& directoryList, const TMemoryUnit& memoryUnit)
{
	MemCardStatus status;



	if (!m_pManager->IsOccupied(memoryUnit.m_port))
		return false;

	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);

	TArray<TString> foundEntries;
	unsigned int numDirOnCard = pCard->GetDirectoryList(foundEntries, &status);
	if (!numDirOnCard)
	{
		return false;
	}


	for (int i = 0; i < numDirOnCard; ++i)
	{
		if (StrStr(foundEntries[i].pData, m_sceName))
		{
			directoryList.Add(foundEntries[i]);

			if (directoryList.Length() >= m_maxSessions)
				break;
		}



	}

	if (!directoryList.Length())
	{
		return false;
	}

	return true;
}
// Sessions::TSessionStorageImpl::Session_Erase -- Remove the browser icons and save directory, then refresh card space.
bool TSessionStorageImpl::Session_Erase(const char* sessionName, TMemoryUnit& memoryUnit)
{
	MemCardStatus status;


	if ((memoryUnit.m_drive - 'F') & 1)


		return false;

	int port = (memoryUnit.m_drive - 'F') >> 1;


	if (!m_pManager->IsOccupied(port))
		return false;

	TMemCard* pCard = m_pManager->GetCard(port);

	TString fullSessionName("%s.%s", sessionName, "bin");

	bool bFoundAndDeleted = false;

	TArray<TString> directoryList;
	if (GetAllGameDirectories(directoryList, memoryUnit))
	{
		for (int i = 0; i < directoryList.Length(); ++i)
		{
			TMemCard::DirEntryItem sessionEntry;
			TString saveSessionPath("/%s/*.%s", directoryList[i].pData, "bin");
			// QUIRK: the original passes a capacity of 18 for one entry.
			if (!pCard->GetFileList(saveSessionPath.pData, &sessionEntry, PS2_CARD_MAX_ENTRIES, &status))
				continue;


			if (!StrCmp(sessionEntry.Name, fullSessionName.pData))
			{

				TString iconName("/%s/icon.ico", directoryList[i].pData);
				TString iconSysName("/%s/icon.sys", directoryList[i].pData);

				status = pCard->DeleteFile(iconName.pData);
				if (status == MemCardStatus::kFailure || status == MemCardStatus::kNoCard)
					return false;

				status = pCard->DeleteFile(iconSysName.pData);
				if (status == MemCardStatus::kFailure || status == MemCardStatus::kNoCard)
					return false;

				status = pCard->DeleteDirectory(directoryList[i].pData);
				if (status == MemCardStatus::kFailure || status == MemCardStatus::kNoCard)
					return false;

				bFoundAndDeleted = true;
				break;
			}
		}
	}

	if (bFoundAndDeleted == false)
		return false;


	m_pManager->GetMemoryCardInfo(memoryUnit.m_port);
	System_UpdateMemoryUnit(memoryUnit);

	return true;
}
// Sessions::TSessionStorageImpl::Session_LastModified -- Read the modification fields from the matching save entry.
bool TSessionStorageImpl::Session_LastModified(TDateTime& output, const char* sessionName, const TMemoryUnit& memoryUnit) const
{
	MemCardStatus status;


	if (!m_pManager->IsOccupied(memoryUnit.m_port))
		return false;

	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);


	TArray<TString> directoryList;
	unsigned int numDirOnCard = pCard->GetDirectoryList(directoryList, &status);
	if (!numDirOnCard)
	{
		return false;
	}

	char formattedName[SESSION_NAME_BUFFER_SIZE];
	StrCpy(formattedName, sessionName);
	ReplaceCharacter(formattedName, ' ', '_');


	TString searchString("%s%s", m_sceName, formattedName);
	searchString.Path_StripExt();
	for (int i = 0; i < numDirOnCard; ++i)
	{
		if (Find(directoryList[i].pData, searchString.pData) != -1)
		{

			TMemCard::DirEntryItem sessionEntry;
			TString saveSessionPath("/%s/*.%s", directoryList[i].pData, "bin");
			// QUIRK: one entry with a maximum count of 18.
			if (!pCard->GetFileList(saveSessionPath.pData, &sessionEntry, PS2_CARD_MAX_ENTRIES, &status))
				return false;

			output.m_year = sessionEntry.Modify.Year;
			output.m_month = sessionEntry.Modify.Month;
			output.m_day = sessionEntry.Modify.Day;
			output.m_hour = sessionEntry.Modify.Hour;
			output.m_minute = sessionEntry.Modify.Minute;
			output.m_second = sessionEntry.Modify.Second;
			return true;
		}
	}

	return false;
}

// Sessions::TSessionStorageImpl::Persistent_Open -- Wrap the session buffer in a memory file.
TSessionFile TSessionStorageImpl::Persistent_Open(TFileMode)
{
	TFileMemory* pFile = new TFileMemory;
	if (!pFile->Open(static_cast<unsigned char*>(g_pPS2SessionBuffer), m_persistentDataSize))
	{




		return TSessionFile(0);
	}

	return TSessionFile(pFile);
}
// Sessions::TSessionStorageImpl::Persistent_Close -- Copy the used portion back to the persistent buffer.
bool TSessionStorageImpl::Persistent_Close(const TSessionFile& file, unsigned int usedSize)
{
	TFileMemory* pFile = static_cast<TFileMemory*>(file.m_file);
	if (!pFile)
	{
		return false;
	}

	pFile->SeekStart(0);
	pFile->Read(g_pPS2SessionBuffer, usedSize);

	return true;
}
// Sessions::TSessionStorageImpl::Query_SessionPreviews -- Translate on-card filenames back into display names.
bool TSessionStorageImpl::Query_SessionPreviews(TArray<TSessionPreview>& output, const TMemoryUnit& memoryUnit)
{
	MemCardStatus status;


	if (!m_pManager->IsOccupied(memoryUnit.m_port))
		return false;

	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);

	TArray<TString> directoryList;
	if (GetAllGameDirectories(directoryList, memoryUnit))
	{
		for (int i = 0; i < directoryList.Length(); ++i)
		{

			TString saveSessionPath("/%s/*.%s", directoryList[i].pData, "bin");
			TMemCard::DirEntryItem sessionEntry;
			if (!pCard->GetFileList(saveSessionPath.pData, &sessionEntry, PS2_CARD_MAX_ENTRIES, &status)) // QUIRK: one entry for 18 results.
				continue;


			char formattedName[SESSION_NAME_BUFFER_SIZE];
			StrCpy(formattedName, sessionEntry.Name);
			ReplaceCharacter(formattedName, '_', ' ');

			output.Add(TSessionPreview(TString(static_cast<const char*>(formattedName))));
		}
	}

	return true;
}
// Sessions::TSessionStorageImpl::CalculateSignature -- Write the CRC of dataSize bytes starting at pData.
bool Sessions::TSessionStorageImpl::CalculateSignature(unsigned char* pSignature, const unsigned char& pData, unsigned int dataSize) const
{
	*reinterpret_cast<unsigned int*>(pSignature) = memcrc32(&pData, dataSize);
	return true;
}




// Sessions::TSessionStorageImpl::Query_NumPorts
int TSessionStorageImpl::Query_NumPorts() const { return 2; }



// Sessions::TSessionStorageImpl::Query_NumSlots
int TSessionStorageImpl::Query_NumSlots() const { return 1; }




// Sessions::TSessionStorageImpl::Query_BytesPerBlock
int TSessionStorageImpl::Query_BytesPerBlock() const { return 1 << BLOCK_SHIFT; }



// Sessions::TSessionStorageImpl::Query_ConvertToBytes
int TSessionStorageImpl::Query_ConvertToBytes(int blocks) { return blocks << BLOCK_SHIFT; }



// Sessions::TSessionStorageImpl::Query_ConvertToBlocks
int TSessionStorageImpl::Query_ConvertToBlocks(int bytes) { return bytes >> BLOCK_SHIFT; }




// Sessions::TPS2SessionHelperImpl::IsCurrentAsyncDone -- Require both completion and a successful result.
bool TPS2SessionHelperImpl::IsCurrentAsyncDone()
{
	if (m_sessionIF->m_pManager->GetAsyncStatus() == MemCardStatus::kCompleted)
	{
		MemCardStatus retVal = m_sessionIF->m_pManager->GetAsyncReturnStatus();

		if (retVal != MemCardStatus::kSuccess)
			return false;
		return true;
	}
	return false;


}



// Sessions::TPS2SessionHelperImpl::WaitDoneAllAsyncProcesses
bool TPS2SessionHelperImpl::WaitDoneAllAsyncProcesses() { return m_sessionIF->m_pManager->WaitForAllPendingAsync(); }



// Sessions::TPS2SessionHelperImpl::PollMemoryCards
void TPS2SessionHelperImpl::PollMemoryCards()
{
	if (m_sessionIF->m_pollCards)
		m_sessionIF->m_pManager->Update(false);
}
