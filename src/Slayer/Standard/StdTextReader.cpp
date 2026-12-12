#include "StdTextReader.h"
#include "StdFile.h"

extern "C" char* strcpy(char*, const char*);
extern "C" unsigned int strlen(const char*);
extern "C" int sprintf(char*, const char*, ...);
void MemCpy(void*, const void*, unsigned int);
char* StrChr(const char*, int);
static bool Contains(const TString& set, char c) { return c && StrChr(set.pData, c); }
inline void TTextReader::Reset()
{
	nLines = 0;
	dLine = 0;
	nStrings = 0;
	dIndexArray = 0;
	nBuffer = 0;
	pBuffer = 0;
	m_bInitialized = false;
	m_dErrors.nItem = 0;
	m_pTempBuffer = 0;
	m_pTempAddPoint = 0;
	m_pParams = 0;
	m_pIndexArray = 0;
	m_pTextLineArray = 0;
}






TTextReader::TTextLine::TTextLine()
{
	indexFirstString = 0;
	indexStringCount = 0;
}



TTextReader::TTextReader(const TFileName& strFilename, const TTextReaderParams& aParams) // NONMATCHING: needs TString construction and destruction in StdString.h
{
	Reset();
	m_pParams = &aParams;

	TFileReadStream file(strFilename, -1);

	if (file.Open())
	{

		unsigned int nFileLength = file.Length();


		char* pszFileBuffer = new char[nFileLength + 1];


		if (!nFileLength || file.Read(pszFileBuffer, nFileLength))
		{

			pszFileBuffer[nFileLength] = 0;


			Init(pszFileBuffer, nFileLength);
		}
		else
		{
			char message[384];
			sprintf(message, "File '%s' is empty or cannot be read.", strFilename.ErrorPath());
			AddError(message);
			return; // BUG: original exits before freeing the file buffer.
		}

		delete[] pszFileBuffer;


		file.Close();
	}
	else
	{
		char message[384];
		sprintf(message, "File '%s' could not be opened.", strFilename.ErrorPath());
		AddError(message);
	}
}

TTextReader::TTextReader(TArchive& archive, unsigned int length, const TTextReaderParams& aParams) // NONMATCHING: needs TString construction and destruction in StdString.h
{
	Reset();
	m_pParams = &aParams;





	char* pszFileBuffer = new char[length + 1];



	archive.Serialize(pszFileBuffer, length);


	pszFileBuffer[length] = 0;


	Init(pszFileBuffer, length);



	delete[] pszFileBuffer;


	m_pParams = 0;
}

TTextReader::TTextReader(const char* pszBuffer, unsigned int nBytes, const TTextReaderParams& aParams) // NONMATCHING: needs TString construction and destruction in StdString.h
{
	pBuffer = 0;

	Reset();
	m_pParams = &aParams;


	Init(pszBuffer, nBytes);

	m_pParams = 0;
}

TTextReader::~TTextReader() // NONMATCHING: needs TString construction and destruction in StdString.h
{
	Clear();
}

inline void TTextReader::Clear()
{
	if (dLine)
		delete[] dLine;
	if (dIndexArray)
		delete[] dIndexArray;
	if (pBuffer)
		delete[] pBuffer;
	for (int i = 0; i < m_dErrors.Length(); i++)
		delete[] m_dErrors[i].pData;
	Reset();
}
void TTextReader::AddError(const char* message) // NONMATCHING: needs TString formatting and operator+= in StdString.h
{
	TString error;
	error.pData = new char[strlen(message) + sizeof("TTextReader : ")];
	sprintf(error.pData, "TTextReader : %s", message);
	m_dErrors.Add(error);
}
static inline const char* FindSeparator(const char* text, const char* set)
{
	unsigned int count = strlen(set) + 1;
	for (;; ++text)
	{
		for (unsigned int i = 0; i < count; i++)
		{
			if (*text == set[i])
				return text;
		}
	}
}

