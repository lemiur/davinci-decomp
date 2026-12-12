#ifndef STDTEXTREADER_H
#define STDTEXTREADER_H

#include "StdDynArray.h"
#include "StdString.h"
#include "stdMemory.h"
class TFileName;
class TArchive;

class TTextReaderParams
{
public:
	TString strSeparators;
	TString strWhitespace;
	TString strDelimiters;
	TString strCommentors;
	bool bReturnSeparators;
	bool bReturnDelimiters;
	bool bConvertToLowerCase;
	bool bReturnBlankEntries;
	bool bIgnoreEmptyLines;
	bool bLeaveNewLinesInBuffer;
	TString strFullSet;

	bool IsSeparator(char c) const
	{
		if (c == 0) return true;
		return StrChr(*strFullSet, c) != 0;
	}

	bool IsWhitespace(char c) const
	{
		if (c == 0) return false;
		return StrChr(*strWhitespace, c) != 0;
	}

	bool IsDelimiter(char c) const
	{
		if (c == 0) return false;
		return StrChr(*strDelimiters, c) != 0;
	}

	bool IsCommentor(char c) const
	{
		if (c == 0) return false;
		return StrChr(*strCommentors, c) != 0;
	}

	const char* GetSeparators() const { return *strFullSet; }





	TTextReaderParams(const char* pszSeparators, const char* pszDelimiters, const char* pszWhitespace, const char* pszCommentors) // NONMATCHING: inlined into the directory reader, standalone copy missing
	{
		bReturnSeparators = true;
		bReturnDelimiters = true;
		bConvertToLowerCase = false;
		bReturnBlankEntries = false;
		bIgnoreEmptyLines = false;
		bLeaveNewLinesInBuffer = false;

		strSeparators.SetSimple(pszSeparators);
		strDelimiters.SetSimple(pszDelimiters);
		strWhitespace.SetSimple(pszWhitespace);
		strCommentors.SetSimple(pszCommentors);


		strFullSet = strSeparators + strDelimiters + strWhitespace + strCommentors + "\n\r";
	}









};

class TTextReader
{
public:
	struct TTextLine
	{
		unsigned int indexFirstString;
		unsigned int indexStringCount;
		TTextLine();
	};
	void NewLine() { m_pTextLineArray->Add(TTextLine()); }
	void Reset();
	void Clear();
	void AddError(const TString& message);

	unsigned int nLines;
	TTextLine* dLine;
	unsigned int nStrings;
	unsigned int* dIndexArray;
	unsigned int nBuffer;
	char* pBuffer;
	bool m_bInitialized;
	TArray<TString> m_dErrors;
	virtual ~TTextReader();
	char* m_pTempBuffer;
	char* m_pTempAddPoint;
	const TTextReaderParams* m_pParams;
	TArray<int>* m_pIndexArray;
	TArray<TTextLine>* m_pTextLineArray;
	bool m_bLastCharacterAPureSeparator;
	int GetLineStringCount(unsigned int nLine);
	char* GetLineString(unsigned int nLine, unsigned int nString) const;
	char* GetString(unsigned int nIndex) const;
	void AddString(const char* pszNewString, unsigned int nBytes);
	void DelimiterSearch(char cDelimiter, const char*& pszCurrentPos);
	bool MainSearch(const char*& pszCurrentPos);
	bool Init(const char* pszBuffer, unsigned int nBytes);
	TTextReader(const char* pszBuffer, unsigned int nBytes, const TTextReaderParams& aParams);
	TTextReader(TArchive& archive, unsigned int length, const TTextReaderParams& aParams);
	TTextReader(const TFileName& strFilename, const TTextReaderParams& aParams);
};

inline void TTextReader::Reset()
{
	nLines = 0;
	dLine = 0;
	nStrings = 0;
	dIndexArray = 0;
	nBuffer = 0;
	pBuffer = 0;
	m_bInitialized = false;
	m_dErrors.Clear();
	m_pTempBuffer = 0;
	m_pTempAddPoint = 0;
	m_pParams = 0;
	m_pIndexArray = 0;
	m_pTextLineArray = 0;
}

inline void TTextReader::Clear()
{
	if (dLine)
		delete[] dLine;
	if (dIndexArray)
		delete[] dIndexArray;
	if (pBuffer)
		delete[] pBuffer;


	Reset();
}

#endif
