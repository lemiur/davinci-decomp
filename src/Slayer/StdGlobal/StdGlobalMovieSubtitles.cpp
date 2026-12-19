#include "StdGlobalMovieSubtitles.h"
#include "StdTextReader.h"



bool TMovieSubtitleManager::Query(const char* pMovieName, TArray<TMovieSubtitleManager::TLineEntry>& dEntry)
{
	TMovieData* pDst;
	if (!m_hMovie.Find(pDst, pMovieName))
		return false;

	dEntry = pDst->m_dEntry;
	return true;
}


char* TMovieSubtitleManager::String(unsigned short idx)
{
	return const_cast<char*>(m_stringTable[idx]);
}



TMovieSubtitleManager* TMovieSubtitleManager::Create(const TTextReader* pReader)
{
	TMovieSubtitleManager* pDst = new TMovieSubtitleManager;

	for (int i = 1; i < pReader->nLines; ++i)
	{
		if (!pReader->dLine[i].indexStringCount)
			continue;

		char* pCinematic;
		char buffer[256];

		pCinematic = pReader->GetLineString(i, 0);

		StrCpy(buffer, pCinematic);
		if (char* pTerminate = StrStr(buffer, ":"))
			*pTerminate = 0;

		TMovieData* pData;
		if (!pDst->m_hMovie.Find(pData, buffer))
		{
			pData = new TMovieData;
			pDst->m_hMovie.Insert(buffer, pData);
		}

		TLineEntry entry;
		entry.m_startTime = TOpCharArray::ToFloat(pReader->GetLineString(i, 1));
		entry.m_duration = TOpCharArray::ToFloat(pReader->GetLineString(i, 2));

		if (StrLen(pReader->GetLineString(i, 3)) < 2)
			// The speaker column is empty, or holds a single stray
			// character: the line has no speaker.
			entry.m_bHasSpeaker = false;
		else
		{
			if (!pDst->m_stringTable.Find(pReader->GetLineString(i, 3), entry.m_speaker))
			{
				char* pSpeaker = pReader->GetLineString(i, 3);
				entry.m_speaker = pDst->m_stringTable.Insert(pSpeaker, false);
				entry.m_bHasSpeaker = true; // BUG: existing speakers leave the flag uninitialized.
			}
		}

		entry.m_stringID = TIDString(pReader->GetLineString(i, 4));

		bool inserted = false;
		for (int j = 0; j < pData->m_dEntry.Length(); ++j)
		{
			if (pData->m_dEntry[j].m_startTime > entry.m_startTime)
			{
				pData->m_dEntry.Insert(&pData->m_dEntry[j], entry);
				inserted = true;
				break;
			}
		}
		if (!inserted)
			pData->m_dEntry.Add(entry);
	}
	return pDst;
}
