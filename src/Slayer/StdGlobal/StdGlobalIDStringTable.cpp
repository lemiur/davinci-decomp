#include "StdMapSequencer.h"
#include "EngineMain.h"
#include "StdSimple.h"
#include "stdMemory.h"
#include "StdGlobalIDStringTable.h"
#include "GameAPIScene.h"
#include "StdFile.h"
#include <algorithm>
namespace localization
{
namespace
{
inline int FindPlatform(const char* name, const char* platformString)
{
	const char* match = StrStr(name, platformString);
	return match ? match - name : -1;
}

}

class TTextTable
{
public:
	struct TRecord
	{
		TIDString id;
		int text;
		int lineNum;
		TRecord() {}
		TRecord(const TIDString& key, int offset, int line) : id(key), text(offset), lineNum(line) {}
		bool operator<(const TRecord& other) const
		{
			return id == other.id ? lineNum < other.lineNum : id.m_CRC < other.id.m_CRC;
		}
		bool operator<(const TIDString& key) const { return id.m_CRC < key.m_CRC; }
	};

	TArray<TRecord> m_Text;
	TArray<unsigned char> m_Data;

	static TTextTable* Create(TArchive& a, int archiveLength, const TFileName& fn)
	{
		TTextTable* table = new TTextTable;
		if (archiveLength)
			table->Append(a, archiveLength, fn);
		return table;
	}
	TText GetLocalText(const TIDString& key) const
	{
		const TRecord* record = std::lower_bound(m_Text.Begin(), m_Text.End(), key);
		if (m_Text.End() == record)
			return TText();
		if (record->id != key)
			return TText();
		return TText(const_cast<unsigned char*>(m_Data.Begin() + record->text));
	}

