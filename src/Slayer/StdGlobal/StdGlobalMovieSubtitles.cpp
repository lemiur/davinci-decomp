#include "StdGlobalMovieSubtitles.h"




bool TMovieSubtitleManager::Query(const char* pMovieName, TArray<TMovieSubtitleManager::TLineEntry>& dEntry) // NONMATCHING: needs the bool Find(T&, const char*) overload and inline HashKey and Compare in StdHashString.h
{
	TMovieData* pDst = m_hMovie.Find(pMovieName);
	if (!pDst)
		return false;

	dEntry = pDst->m_dEntry;
	return true;
}


// char* TMovieSubtitleManager::String(unsigned short idx) // NONMATCHING: needs TStrTable in StdStringTable.h
// {
// 	return m_stringTable[idx];
// }



// TMovieSubtitleManager* TMovieSubtitleManager::Create(const TTextReader* pReader) // NONMATCHING: needs TStrTable in StdStringTable.h and Find in StdHashString.h
// {
// 	TMovieSubtitleManager* pDst = new TMovieSubtitleManager;

// 	for (int i = 1; i < pReader->nLines; ++i)
// 	{
// 		if (!pReader->dLine[i].indexStringCount)
// 			continue;

// 		char* pCinematic;
// 		char buffer[256];

// 		pCinematic = pReader->GetLineString(i, 0);

// 		StrCpy(buffer, pCinematic);
// 		char* pTerminate = StrStr(buffer, ":");
// 		if (pTerminate)
// 			*pTerminate = 0;
// 		TMovieData* pData;
// 		if (!pDst->m_hMovie.Find(pData, buffer))
// 		{
// 			pData = new TMovieData;
// 			pDst->m_hMovie.Insert(buffer, pData);
// 		}

// 		TLineEntry entry;
// 		entry.m_startTime = TOpCharArray::ToFloat(pReader->GetLineString(i, 1));
// 		entry.m_duration = TOpCharArray::ToFloat(pReader->GetLineString(i, 2));

// 		if (StrLen(pReader->GetLineString(i, 3)) < 2)
// 		{

// 			entry.m_bHasSpeaker = false;
// 		}
// 		else
// 		{
// 			char* pSpeaker = pReader->GetLineString(i, 3);
// 			if (!pDst->m_stringTable.Find(pSpeaker, entry.m_speaker))
// 			{
// 				entry.m_speaker = pDst->m_stringTable.Insert(pReader->GetLineString(i, 3), false);
// 				entry.m_bHasSpeaker = true; // BUG: existing speakers leave the flag uninitialized.
// 			}
// 		}

// 		entry.m_stringID = TIDString(pReader->GetLineString(i, 4));

// 		bool inserted = false;
// 		for (int j = 0; j < pData->m_dEntry.Length(); ++j)
// 		{
// 			if (pData->m_dEntry[j].m_startTime <= entry.m_startTime)
// 				continue;
// 			pData->m_dEntry.Insert(pData->m_dEntry.Begin() + j, entry);
// 			inserted = true;
// 			break;
// 		}
// 		if (!inserted)
// 			pData->m_dEntry.Add(entry);
// 	}

// 	return pDst;
// }
