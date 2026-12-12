#ifndef STDTEXTREADER_H
#define STDTEXTREADER_H

#include "StdDynArray.h"
#include "StdString.h"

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
private:
	// Temporary string storage until TString::SetSimple and operator+ are available.
	static char* CopySet(const char* text)
	{
		unsigned int length = 0;
		while (text[length])
			++length;
		char* copy = new char[length + 1];
		for (unsigned int i = 0; i <= length; ++i)
			copy[i] = text[i];
		return copy;
	}

	char* FullSet() const
	{
		const char* sets[] = { strSeparators.pData, strDelimiters.pData, strWhitespace.pData, strCommentors.pData, "\n\r" };
		unsigned int length = 0;
		for (int i = 0; i < 5; ++i)
			for (const char* p = sets[i]; *p; ++p)
				++length;
		char* result = new char[length + 1];
		char* dst = result;
		for (int i = 0; i < 5; ++i)
			for (const char* p = sets[i]; *p; ++p)
				*dst++ = *p;
		*dst = 0;
		return result;
	}

public:

	TTextReaderParams(const char* pszSeparators, const char* pszDelimiters, const char* pszWhitespace, const char* pszCommentors) // NONMATCHING: needs TString constructors, SetSimple and operator+ in StdString.h
	{
		bReturnSeparators = true;
		bReturnDelimiters = true;
		bConvertToLowerCase = false;
		bReturnBlankEntries = false;
		bIgnoreEmptyLines = false;
		bLeaveNewLinesInBuffer = false;

		strSeparators.pData = CopySet(pszSeparators);
		strDelimiters.pData = CopySet(pszDelimiters);
		strWhitespace.pData = CopySet(pszWhitespace);
		strCommentors.pData = CopySet(pszCommentors);


		strFullSet.pData = FullSet();
	}

	~TTextReaderParams() // NONMATCHING: needs TString destruction in StdString.h
	{
		delete[] strFullSet.pData;
		delete[] strCommentors.pData;
		delete[] strDelimiters.pData;
		delete[] strWhitespace.pData;
		delete[] strSeparators.pData;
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

	void Reset();
	void Clear();
	void AddError(const char* message);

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

#endif
