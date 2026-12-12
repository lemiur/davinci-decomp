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

	TTextReaderParams(const char* pszSeparators, const char* pszDelimiters, const char* pszWhitespace, const char* pszCommentors);
	~TTextReaderParams();



























	// needs TString construction, SetSimple, operator+ and assignment in StdString.h
	// UNWRITTEN: TTextReaderParams::TTextReaderParams(const char* pszSeparators, const char* pszDelimiters, const char* pszWhitespace, const char* pszCommentors)
	// {














	// }

	// UNWRITTEN: TTextReaderParams::~TTextReaderParams() needs TString::~TString in StdString.h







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
