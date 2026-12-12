#include "StdDynArray.h"
#include "PS2_SessionStorageImpl.h"
extern "C" unsigned int memcrc32(const void*, unsigned int);
using namespace Sessions;

enum { BLOCK_SHIFT = 10 };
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






inline void TSessionStorageImpl::ClearCardEvents()
{
	TMemCardEventHandler* handler = m_pManager->GetEventHandler();
	unsigned int count = m_pManager->GetNumSupportedCards();
	for (unsigned int i = 0; i < count; ++i)
		handler->m_EventRecord[i] = TMemCardEventHandler::NO_EVENT;
}




#include "ps2MemoryCardUtil.h"

char* StrStr(const char*, const char*);

static inline void ReplaceCharacter(char* text, char from, char to)
{
	while (*text)
	{
		if (*text == from)
			*text = to;
		++text;
	}
}





// void TSessionStorageImpl::HandleMemoryDeviceChanges(unsigned int insertions, unsigned int removals, TArray<TMemoryUnit>& memoryUnits) // NONMATCHING: needs TArrayImpl::Remove, Add in StdDynArray.hpp and TString lifetime in StdString.h
// {
// 	TMemCard* pCard;
// 	TPS2MemCard* pPS2Card;

// 	unsigned int maxCards = m_pManager->GetNumSupportedCards();
// 	for (int iPort = 0; iPort < maxCards; ++iPort)
// 	{

// 		pCard = m_pManager->GetCard(iPort);
// 		if (!pCard)
// 			return;

// 		pPS2Card = static_cast<TPS2MemCard*>(pCard);

// 		if (removals & (iPort + 1))
// 		{
// 			memoryUnits.Remove(iPort);
// 		}
// 		else if (insertions & (iPort + 1))
// 		{

// 			TMemoryUnit memoryUnit;
// 			memoryUnit.m_port = iPort;
// 			memoryUnit.m_slot = 0;

// 			if (System_UpdateMemoryUnit(memoryUnit))
// 			{
// 				memoryUnits.Add(memoryUnit);
// 			}

// 			pPS2Card->m_bValid = true;
// 		}
// 	}
// }























































// bool TSessionStorageImpl::System_InitializeMemoryUnits(TArray<TMemoryUnit>& memoryUnits) // NONMATCHING: needs Clear and Add in StdDynArray.hpp and TString lifetime in StdString.h
// {
// 	TMemoryUnit memUnit;

// 	memoryUnits.Clear();


// 	for (unsigned char i = 0; i < m_pManager->GetNumSupportedCards(); ++i)
// 	{
// 		memUnit.m_port = i;
// 		memUnit.m_slot = 0;
// 		if (System_UpdateMemoryUnit(memUnit))
// 		{
// 			memoryUnits.Add(memUnit);
// 		}
// 	}

// 	return true;
// }