	void Append(TArchive& a, int archiveLength, const TFileName& fn);
};
namespace
{



































void ParseLine(const unsigned char* lineBegin, const unsigned char* end, const unsigned char*& lineEnd, const unsigned char*& nextLineBegin)
{
	lineEnd = lineBegin;
	nextLineBegin = end;
	for (;;)
	{
		if (lineEnd == end)
			return;
		if (*lineEnd == '\r' || *lineEnd == '\n')
			break;
		++lineEnd;
	}

	nextLineBegin = lineEnd;
	for (;;)
	{
		if (nextLineBegin == end)
			return;
		if (*nextLineBegin == '\n')
			break;
		++nextLineBegin;
	}
	++nextLineBegin;
}







TIDString ParseTextTableEntry(const unsigned char* lineBegin, const unsigned char* lineEnd, const unsigned char*& textBegin, bool& earlyExitParsing) // NONMATCHING: idBegin uses the incoming lineBegin register instead of the saved iterator
{
	earlyExitParsing = false;
	const unsigned char* i = lineBegin;
	if (*i != '[')
		return TIDString();
	const unsigned char* idBegin = i + 1;
	while (i != lineEnd && *i != ']')
		++i;
	if (i == lineEnd)
		return TIDString();

	static bool shellMode = IStandard->base.pIF->pMapSequencer ? IStandard->base.pIF->pMapSequencer->InShellMode() : true;

	char ascii[1024];

	if (i - idBegin > sizeof(ascii))
		return TIDString();
	char* conv = ascii;
	for (const unsigned char* j = idBegin; j != i; ++j)
	{
		if (*j > 255) // QUIRK: the byte input still has the original range check.
			return TIDString();
		*conv = *j;
		++conv;
	}








	TIDString id;
	{
		TString tag(conv - ascii, ascii);






		const char* platformString = "_PS2";

		int pos = FindPlatform(*tag, platformString);





		if (pos >= 0)
			tag.SetLength(pos);

		id = TIDString(tag);

		if (!shellMode && !StrCmp(*tag, "BELOW_HERE_ARE_SHELL_ONLY_STRINGS"))
			earlyExitParsing = true;
	}
	++i;
	while (i != lineEnd && *i == ' ' || *i == '\t') // BUG: the tab test also runs at lineEnd.
		++i;
	textBegin = i;
	return id;
}
}









void TTextTable::Append(TArchive& a, int length, const TFileName&) // NONMATCHING: buffer iterators and line scan allocate different registers
{




	TArray<unsigned char> buffer;
	buffer.SetLength(length);
	a.Serialize(buffer.Begin(), length);























	int tableEntriesCount = 0;
	int numBytes = 0;
	bool earlyExitParsing;
	{
		const unsigned char* lineEnd;
		const unsigned char* end = buffer.End();
		const unsigned char* nextLineBegin;
		for (const unsigned char* lineBegin = buffer.Begin(); lineBegin != end; lineBegin = nextLineBegin)
		{
			ParseLine(lineBegin, end, lineEnd, nextLineBegin);
			while (lineBegin != end && (*lineBegin == ' ' || *lineBegin == '\t'))
				++lineBegin;

			if (lineBegin == lineEnd || *lineBegin == '#')
				continue;
			const unsigned char* textBegin;
			++tableEntriesCount;
			TIDString id = ParseTextTableEntry(lineBegin, lineEnd, textBegin, earlyExitParsing);
			if (earlyExitParsing)
				break;
			if (!id.m_CRC)
				continue;
			if (*textBegin == '#')
				++textBegin;
			numBytes += 2;
			numBytes += lineEnd - textBegin;
			++numBytes;
		}
		m_Text.Reserve(tableEntriesCount);
		m_Data.Reserve(numBytes);
	}
	{
		int lineCounter = 0;
		const unsigned char* end = buffer.End();
		const unsigned char* lineEnd, *nextLineBegin;
		for (const unsigned char* lineBegin = buffer.Begin(); lineBegin != end; lineBegin = nextLineBegin, ++lineCounter)
		{
			ParseLine(lineBegin, end, lineEnd, nextLineBegin);
			while (lineBegin != end && (*lineBegin == ' ' || *lineBegin == '\t'))
				++lineBegin;

			if (lineBegin == lineEnd || *lineBegin == '#')
				continue;
			const unsigned char* textBegin;

			TIDString id = ParseTextTableEntry(lineBegin, lineEnd, textBegin, earlyExitParsing);
			if (earlyExitParsing)
				break;
			if (!id.m_CRC)
				continue;












			if (*textBegin == '#')
				++textBegin;






			m_Text.Add(TRecord(id, m_Data.Length(), lineCounter));

			unsigned short len = lineEnd - textBegin;
			m_Data.Add(len >> 8);
			m_Data.Add(len & 255);
			m_Data.Add(textBegin, lineEnd);

			m_Data.Add(0);
		}
	}
	m_Text.Compact();
	m_Data.Compact();
	std::sort(m_Text.Begin(), m_Text.End());
}





























void* ResourceSerializeTextTable(TArchive& a, int archiveLength, const TFileName& fn)
{
	TTextTable* table = TTextTable::Create(a, archiveLength, fn);
	return table;
}

void ResourceFreeTextTable(void* p)
{
	delete static_cast<TTextTable*>(p);
}
}
#include "StdTextReader.h"
namespace
{
class TStringTable_Implementation : public TStringTable
{
public:
	class TNameTable
	{
	public:
		struct TEntry
		{
			TIDString key;
			int idx;
			TEntry(const TIDString& k, int i);
			bool operator<(const TEntry& other) const { return key.m_CRC < other.key.m_CRC; }
		};
		TArray<TEntry> m_Index;
		TArray<char> m_Data;
		void GetNameIDList(TArray<TIDString>& dst) const;
		void Append(TTextReader& r);
		inline void ReserveMemory(TTextReader& r);
		static inline bool L_ReadString(TTextReader& r, char* pOutput, char* outputTag, int& dataLen, unsigned int& scanLine);
		explicit TNameTable(TTextReader& r);
		const char* GetName(const TIDString& key) const;
	};
	TArray<TNameTable*> m_NameTables;
	TArray<localization::TTextTable*> m_LanguageTables;
	virtual int LoadLanguageTable(const char* pszFile, int tableID);
	virtual localization::TText GetLocalText(const TIDString& key, int tableID) const;
	virtual int LoadNameTable(const char* pszFile, int tableID);
	virtual const char* GetName(const TIDString& key, int tableID) const;
	virtual void GetNameIDList(TArray<TIDString>& dst, int tableID) const;
};

inline TStringTable_Implementation::TNameTable::TNameTable(TTextReader& r) { m_Data.Add(0); Append(r); }


void TStringTable_Implementation::TNameTable::Append(TTextReader& r) // NONMATCHING: ReserveMemory and L_ReadString stay out of line
{
	int appendPosition = m_Data.Length();
	ReserveMemory(r);
	for (unsigned int i = 0, end = r.nLines; i != end;)
	{
		int len;
		char tag[256];
		char contents[4096];
		if (!L_ReadString(r, contents, tag, len, i))
			continue;








		const char* platformString = "_PS2";
		char* pTagPlatform = StrStr(tag, platformString);
		if (pTagPlatform)
			*pTagPlatform = 0;




		m_Index.Add(TEntry(TIDString(tag), appendPosition));
		StrCpy(&m_Data[appendPosition], contents);
		appendPosition += StrLen(contents);
		m_Data[appendPosition] = 0;
		++appendPosition;
	}
	std::sort(m_Index.Begin(), m_Index.End());
}

inline const char* TStringTable_Implementation::TNameTable::GetName(const TIDString& key) const
{
	const TEntry* entry = std::lower_bound(m_Index.Begin(), m_Index.End(), TEntry(key, 0));
	if (m_Index.End() == entry)
		return m_Data.Begin();
	if (entry->key != key)
		return m_Data.Begin();
	return m_Data.Begin() + entry->idx;
}
inline void TStringTable_Implementation::TNameTable::GetNameIDList(TArray<TIDString>& dst) const
{
	dst.Reserve(dst.Length() + m_Index.Length());
	for (int i = 0, n = m_Index.Length(); i != n; ++i)
		dst.Add(m_Index[i].key);
}












TStringTable_Implementation::TNameTable::TEntry::TEntry(const TIDString& k, int i) : key(k), idx(i) {}









inline void TStringTable_Implementation::TNameTable::ReserveMemory(TTextReader& r) // NONMATCHING: L_ReadString stays out of line
{
	int nString = 0;
	int nByteValue = 0;
	for (unsigned int i = 0, end = r.nLines; i != end;)
	{
		int len;
		if (L_ReadString(r, 0, 0, len, i))
		{
			++nString;
			nByteValue += len + 1;
		}
	}
	m_Data.SetLength(m_Data.Length() + nByteValue, 0);
	m_Index.Reserve(m_Index.Length() + nString);
}

inline bool TStringTable_Implementation::TNameTable::L_ReadString(TTextReader& r, char* pOutput, char* outputTag, int& dataLen, unsigned int& scanLine)
{
	char szID[1024];

	char* pc0 = r.GetLineString(scanLine, 0);


	if (!pc0 || *pc0 == '#' || *pc0 != '[')
	{
		++scanLine;
		return false;
	}

	++pc0;

	char* pcTmp = szID;


	while (*pc0 && *pc0 != ']')
	{
		*pcTmp++ = *pc0++;
	}



	*pcTmp = 0;
	if (outputTag)
		StrCpy(outputTag, szID);

	++pc0;

	while (*pc0 == ' ' || *pc0 == '\t')
		++pc0;


	if (pOutput)
	{
		StrCpy(pOutput, pc0);
		++scanLine;

		while (true)
		{
			char* pData = r.GetLineString(scanLine, 0);
			if (!pData || !StrLen(pData))
				break;

			if (*pData != ' ' && *pData != '\t')
				break;

			while (*pData == ' ' || *pData == '\t')
				++pData;


			StrCat(pOutput, pData);
			++scanLine;
		}
		dataLen = StrLen(pOutput);
	}
	else
	{
		dataLen = StrLen(pc0);
		++scanLine;

		while (true)
		{
			char* pData = r.GetLineString(scanLine, 0);
			if (!pData || !StrLen(pData))
				break;

			if (*pData != ' ' && *pData != '\t')
				break;

			while (*pData == ' ' || *pData == '\t')
				++pData;

			dataLen += StrLen(pData);
			++scanLine;
		}
	}
	return true;
}





int TStringTable_Implementation::LoadLanguageTable(const char* pszFile, int tableID)
{


	TString strLangFile(pszFile);
	strLangFile.Append(IStandard->base.pIF->pLanguageString_text); // QUIRK: the constructed path is unused.




	TString english("GameInfo\\Strings\\%s", pszFile);
	TString localized(english);
	localized.Append(IStandard->base.pIF->pLanguageString_text);
	english.Append(".str");
	localized.Append(".str");


	int returnValue = tableID;
	TFileReadStream f(localized, -1);
	if (!f.Open() && !f.Open(english, FILE_READ))
	{




		returnValue = -1;
	}


	else if (f.Length())
	{
		if (tableID < m_LanguageTables.Length())
		{
			TArchiveReadFile a(f, false);
			if (localization::TTextTable*& table = m_LanguageTables[tableID])
				table->Append(a, f.Length(), f.GetName());
			else
				table = localization::TTextTable::Create(a, f.Length(), f.GetName());
		}
		else
		{
			while (tableID != m_LanguageTables.Length())
				m_LanguageTables.Add(0);
			TArchiveReadFile a(f, false);
			m_LanguageTables.Add(localization::TTextTable::Create(a, f.Length(), f.GetName()));
		}
	}



	f.Close();






	return returnValue;
}

localization::TText TStringTable_Implementation::GetLocalText(const TIDString& key, int tableID) const
{
	if (tableID >= m_LanguageTables.Length() || !m_LanguageTables[tableID])
	{

		return localization::TText();
	}


	return m_LanguageTables[tableID]->GetLocalText(key);
}









int TStringTable_Implementation::LoadNameTable(const char* pszFile, int tableID) // NONMATCHING: Append inlining depth and shared array operations differ
{
	TTextReader* pReader;


	TTextReaderParams params(0, 0, 0, 0);



	TString strFile(pszFile);



	pReader = IStandard->base.pIF->pRes->TextFileLock(strFile, 22, params, 4);

	if (tableID < m_NameTables.Length())
	{
		TNameTable*& table = m_NameTables[tableID];
		if (table)
			table->Append(*pReader);
		else
			table = new TNameTable(*pReader);
	}
	else
	{
		while (tableID != m_NameTables.Length())
			m_NameTables.Add(0);
		m_NameTables.Add(new TNameTable(*pReader));
	}

	IStandard->base.pIF->pRes->Unlock(pReader);






	return tableID;
}

const char* TStringTable_Implementation::GetName(const TIDString& key, int tableID) const
{

	return m_NameTables[tableID]->GetName(key);
}

void TStringTable_Implementation::GetNameIDList(TArray<TIDString>& dst, int tableID) const
{

	dst.Clear();
	m_NameTables[tableID]->GetNameIDList(dst);
}
}








void TStringTable::Init()
{
	IStandard->base.pIF->pStringTable = new TStringTable_Implementation;


	IStandard->base.pIF->pStringTable->LoadLanguageTable("strings", 0);





}