bool TTextReader::Init(const char* pszBuffer, unsigned int nBytes) // NONMATCHING: needs TTextLine array cleanup in StdDynArray.hpp
{
	delete pBuffer; // QUIRK: scalar delete here, array delete in Clear.
	pBuffer = 0;



	m_pTempBuffer = new char[nBytes * 2];
	m_pTempAddPoint = m_pTempBuffer;


	m_pIndexArray = new TArray<int>;


	m_pTextLineArray = new TArray<TTextLine>;
	TTextLine dummy;
	m_pTextLineArray->Add(dummy);



	m_bLastCharacterAPureSeparator = true;


	const char* pszCurrentPos = pszBuffer;
	while (MainSearch(pszCurrentPos)) {}




	nBuffer = m_pTempAddPoint - m_pTempBuffer;
	pBuffer = new char[nBuffer];


	dIndexArray = new unsigned int[m_pIndexArray->Length()];


	dLine = new TTextLine[m_pTextLineArray->Length()];




	unsigned int nCurrentBytePos = 0;
	nStrings = m_pIndexArray->Length();
	for (unsigned int nString = 0; nString < nStrings; nString++)
	{
		unsigned int nStringIndex = (*m_pIndexArray)[nString];


		strcpy(pBuffer + nCurrentBytePos, m_pTempBuffer + nStringIndex);


		dIndexArray[nString] = nCurrentBytePos;


		nCurrentBytePos += strlen(m_pTempBuffer + nStringIndex) + 1;


		if (m_pParams->bLeaveNewLinesInBuffer)
			pBuffer[nCurrentBytePos - 1] = ' ';

	}

	nLines = m_pTextLineArray->Length();
	unsigned int nActualLine = 0;
	for (unsigned int nLine = 0; nLine < nLines; nLine++)
	{
		TTextLine& line = (*m_pTextLineArray)[nLine];

		if (!m_pParams->bIgnoreEmptyLines || line.indexStringCount)
		{
			MemCpy(&dLine[nActualLine], &line, sizeof(TTextLine));
			nActualLine++;
		}
	}

	nLines = nActualLine;




	delete m_pTextLineArray;
	m_pTextLineArray = 0;
	delete m_pIndexArray;
	m_pIndexArray = 0;
	delete[] m_pTempBuffer;
	m_pTempBuffer = 0;
	m_pTempBuffer = 0; // QUIRK: the original clears the same pointer twice.

	m_bInitialized = true;

	return !m_dErrors.Length();
}



bool TTextReader::MainSearch(const char*& pszCurrentPos) // NONMATCHING: separator and delimiter search branches differ
{
	bool bReturn = true;


	char cCurrent = *pszCurrentPos;
	if (!cCurrent)
	{
		bReturn = false;
	}
	else if (cCurrent == '\n' || cCurrent == '\r')
	{

		m_pTextLineArray->Add(TTextLine());


		pszCurrentPos++;



		if ((cCurrent == '\n' && *pszCurrentPos == '\r') ||
			(cCurrent == '\r' && *pszCurrentPos == '\n'))
			pszCurrentPos++;


		m_bLastCharacterAPureSeparator = true;
	}
	else if (Contains(m_pParams->strFullSet, cCurrent))
	{

		if (Contains(m_pParams->strWhitespace, cCurrent))
		{
			pszCurrentPos++;
		}
		else if (Contains(m_pParams->strCommentors, cCurrent))
		{


			pszCurrentPos = FindSeparator(pszCurrentPos, "\n\r");
			m_bLastCharacterAPureSeparator = false;

		}
		else if (Contains(m_pParams->strDelimiters, cCurrent))
		{
			if (m_pParams->bReturnSeparators && m_pParams->bReturnDelimiters)
			{

				AddString(&cCurrent, 1);
			}
			pszCurrentPos++;

			DelimiterSearch(cCurrent, pszCurrentPos);

			m_bLastCharacterAPureSeparator = false;


		}
		else
		{
			Contains(m_pParams->strDelimiters, cCurrent); // QUIRK: repeated test with unused result.

			if (m_bLastCharacterAPureSeparator && m_pParams->bReturnBlankEntries)
			{
				AddString("", 0);
			}

			if (m_pParams->bReturnSeparators)
			{

				AddString(&cCurrent, 1);
			}
			pszCurrentPos++;

			m_bLastCharacterAPureSeparator = true;
		}


	}
	else
	{



		const char* pszNextSeparator = FindSeparator(pszCurrentPos, m_pParams->strFullSet.pData);


		if (m_pParams->bLeaveNewLinesInBuffer)
		{
			if (*pszNextSeparator == '\n' || *pszNextSeparator == '\r')
			{
				pszNextSeparator++;
				if (*pszNextSeparator == '\n' || *pszNextSeparator == '\r')
					pszNextSeparator++;
			}
		}


		AddString(pszCurrentPos, pszNextSeparator - pszCurrentPos);
		pszCurrentPos = pszNextSeparator;

		m_bLastCharacterAPureSeparator = false;
	}




	return bReturn;
}

