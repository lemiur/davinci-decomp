#include "csvtable.h"
#include "StdTextReader.h"
#include "StdFileName.h"
#include "EGInterface.h"
#include "GameAPIScene.h"
#include "GInterface.h"









void TCSVTable::GetReaderParams(TTextReaderParams& output)
{
	output.strSeparators = ",";
	output.bReturnSeparators = false;
	output.bReturnDelimiters = false;
	output.bReturnBlankEntries = true;
}

bool TCSVTable::LoadTable(const TString& filename)
{
	TTextReaderParams params(",", "'\"", " \t", "#");
	GetReaderParams(params);


	pTableFile = g_pGInterface->pRes->TextFileLock(TFileName(filename), 9, params, 0);
	if (!pTableFile)
		return false;
	row = 0;
	return true;
}

TCSVTable::~TCSVTable()
{
	if (pTableFile)
		g_pGInterface->pRes->Unlock(pTableFile);
}

bool TCSVTable::ReadRow(TArray<const char*>& dString)
{


	if (row >= pTableFile->nStrings)
		return false;

	for (int i = 0; i < pTableFile->GetLineStringCount(row); i++)
	{
		const char* str = pTableFile->GetLineString(row, i);
		if (str[0] == '/' && str[1] == '/')
			break;
		dString.Add(str);
	}

	row++;

	return true;
}

bool TCSVTable::SeekTo(const char* marker)
{


	while (row < pTableFile->nLines)
	{
		if (pTableFile->GetLineStringCount(row) > 0)
			if (StrCmp(marker, pTableFile->GetLineString(row, 0)) == 0)
			{
				return true;
			}

		row++;
	}
	return false;
}




TCSVStringTable::TCSVStringTable()
{
	m_table.TrackNullString();
}
TCSVStringTable::~TCSVStringTable()
{
}
unsigned short TCSVStringTable::Insert(const char* pSource, bool toLowercase)
{
	if (*pSource == 0)
		return 0;
	const char* pStringToInsert = pSource;
	char* pAllocation = 0;
	char buffer[256];
	if (toLowercase)
	{

		int len = StrLen(pSource);
		if (len >= 256)
		{
			pAllocation = new char[len + 1];
			StrCpy(pAllocation, pSource);
			pStringToInsert = pAllocation;
		}
		else
		{
			StrCpy(buffer, pSource);
			pStringToInsert = buffer;
		}

		// QUIRK: the stack buffer is lowercased even when the string went to the heap copy.
		TOpCharArray::ToLower(buffer);
	}

	int nString = m_table.StringCount(); // not in the debug info
	for (int i = 0; i < nString; i++)
	{
		if (StrICmp(pStringToInsert, m_table[i]) == 0)
		{
			if (pAllocation)
				delete pAllocation; // QUIRK: new[] memory released with scalar delete
			return i;
		}
	}


	unsigned short index = m_table.Insert(pStringToInsert, false); // not in the debug info

	if (pAllocation)
		delete pAllocation;

	return index;
}

unsigned short TCSVStringTable::Insert(const TString& source, bool)
{	return Insert(*source, false);
}

int TCSVStringTable::GetCompactedLength() const
{
	int len = m_table.CharCountUsed();
	len += m_table.StringCount() * 2 * sizeof(unsigned short);

	return (len + 3) & ~3;
}

class TStaticStringSort
{
public:
	static TStrTable* s_pTable;
	static int Compare(const short* p1, const short* p2)
	{
		const char* s1 = (*s_pTable)[*p1]; // not in the debug info
		const char* s2 = (*s_pTable)[*p2]; // not in the debug info
		return StrICmp(s1, s2);
	}
};
TStrTable* TStaticStringSort::s_pTable;


void TCSVStringTable::Compact(void* pWrite)
{
	int nString = m_table.StringCount();

	short* pAddress = (short*)pWrite;
	short* pSort = pAddress + nString;
	char* pDst = (char*)(pAddress + nString * 2);
	int i;
	// Written layout: each string's offset from pWrite, then the string indices in sorted order, then the strings.


	TArray<short> dSort;
	dSort.SetLength(nString, 0);
	for (i = 0; i < nString; i++)
		dSort[i] = i;

	TStaticStringSort::s_pTable = &m_table;
	dSort.Sort(TStaticStringSort::Compare);


	for (i = 0; i < nString; i++)
	{
		pAddress[i] = pDst - (char*)pAddress;
		pSort[i] = dSort[i];
		StrCpy(pDst, m_table[i]);
		pDst += StrLen(m_table[i]) + 1;
	}
}