bool TSessionStorageImpl::System_UpdateMemoryUnits(TArray<TMemoryUnit>& memoryUnits)
{
	TMemCardEventHandler* pEventHandler = m_pManager->GetEventHandler();


	int insertions = 0, removals = 0;

	unsigned int maxCards = m_pManager->GetNumSupportedCards();
	for (int i = 0; i < maxCards; ++i)
	{
		if (pEventHandler->m_EventRecord[i] == TMemCardEventHandler::INSERTED ||
			pEventHandler->m_EventRecord[i] == TMemCardEventHandler::UNFORMATTED_CARD)
			insertions |= i + 1;
		else if (pEventHandler->m_EventRecord[i] == TMemCardEventHandler::REMOVED)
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

// bool TSessionStorageImpl::System_UpdateMemoryUnit(TMemoryUnit& memoryUnit) // NONMATCHING: needs TString::Set in StdString.h
// {
// 	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);

// 	if (!pCard || !pCard->GetValid())
// 	{
// 		memoryUnit.m_personalizedName.Set("Removed");
// 		memoryUnit.m_status = REMOVED;
// 		memoryUnit.m_availableBlocks = 0;
// 		memoryUnit.m_totalBlocks = 0;
// 		return false;
// 	}

// 	TPS2MemCard* pPS2Card = static_cast<TPS2MemCard*>(pCard);


// 	memoryUnit.m_drive = 'F' + 2 * memoryUnit.m_port;



// 	if (!pPS2Card->m_bFormatted)
// 	{
// 		memoryUnit.m_personalizedName.Set("Unformatted");
// 		memoryUnit.m_status = UNFORMATTED;
// 		memoryUnit.m_availableBlocks = 0;
// 		memoryUnit.m_totalBlocks = 0;
// 		memoryUnit.m_id = pCard->GetCardId();
// 	}
// 	else if (!pPS2Card->m_FreeBlocks)
// 	{
// 		memoryUnit.m_personalizedName.Set("Full");
// 		memoryUnit.m_status = FULL;
// 		memoryUnit.m_availableBlocks = 0;
// 		memoryUnit.m_totalBlocks = 0;
// 		memoryUnit.m_id = pCard->GetCardId();
// 	}
// 	else if (!pCard->GetValid())
// 	{
// 		memoryUnit.m_personalizedName.Set("Unusable");
// 		memoryUnit.m_status = UNUSABLE;
// 		memoryUnit.m_availableBlocks = 0;
// 		memoryUnit.m_totalBlocks = 0;
// 		memoryUnit.m_id = pCard->GetCardId();
// 	}
// 	else
// 	{

// 		memoryUnit.m_personalizedName.Set("MU%d", memoryUnit.m_port + 1);
// 		memoryUnit.m_status = READY;
// 		memoryUnit.m_availableBlocks = pPS2Card->m_FreeBlocks;
// 		memoryUnit.m_totalBlocks = 8000;
// 		memoryUnit.m_id = pCard->GetCardId();
// 	}

// 	return true;
// }


bool TSessionStorageImpl::System_SyncWaitUpdateMemoryUnit(TMemoryUnit& memoryUnit)
{


	m_pManager->GetMemoryCardInfo(memoryUnit.m_port);
	return System_UpdateMemoryUnit(memoryUnit);
}

bool TSessionStorageImpl::System_FormatMemoryUnit(TMemoryUnit& memoryUnit)
{

	if (!m_pManager->IsOccupied(memoryUnit.m_port))
		return false;

	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);
	if (!pCard)
		return false;

	if (pCard->Format().m_StatusCode != MemCard::SUCCESS)
		return false;


	m_pManager->GetMemoryCardInfo(memoryUnit.m_port);
	System_UpdateMemoryUnit(memoryUnit);

	return true;
}

// bool TSessionStorageImpl::Session_UpdateFileDateTime(const char* sessionName, const TMemoryUnit& memoryUnit) // NONMATCHING: needs TString formatting constructor and destructor in StdString.h
// {

// 	if (!m_pManager->IsOccupied(memoryUnit.m_port))
// 		return false;


// 	char formattedName[32];
// 	StrCpy(formattedName, sessionName);
// 	ReplaceCharacter(formattedName, ' ', '_');

// 	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);
// 	if (!pCard)
// 		return false;

// 	TString fullFilePath("/%s%s/%s.%s", m_sceName, formattedName, formattedName, "bin");

// 	if (!pCard->SetFileDateTime(fullFilePath.pData, true))
// 	{
// 		return false;
// 	}

// 	return true;
// }

// TSessionFile TSessionStorageImpl::Session_Open(const char* sessionName, TFileMode fileMode, const TMemoryUnit& memoryUnit) // NONMATCHING: needs TString formatting and lifetime in StdString.h and TFileName string constructor in StdFileName.h
// {

// 	unsigned int sessionNameLength = StrLen(sessionName);
// 	if (sessionNameLength > 8)
// 	{
// 		return TSessionFile(0);
// 	}

// 	char formattedName[32];
// 	StrCpy(formattedName, sessionName);
// 	ReplaceCharacter(formattedName, ' ', '_');


// 	if (!m_pManager->IsOccupied(memoryUnit.m_port))
// 		return TSessionFile(0);

// 	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);
// 	if (!pCard)
// 		return TSessionFile(0);

// 	TString fullGameDirectory("/%s%s", m_sceName, formattedName);

// 	switch (fileMode)
// 	{
// 	case WRITE_FILE:
// 	case READ_FILE:
// 	{

// 		MemCardStatus status = pCard->ChangeDirectory(fullGameDirectory.pData);
// 		if (!status.m_bStatus)
// 			return TSessionFile(0);

// 		status = pCard->IsValidDirectory(fullGameDirectory.pData);

// 		if (!status.m_bStatus)
// 			return TSessionFile(0);

// 		break;
// 	}
// 	case CREATE_FILE:
// 	{




// 		if (pCard->ChangeDirectory(fullGameDirectory.pData).m_StatusCode != MemCard::SUCCESS)
// 		{

// 			if (pCard->CreateDirectory(fullGameDirectory.pData, 0).m_StatusCode != MemCard::SUCCESS)
// 				return TSessionFile(0);
// 		}


// 		TString fullSaveGameName("%s/%s.%s", fullGameDirectory.pData, formattedName, "bin");



// 		if (!pCard->CreateFile(fullSaveGameName.pData, 6).m_bStatus)
// 		{

// 			return TSessionFile(0);
// 		}



// 		TString iconTitle("%s%s", m_iconName, formattedName);




// 		if (!SetupPS2Dir(m_pManager, memoryUnit.m_port, fullGameDirectory, iconTitle, m_iconBreak))
// 			return TSessionFile(0);




// 		MemCardStatus status = pCard->ChangeDirectory(fullGameDirectory.pData);
// 		if (!status.m_bStatus)
// 		{
// 			return TSessionFile(0);
// 		}
// 		break;
// 	}
// 	}

// 	TFileName filename(TString("%s.%s", formattedName, "bin"));
// 	TFilePS2MemCard* file = new TFilePS2MemCard(true, filename);


// 	file->m_pMemCard = pCard;
// 	unsigned int openMode = 2;
// 	if (fileMode == READ_FILE)
// 		openMode = 1;


// 	if (!file->Open(openMode))
// 	{



// 		return TSessionFile(0);
// 	}

// 	return TSessionFile(file);
// }







// bool TSessionStorageImpl::Session_PostCreate(const char* sessionName, const TMemoryUnit& memoryUnit) // NONMATCHING: needs TString constructors and destructor in StdString.h
// {
// 	if (StrLen(sessionName) > 8)
// 	{
// 		return false;
// 	}

// 	if (!m_pManager->IsOccupied(memoryUnit.m_port))
// 		return false;

// 	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);

// 	if (!pCard)
// 		return false;

// 	char formattedName[32];
// 	StrCpy(formattedName, sessionName);
// 	ReplaceCharacter(formattedName, ' ', '_');

// 	TString fullGameDirectory("/%s%s", m_sceName, formattedName);
// 	TString iconTitle("%s%s", m_iconName, formattedName);

// 	if (!PostSetupPS2Dir(m_pManager, memoryUnit.m_port, fullGameDirectory, iconTitle, m_iconBreak))
// 	{
// 		return false;
// 	}

// 	pCard = m_pManager->GetCard(memoryUnit.m_port);

// 	if (!pCard)
// 		return false;

// 	return true;
// }

bool TSessionStorageImpl::GetAllGameDirectories(TArray<TString>& directoryList, const TMemoryUnit& memoryUnit) // NONMATCHING: needs TString destruction in StdString.h for the foundEntries cleanup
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

// bool TSessionStorageImpl::Session_Erase(const char* sessionName, TMemoryUnit& memoryUnit) // NONMATCHING: needs TString constructors and destructor in StdString.h
// {
// 	MemCardStatus status;


// 	if ((memoryUnit.m_drive - 'F') & 1)
// 		return false;


// 	int port = (memoryUnit.m_drive - 'F') >> 1;


// 	if (!m_pManager->IsOccupied(port))
// 		return false;

// 	TMemCard* pCard = m_pManager->GetCard(port);

// 	TString fullSessionName("%s.%s", sessionName, "bin");

// 	bool bFoundAndDeleted = false;

// 	TArray<TString> directoryList;
// 	if (GetAllGameDirectories(directoryList, memoryUnit))
// 	{
// 		for (int i = 0; i < directoryList.Length(); ++i)
// 		{
// 			TMemCard::DirEntryItem sessionEntry;
// 			TString saveSessionPath("/%s/*.%s", directoryList[i].pData, "bin");
// 			// QUIRK: the original passes a capacity of 18 for one entry.
// 			if (!pCard->GetFileList(saveSessionPath.pData, &sessionEntry, 18, &status))
// 				continue;


// 			if (!StrCmp(sessionEntry.Name, fullSessionName.pData))
// 			{

// 				TString iconName("/%s/icon.ico", directoryList[i].pData);
// 				TString iconSysName("/%s/icon.sys", directoryList[i].pData);

// 				status = pCard->DeleteFile(iconName.pData);
// 				if (status.m_StatusCode == MemCard::ERROR || status.m_StatusCode == MemCard::IO_ERROR)
// 					return false;

// 				status = pCard->DeleteFile(iconSysName.pData);
// 				if (status.m_StatusCode == MemCard::ERROR || status.m_StatusCode == MemCard::IO_ERROR)
// 					return false;

// 				status = pCard->DeleteDirectory(directoryList[i].pData);
// 				if (status.m_StatusCode == MemCard::ERROR || status.m_StatusCode == MemCard::IO_ERROR)
// 					return false;

// 				bFoundAndDeleted = true;
// 				break;
// 			}
// 		}
// 	}

// 	if (!bFoundAndDeleted)
// 		return false;


// 	m_pManager->GetMemoryCardInfo(memoryUnit.m_port);
// 	System_UpdateMemoryUnit(memoryUnit);

// 	return true;
// }


// bool TSessionStorageImpl::Session_LastModified(TDateTime& output, const char* sessionName, const TMemoryUnit& memoryUnit) const // NONMATCHING: needs TString formatting, Path_StripExt, Find and destruction in StdString.h
// {
// 	MemCardStatus status;


// 	if (!m_pManager->IsOccupied(memoryUnit.m_port))
// 		return false;

// 	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);


// 	TArray<TString> directoryList;
// 	unsigned int numDirOnCard = pCard->GetDirectoryList(directoryList, &status);
// 	if (!numDirOnCard)
// 	{
// 		return false;
// 	}

// 	char formattedName[32];
// 	StrCpy(formattedName, sessionName);
// 	ReplaceCharacter(formattedName, ' ', '_');


// 	TString searchString("%s%s", m_sceName, formattedName);
// 	searchString.Path_StripExt();
// 	for (int i = 0; i < numDirOnCard; ++i)
// 	{
// 		if (directoryList[i].Find(searchString.pData) != -1)
// 		{

// 			TMemCard::DirEntryItem sessionEntry;
// 			TString saveSessionPath("/%s/*.%s", directoryList[i].pData, "bin");
// 			// QUIRK: one entry with a maximum count of 18.
// 			if (!pCard->GetFileList(saveSessionPath.pData, &sessionEntry, 18, &status))
// 				return false;

// 			output.m_year = sessionEntry.Modify.Year;
// 			output.m_month = sessionEntry.Modify.Month;
// 			output.m_day = sessionEntry.Modify.Day;
// 			output.m_hour = sessionEntry.Modify.Hour;
// 			output.m_minute = sessionEntry.Modify.Minute;
// 			output.m_second = sessionEntry.Modify.Second;
// 			return true;
// 		}
// 	}

// 	return false;
// }


TSessionFile TSessionStorageImpl::Persistent_Open(TFileMode)
{
	TFileMemory* pFile = new TFileMemory;
	if (!pFile->Open(static_cast<unsigned char*>(g_pPS2SessionBuffer), m_persistentDataSize))
	{




		return TSessionFile(0);
	}

	return TSessionFile(pFile);
}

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

// bool TSessionStorageImpl::Query_SessionPreviews(TArray<TSessionPreview>& output, const TMemoryUnit& memoryUnit) // NONMATCHING: needs TString constructors and destructor in StdString.h and Add in StdDynArray.hpp
// {
// 	MemCardStatus status;


// 	if (!m_pManager->IsOccupied(memoryUnit.m_port))
// 		return false;

// 	TMemCard* pCard = m_pManager->GetCard(memoryUnit.m_port);

// 	TArray<TString> directoryList;
// 	if (GetAllGameDirectories(directoryList, memoryUnit))
// 	{
// 		for (int i = 0; i < directoryList.Length(); ++i)
// 		{

// 			TString saveSessionPath("/%s/*.%s", directoryList[i].pData, "bin");
// 			TMemCard::DirEntryItem sessionEntry;
// 			if (!pCard->GetFileList(saveSessionPath.pData, &sessionEntry, 18, &status)) // QUIRK: one entry for 18 results.
// 				continue;


// 			char formattedName[32];
// 			StrCpy(formattedName, sessionEntry.Name);
// 			ReplaceCharacter(formattedName, '_', ' ');

// 			output.Add(TSessionPreview(TString(formattedName)));
// 		}
// 	}

// 	return true;
// }

bool Sessions::TSessionStorageImpl::CalculateSignature(unsigned char* pSignature, const unsigned char& pData, unsigned int dataSize) const
{
	*reinterpret_cast<unsigned int*>(pSignature) = memcrc32(&pData, dataSize);
	return true;
}





int TSessionStorageImpl::Query_NumPorts() const { return 2; }




int TSessionStorageImpl::Query_NumSlots() const { return 1; }





int TSessionStorageImpl::Query_BytesPerBlock() const { return 1 << BLOCK_SHIFT; }




int TSessionStorageImpl::Query_ConvertToBytes(int blocks) { return blocks << BLOCK_SHIFT; }




int TSessionStorageImpl::Query_ConvertToBlocks(int bytes) { return bytes >> BLOCK_SHIFT; }





bool TPS2SessionHelperImpl::IsCurrentAsyncDone() // NONMATCHING: needs MemCardStatus copy and assignment in StdFilePS2MemCard.h
{
	if (m_sessionIF->m_pManager->GetAsyncStatus().m_StatusCode == MemCard::COMPLETE)
	{
		MemCardStatus retVal = m_sessionIF->m_pManager->GetAsyncReturnStatus();

		if (retVal.m_StatusCode == MemCard::SUCCESS)
			return true;
	}

	return false;


}




bool TPS2SessionHelperImpl::WaitDoneAllAsyncProcesses() { return m_sessionIF->m_pManager->WaitForAllPendingAsync(); }




void TPS2SessionHelperImpl::PollMemoryCards()
{
	if (m_sessionIF->m_pollCards)
		m_sessionIF->m_pManager->Update(false);
}