void TTextReader::DelimiterSearch(char cDelimiter, const char*& pszCurrentPos) // NONMATCHING: needs TString formatting in StdString.h
{

	char searchStr[4] = " \n\r";
	searchStr[0] = cDelimiter;
	const char* pszNextSeparator = FindSeparator(pszCurrentPos, searchStr);

	if (*pszNextSeparator == '\n' || *pszNextSeparator == '\r' || !*pszNextSeparator)
	{
		char message[128];
		sprintf(message, "Line %d : Delimiter '%c' does not have closing delimiter.", m_pTextLineArray->Length() - 1, cDelimiter);
		AddError(message);

		AddString(pszCurrentPos, pszNextSeparator - pszCurrentPos);
		pszCurrentPos = pszNextSeparator;
	}
	else
	{

		AddString(pszCurrentPos, pszNextSeparator - pszCurrentPos);
		pszCurrentPos = pszNextSeparator;



		if (m_pParams->bReturnSeparators && m_pParams->bReturnDelimiters)
		{
			AddString(pszCurrentPos, 1);
		}
		pszCurrentPos++;
	}



}









void TTextReader::AddString(const char* pszNewString, unsigned int nBytes) // NONMATCHING: lowercase copy and index array Add differ
{
	if (m_pParams->bConvertToLowerCase)
	{
		for (unsigned int ii = 0; ii < nBytes; ii++)
		{

			char c = pszNewString[ii];
			if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
			m_pTempAddPoint[ii] = c;
		}
	}
	else
	{

		MemCpy(m_pTempAddPoint, pszNewString, nBytes);
	}


	MemCpy(m_pTempAddPoint + nBytes, "\0", 1);



	m_pIndexArray->Add(m_pTempAddPoint - m_pTempBuffer);


	TTextLine& line = (*m_pTextLineArray)[m_pTextLineArray->Length() - 1];
	if (!line.indexStringCount)
	{
		line.indexFirstString = m_pIndexArray->Length() - 1;
	}
	line.indexStringCount++;


	m_pTempAddPoint += nBytes + 1;
}









char* TTextReader::GetString(unsigned int nIndex) const
{
	return pBuffer + dIndexArray[nIndex];
}


char* TTextReader::GetLineString(unsigned int nLine, unsigned int nString) const
{
	char* pszReturn = 0;
	if (nLine < nLines)
	{
		if (nString < dLine[nLine].indexStringCount)

			pszReturn = GetString(nString + dLine[nLine].indexFirstString);
	}


	return pszReturn;
}


int TTextReader::GetLineStringCount(unsigned int nLine)
{
	if (nLine >= nLines) return 0;

	return dLine[nLine].indexStringCount;
}
