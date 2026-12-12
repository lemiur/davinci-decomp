#ifndef STDGLOBALMOVIESUBTITLES_H
#define STDGLOBALMOVIESUBTITLES_H

#include "StdDynArray.h"
#include "StdIDString.h"
#include "StdHashString.h"

class TTextReader;

class TMovieSubtitleManager
{
public:
	struct TLineEntry
	{
		float m_startTime;
		float m_duration;
		unsigned short m_speaker;
		TIDString m_stringID;
		bool m_bHasSpeaker;
	};

	struct TMovieData
	{
		TArray<TLineEntry> m_dEntry;
	};

	struct TMovieSpeakerData;

	static TMovieSubtitleManager* Create(const TTextReader* pReader);
	char* String(unsigned short idx);
	bool Query(const char* pMovieName, TArray<TLineEntry>& dEntry);

	THashString<TMovieSpeakerData*, 37> m_hMovieSpeakers;
	THashString<TMovieData*, 37> m_hMovie;
	unsigned char unk148[0x24]; // TStrTable m_stringTable
};

#endif
