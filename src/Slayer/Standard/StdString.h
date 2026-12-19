#ifndef STDSTRING_H
#define STDSTRING_H

#include "StdStringManage.h"

template <class T> class TArray;
class TArchive;

class TString
{
public:
	unsigned char* UnicodeString(unsigned char* result, int maxResultSize) const;
	TString();
	TString(const char* cs);
	TString& SetSimple(const char* cs);
	TString(int len, const char* cs);
	TString(const TString& ws);
	~TString();
	TString(char* fmt, ...);
	TString& Set(const char* fmt, ...);
	void GetDelimited(TArray<TString>& dList, char delimiter, bool keepEmptyStrings) const;
	void GetMultiDelimited(TArray<TString>& dList, int nDelimiters, char* delimiters, bool keepEmptyStrings) const;
	void ReplaceCharacter(char from, char to);
	void ReplaceSingleCharacter(int idx, char newChar);
	unsigned int GetBetterHash() const;
	static unsigned int GetBetterHash(const char* str);
	TString& SetLength(int _len);
	TString& Append(const TString& string);
	TString& Append(char ch);
	void Empty();
	TString Left(int count) const;
	TString Mid(int index, int count) const;
	TString Right(int count) const;
	TString Caps() const;
	TString& operator=(const TString& src);
	TString& operator=(const char* pSrc);
	TString operator+(const TString& str) const;
	TString& operator+=(const TString& str);
	bool operator<(const TString& str) const;
	bool operator!=(const char* pSrc) const;
	void ToUpper();
	void ToLower();
	int ToInt() const;
	float ToFloat() const;
	void Path_StripExt();
	void Path_StripPath();
	void Path_GetName();
	void Path_GetPath();
	void Path_Split(TString* pDstPath, TString* pDstName, TString* pDstExt);
	int FindNext(const TString& searchStr, unsigned int startPos, bool bCaseSensitive) const;
	unsigned int ReplaceAll(const TString& searchStr, const TString& replaceStr, bool bCaseSensitive);
	void Remove(unsigned int pos, unsigned int numChars);
	void Insert(const unsigned int& pos, const TString& str);
	void ToBuffer(char* pDst, int) const;
	int Length() const;
	int GetLength() const { return StringsManager::TStrHashNode::FromString(pData)->m_Length; }
	bool operator==(const char* pSrc) const;
	bool Contains(char ch) const
	{
		for (int i = 0; i < GetLength(); ++i)
			if (ch == pData[i]) return true;
		return false;
	}
	bool operator==(const TString& str) const
	{
		return pData == str.pData;
	}

	bool IsEmpty() const { return !pData || !Length(); }

	bool operator!=(const TString& str) const { return !(*this == str); }
















	const char* operator*() const { return pData; }
	const char& operator[](int index) const { return pData[index]; }













































	int InStr(const char* pSrc) const;
	const char* GetBufPtr() const { return pData; }

	char* pData;
};

class TOpCharArray
{
public:
	static int RemoveCharacter(char* buffer, char characterToRemove);
	static int GetDelimited_Count(const char* pInput, const char* pDelimiters);
	static bool GetDelimited_Value(char* pDst, const char*& pSrc, const char* pDelimiters, int maxLen);
	static bool IsInt(const char* data);
	static int GetCommaDelimitedNumberArray(const char* pInput, int* dDst, int maxDst);
	static void ToLower(char* buffer);
	static float ToFloat(const char* buffer);
	static unsigned int SimpleHashI(const char* buffer);
};

char* FToA(float f, char* result, int precision);
float AToF(const char* data);
int AToI(const char* data);
TArchive& operator<<(TArchive& archive, TString& string);
void _splitpath(const char* path, char* drv, char* dir, char* fn, char* ext);

char* StrStr(const char* fullString, const char* containedString);

// TString::InStr -- Index of the first occurrence of pSrc, or -1.
inline int TString::InStr(const char* pSrc) const
{
	const char* pStr = GetBufPtr();
	const char* pFound = StrStr(pStr, pSrc);
	if (pFound)
		return pFound - pStr;
	else
		return -1;
}

#endif
