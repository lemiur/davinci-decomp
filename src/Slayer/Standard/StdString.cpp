// StdString.cpp -- interned strings and character conversions
#include "StdString.h"
#include "stdMemory.h"
#include "StdSimple.h"
#include "StdStringManage.h"
#include "StdDynArray.h"
#include <stdio.h>
// flags: -inline deferred
static char vsBuffer[4096];
const int TEMP_LENGTH = 256;
#include <string.h>
#include "StdArchive.h"
#include "StdFileName.h"
// GetBetterHash() expands the static overload defined below it.






















unsigned char* TString::UnicodeString(unsigned char* result, int maxResultSize) const
{
	for (const char* src = pData; *src && --maxResultSize; ++src)
		*result++ = *src;
	*result = 0;
	return result;
}
























































char* FToA(float f, char* result, int precision) {
	char* returnval = result;
	if (f < 0.0f) {
		f *= -1.0f;
		*result++ = '-';
	}

	if (f >= 1.0f) {
		float temp = f;
		float scale = 1.0f;
		while (temp >= 1.0f) {
			temp *= 0.1f;
			scale *= 10.0f;
		}
		while (scale > 1.0f) {
			scale *= 0.1f;
			int i = int(f / scale);
			*result++ = '0' + i;
			f -= scale * i;
		}
	}
	else
		*result++ = '0';


	if (f > 0.0f) {
		*result++ = '.';
		for (int j = 0; j < precision; ++j) {
			f *= 10.0f;
			int i = int(f);
			*result++ = '0' + i;
			f -= i;
		}
	}
	*result = 0;

	return returnval;
}

float AToF(const char* data)
{
	char* buffer;
	char tempString[64];
	float signAdjust;


	StrCpy(tempString, data);



	if (*data == '-')
	{
		signAdjust = -1.0f;
		buffer = tempString + 1;
	}
	else if (*data == '+')
	{
		signAdjust = 1.0f;
		buffer = tempString + 1;
	}
	else
	{
		signAdjust = 1.0f;
		buffer = tempString;
	}


	char* exponentIdx;
	for (exponentIdx = buffer; *exponentIdx != 0; ++exponentIdx)
	{
		if (*exponentIdx == 'e' || *exponentIdx == 'E')
			break;
	}

	int exponent = 0;
	if (*exponentIdx)
	{

		float exponentSign = 1.0f;
		char* currChar = exponentIdx + 1;
		for (int idx = 0; *currChar != 0; ++idx, ++currChar)
		{
			if (*currChar == '-')
				exponentSign = -1.0f;
			else if (*currChar > '0' && *currChar <= '9') // QUIRK: zero digits are skipped in the exponent.
				exponent = exponent * 10 + exponentIdx[idx + 1] - '0';
		}

		exponent *= exponentSign;


		*exponentIdx = 0;
	}


	char* decimalIdx;
	for (decimalIdx = buffer; *decimalIdx != 0; ++decimalIdx)
	{
		if (*decimalIdx == '.')
			break;
	}

	if (!*decimalIdx)
	{
		int length = 0;
		for (char* currChar = buffer; *currChar; ++currChar)
			++length;


		if (length + 2 < (signAdjust < 0.0f ? 63 : 64))
		{
			buffer[length] = '.';
			buffer[length + 1] = 0;
			decimalIdx = buffer + length;
		}
		else
			return 0.0f;
	}

	float result = 0.0f;
	int idx;

	for (idx = 0; buffer[idx] != 0; ++idx)
	{
		if (buffer[idx] != '.')
			result = 10.0f * result + buffer[idx] - '0';
	}

	idx = buffer + idx - 1 - decimalIdx;
	if (exponent < 0)
		idx -= exponent;
	else if (exponent > 0)
		idx += exponent; // QUIRK: positive exponents also increase the number of divisions.

	if (idx)
	{
		while (idx--)
			result /= 10.0f;
	}

	return result * signAdjust;
}














int AToI(const char* data)
{
	const char* buffer = data;
	int signAdjust;



	if (*data == '-')
	{
		signAdjust = -1;
		++buffer;
	}
	else if (*data == '+')
	{
		signAdjust = 1;
		++buffer;
	}
	else
	{
		signAdjust = 1;
	}


	int result = 0;

	while (*buffer != 0)
	{
		if (*buffer >= '0' && *buffer <= '9')
			result = result * 10 + *buffer - '0';

		else if (*buffer != ' ')
			return result * signAdjust;

		++buffer;
	}

	return result * signAdjust;
}





TString::TString()
{
	pData = IStandard->base.RegisterString("");
}











































TString::TString(const char* cs)
{
	pData = IStandard->base.RegisterString(cs);
}























TString& TString::SetSimple(const char* cs)
{
	IStandard->base.UnregisterString(pData);
	pData = IStandard->base.RegisterString(cs);
	return *this;
}










































TString::TString(int len, const char* cs)
{
	if (len < TEMP_LENGTH)
	{
		char temp[TEMP_LENGTH];
		StrNCpy(temp, cs, len);
		temp[len] = 0;
		pData = IStandard->base.RegisterString(temp);
	}
	else
	{
		char* temp = new char[len + 1];
		StrNCpy(temp, cs, len);
		temp[len] = 0;
		pData = IStandard->base.RegisterString(temp);
		delete[] temp;
	}
}


TString::TString(const TString& ws)
	: pData(ws.pData)
{



	IStandard->base.AddStringRef(pData);
}

TString::~TString()
{
	IStandard->base.UnregisterString(pData);
}










































































































TString::TString(char* fmt, ...)
{
	if (!fmt || !*fmt)
	{
		pData = IStandard->base.RegisterString("");
		return;
	}

	va_list va;
	va_start(va, fmt);

	vsprintf(vsBuffer, fmt, va);

	va_end(va);


	pData = IStandard->base.RegisterString(vsBuffer);


}

TString& TString::Set(const char* fmt, ...)
{
	IStandard->base.UnregisterString(pData);

	if (!fmt || !*fmt)
	{
		pData = IStandard->base.RegisterString("");
		return *this;
	}

	va_list va;
	va_start(va, fmt);

	vsprintf(vsBuffer, fmt, va);

	va_end(va);


	pData = IStandard->base.RegisterString(vsBuffer);



	return *this;
}



void TString::GetDelimited(TArray<TString>& dList, char delimiter, bool keepEmptyStrings) const
{
	char* pBuffer = new char[GetLength() + 1];

	int iSrc, iDst;

	bool inString = false;

	const char* data = GetBufPtr();
	char ch;
	iSrc = 0;
	iDst = 0;
	do
	{
		ch = data[iSrc++];
		if (inString)
		{
			if (ch == delimiter || ch == 0)
			{
				pBuffer[iDst] = 0;
				dList.Add(TString("%s", pBuffer));
				iDst = 0;
				inString = false;
			}
			else
				pBuffer[iDst++] = ch;

		}
		else
		{
			if (ch != delimiter && ch != 0)
			{
				pBuffer[0] = ch;
				iDst = 1;
				inString = true;
			}
			else if (keepEmptyStrings && (ch == delimiter || ch == 0))
				dList.Add(TString());
		}
	} while (ch);



	delete pBuffer; // BUG: the original uses scalar delete for this array.
}

void TString::GetMultiDelimited(TArray<TString>& dList, int nDelimiters, char* delimiters, bool keepEmptyStrings) const
{
	char* pBuffer = new char[GetLength() + 1];

	int iSrc, iDst;

	bool inString = false;
	int inQuotes = 0;
	iSrc = 0;
	iDst = 0;
	char ch;
	const char* data = GetBufPtr();
	do
	{

		ch = data[iSrc++];

		if (ch == '"') inQuotes = (inQuotes + 1) & 1;
		bool isADelimiter = false;

		if (!inQuotes) for (int check = 0; check < nDelimiters; ++check)
			isADelimiter |= ch == delimiters[check];

		if (inString)
		{

			if (isADelimiter || !ch)
			{
				pBuffer[iDst] = 0;
				dList.Add(TString("%s", pBuffer));
				iDst = 0;
				inString = false;
			}
			else
				pBuffer[iDst++] = ch;

		}
		else
		{
			if (!isADelimiter && ch)
			{
				pBuffer[0] = ch;
				iDst = 1;
				inString = true;
			}
			else if (keepEmptyStrings && (isADelimiter || !ch))
				dList.Add(TString());
		}
	} while (ch);



	delete pBuffer; // BUG: the original uses scalar delete for this array.
}











































void TString::ReplaceCharacter(char from, char to) // NONMATCHING: Contains begins one instruction early
{
	if (!Contains(from))
		return;

	int length = GetLength();
	if (length < TEMP_LENGTH)
	{
		char temp[TEMP_LENGTH];
		const char* pSrc = GetBufPtr();
		char* pDst = temp;
		while (length >= 0)
		{
			if (*pSrc == from)
			{
				*pDst = to;
				++pSrc;
				++pDst;
			}
			else
				*pDst++ = *pSrc++;

			--length;
		}
		SetSimple(temp);
	}
	else
	{
		char* temp = new char[length + 1];
		const char* pSrc = GetBufPtr();
		char* pDst = temp;
		while (length >= 0)
		{
			if (*pSrc == from)
			{
				*pDst = to;
				++pSrc;
				++pDst;
			}
			else
				*pDst++ = *pSrc++;

			--length;
		}
		SetSimple(temp);
		delete[] temp;
	}
}

void TString::ReplaceSingleCharacter(int idx, char newChar)
{
	if (idx < 0 || idx >= GetLength())
		return;

	if (GetLength() < TEMP_LENGTH)
	{
		char temp[TEMP_LENGTH];
		StrCpy(temp, pData);
		temp[idx] = newChar;
		SetSimple(temp);
	}
	else
	{
		char* temp = new char[GetLength() + 1];
		StrCpy(temp, pData);
		temp[idx] = newChar;
		SetSimple(temp);
		delete[] temp;
	}
}
















unsigned int TString::GetBetterHash() const { return GetBetterHash(pData); }


unsigned int TString::GetBetterHash(const char* str) {
	unsigned int hash = 0; int c;
	while ((c = *str++) != 0)
		hash = c + (hash << 6) + (hash << 16) - hash;
	return hash;
}

TString& TString::SetLength(int _len)
{
	if (_len == GetLength())
		return *this;



	if (_len < TEMP_LENGTH)
	{
		char temp[TEMP_LENGTH];
		StrNCpy(temp, pData, _len);
		temp[_len] = 0;
		SetSimple(temp);
	}
	else
	{
		char* temp = new char[_len + 1];
		StrNCpy(temp, pData, _len);
		temp[_len] = 0;
		SetSimple(temp);

		delete[] temp;
	}

	return *this;
}

TString& TString::Append(const TString& string)
{
	if (string.GetLength() + GetLength() < TEMP_LENGTH)
	{
		char temp[TEMP_LENGTH];
		StrCpy(temp, pData);
		StrCat(temp, string.pData);
		SetSimple(temp);
	}
	else
	{
		char* temp = new char[string.GetLength() + GetLength() + 1];
		StrCpy(temp, pData);
		StrCat(temp, string.pData);
		SetSimple(temp);
		delete temp; // BUG: scalar delete for the array, as in the original.
	}

	return *this;
}

TString& TString::Append(char ch)
{
	if (GetLength() < TEMP_LENGTH - 2)
	{
		char temp[TEMP_LENGTH];
		StrCpy(temp, pData);
		temp[GetLength()] = ch;
		temp[GetLength() + 1] = 0;
		SetSimple(temp);
	}
	else
	{
		char* temp = new char[GetLength() + 2];
		StrCpy(temp, pData);
		temp[GetLength()] = ch;
		temp[GetLength() + 1] = 0;
		SetSimple(temp);
		delete[] temp;
	}

	return *this;
}
















static inline int Min(int a, int b)
{
	return a < b ? a : b;
}


void TString::Empty()
{
	SetSimple("");
}

TString TString::Left(int count) const // NONMATCHING: substring bounds and temporary construction differ
{
	return TString(Min(GetLength(), count), GetBufPtr());
}

TString TString::Mid(int index, int count) const // NONMATCHING: starting offset and clamping code differ
{

	int startValue = GetLength() - index;
	if (startValue < 0) startValue = 0;

	return TString(Min(startValue, count), GetBufPtr() + Min(GetLength(), index));
}

TString TString::Right(int count) const // NONMATCHING: suffix offset and length clamping differ
{

	int remaining = GetLength() - count;
	if (remaining < 0) remaining = 0;

	return TString(Min(GetLength(), count), GetBufPtr() + remaining);
}

TString TString::Caps() const
{
	TString New(*this);
	New.ToUpper();
	return New;
}

TString& TString::operator=(const TString& src)
{
	if (pData != src.GetBufPtr())
		SetSimple(src.GetBufPtr());
	return *this;
}

TString& TString::operator=(const char* pSrc)
{
	SetSimple(pSrc);
	return *this;
}

TString TString::operator+(const TString& str) const // NONMATCHING: temporary copy and append scheduling differ
{
	TString dst(*this);
	dst.Append(str);
	return dst;
}

TString& TString::operator+=(const TString& str)
{
	Append(str);
	return *this;
}












bool TString::operator<(const TString& str) const
{
	return StrCmp(pData, str.pData) < 0;
}











bool TString::operator==(const char* pSrc) const
{
	return StrCmp(pData, pSrc) == 0;
}

bool TString::operator!=(const char* pSrc) const
{
	return StrCmp(pData, pSrc) != 0;
}

void TString::ToUpper()
{
	if (const char* data = GetBufPtr())
	{
		int length = GetLength();
		if (length < TEMP_LENGTH - 1)
		{
			char temp[TEMP_LENGTH];
			StrCpy(temp, data);
			for (int i = 0; i < length; ++i)
			{
				if (temp[i] >= 'a' && temp[i] <= 'z')
					temp[i] += 'A' - 'a';
			}
			SetSimple(temp);
		}
		else
		{
			char* temp = new char[length + 1];
			StrCpy(temp, data);
			for (int i = 0; i < length; ++i)
			{
				if (temp[i] >= 'a' && temp[i] <= 'z')
					temp[i] += 'A' - 'a';
			}
			SetSimple(temp);
			delete[] temp;
		}
	}
}

void TString::ToLower()
{
	if (const char* data = GetBufPtr())
	{
		int length = GetLength();
		if (length < TEMP_LENGTH - 1)
		{
			char temp[TEMP_LENGTH];
			StrCpy(temp, data);
			for (int i = 0; i < length; ++i)
			{
				if (temp[i] >= 'A' && temp[i] <= 'Z')
					temp[i] += 'a' - 'A';
			}
			SetSimple(temp);
		}
		else
		{
			char* temp = new char[length + 1];
			StrCpy(temp, data);
			for (int i = 0; i < length; ++i)
			{
				if (temp[i] >= 'A' && temp[i] <= 'Z')
					temp[i] += 'a' - 'A';
			}
			SetSimple(temp);
			delete[] temp;
		}
	}
}




















int TString::ToInt() const
{
	return AToI(pData);
}


float TString::ToFloat() const
{
	return AToF(pData);
}

void TString::Path_StripExt()
{
	const char* data = pData;
	int i = GetLength();

	while (i > 0 && data[i] != '.' && data[i] != '/' && data[i] != '\\' && data[i] != ':') --i;
	if (data[i] == '.')
		SetLength(i);
}

void TString::Path_StripPath()
{
	const char* data = GetBufPtr();
	int i;

	for (i = GetLength(); i > 0 && data[i] != '\\' && data[i] != '/' && data[i] != ':'; --i) {}
	if (data[i] == '\\' || data[i] == '/' || data[i] == ':')
	{

		TString temp(data + (i + 1));
		*this = temp;
	}
}






















void TString::Path_GetName()
{
	char b1[TEMP_LENGTH];
	_splitpath(pData, 0, 0, b1, 0);
	SetSimple(b1);
}








void TString::Path_GetPath()
{
	char b1[TEMP_LENGTH], b2[TEMP_LENGTH];
	_splitpath(pData, b1, b2, 0, 0);
	Set("%s%s", b1, b2);
}








void TString::Path_Split(TString* pDstPath, TString* pDstName, TString* pDstExt)
{
	char b1[TEMP_LENGTH], b2[TEMP_LENGTH], b3[TEMP_LENGTH], b4[TEMP_LENGTH];
	_splitpath(pData, b1, b2, b3, b4);
	if (pDstPath)
		*pDstPath = TString("%s%s", b1, b2);
	if (pDstName)
		*pDstName = b3;
	if (pDstExt)
		*pDstExt = b4;
}










int TString::FindNext(const TString& searchStr, unsigned int startPos, bool bCaseSensitive) const
{

	int length = searchStr.GetLength();
	for (int i = startPos; i <= GetLength() - searchStr.GetLength(); ++i)
	{
		if (bCaseSensitive)
			if (!StrNCmp(*searchStr, GetBufPtr() + i, length))
				return i;

		if (!bCaseSensitive)
			if (!StrNICmp(*searchStr, GetBufPtr() + i, length))
				return i;
	}

	return -1;
}

unsigned int TString::ReplaceAll(const TString& searchStr, const TString& replaceStr, bool bCaseSensitive)
{
	int pos = 0;
	unsigned int num = 0;
	int found;
	do
	{

		found = FindNext(searchStr, pos, bCaseSensitive);

		if (found != -1)
		{



			pos = found;
			Remove(found, searchStr.GetLength());








			if (found >= GetLength())
			{
				Append(replaceStr);
			}
			else
			{

				Insert(found, replaceStr);
			}

			pos += replaceStr.GetLength();

			++num;
		}
	} while (found != -1 && pos <= GetLength() - searchStr.GetLength());


	return num;
}

void TString::Remove(unsigned int pos, unsigned int numChars)
{
	const char* data = GetBufPtr();

	if (pos >= GetLength() || !numChars)
		return;

	if (pos + numChars >= GetLength())
	{
		SetLength(pos);
		return;
	}
	if (!pos)
	{
		TString temp(data + numChars);
		*this = temp;
		return;
	}

	if (GetLength() < TEMP_LENGTH)
	{
		char temp[TEMP_LENGTH];
		StrNCpy(temp, data, pos);
		StrCpy(temp + pos, data + pos + numChars);
		SetSimple(temp);
	}
	else
	{
		char* temp = new char[GetLength() + 1];
		StrNCpy(temp, data, pos);
		StrCpy(temp + pos, data + pos + numChars);
		SetSimple(temp);
		delete[] temp;
	}
}

void TString::Insert(const unsigned int& pos, const TString& str)
{
	const char* data = GetBufPtr();

	if (pos >= GetLength())
		return;

	if (GetLength() + str.GetLength() < TEMP_LENGTH)
	{
		char temp[TEMP_LENGTH];
		StrNCpy(temp, data, pos);
		StrCpy(temp + pos, str.GetBufPtr());
		StrCpy(temp + (pos + str.GetLength()), data + pos);
		SetSimple(temp);
	}
	else
	{
		char* temp = new char[GetLength() + str.GetLength() + 1];
		StrNCpy(temp, data, pos);
		StrCpy(temp + pos, str.GetBufPtr());
		StrCpy(temp + (pos + str.GetLength()), data + pos);
		SetSimple(temp);
		delete[] temp;
	}
}
















































void TString::ToBuffer(char* pDst, int) const
{
	StrCpy(pDst, pData);
}

TArchive& operator<<(TArchive& archive, TString& string)
{
	int len = string.GetLength();

	archive.LabelBegin("TString");
	archive << len;

	if (archive.IsReading())
	{
		if (len < 256)
		{
			char temp[256];
			archive.Serialize(temp, len);
			temp[len] = 0;
			string = temp;
		}
		else
		{

			char* temp = new char[len + 1];
			archive.Serialize(temp, len);
			temp[len] = 0;
			string = temp;
			delete[] temp;
		}
	}
	else
	{
		archive << string.pData;
	}

	archive.LabelEnd();

	return archive;
}











































void _splitpath(const char* path, char* drv, char* dir, char* fn, char* ext)
{
	const char* drvSep;
	const char* dirSep;
	const char* extSep;

	if (drv) *drv = 0;
	if (dir) *dir = 0;
	if (fn) *fn = 0;
	if (ext) *ext = 0;


	if (!*path) return;


	drvSep = strchr(path, ':');
	dirSep = strrchr(path, TFileName::CorrectSeparator());
	extSep = strrchr(path, '.');


	if (!dirSep)
	{
		dirSep = strrchr(path, TFileName::WrongSeparator());
	}


	if (drv && drvSep)
	{
		int size = drvSep - path;

		strncpy(drv, path, size);
		drv[size] = 0;
	}


	if (!drvSep) drvSep = path;
	else ++drvSep;


	if (dir && dirSep)
	{

		int size = dirSep - drvSep + 1;
		strncpy(dir, drvSep, size);
		dir[size] = 0;
	}


	if (!dirSep) dirSep = drvSep;
	else ++dirSep;


	if (fn)
	{
		if (extSep)
		{
			if (extSep - dirSep <= 0) extSep = 0;
		}


		if (!extSep) strcpy(fn, dirSep);
		else
		{
			int size = extSep - dirSep;

			strncpy(fn, dirSep, size);
			fn[size] = 0;
		}
	}


	if (ext && extSep) strcpy(ext, extSep + 1);
}


































int TOpCharArray::GetDelimited_Count(const char* pInput, const char* pDelimiters)
{
	int nString = 1;
	bool validCharacters = false;
	while (*pInput)
	{
		if (StrChr(pDelimiters, *pInput))
		{
			if (!StrChr(pDelimiters, pInput[1]))
				++nString;
		}
		else
			validCharacters = true;
		++pInput;
	}

	return validCharacters ? nString : 0;


}


bool TOpCharArray::GetDelimited_Value(char* pDst, const char*& pSrc, const char* pDelimiters, int maxLen)
{
	pDst[0] = 0;

	if (!*pSrc)
		return false;

	int nWrite = 0;


	if (*pSrc)
	{
		while (StrChr(pDelimiters, *pSrc))
			++pSrc;
	}

	while (*pSrc && !StrChr(pDelimiters, *pSrc))
	{
		if (nWrite < maxLen - 1)
			pDst[nWrite++] = *pSrc++;
		else
			++pSrc;
	}

	pDst[nWrite] = 0;
	if (*pSrc)
	{
		while (StrChr(pDelimiters, *pSrc))
			++pSrc;
	}

	return *pSrc != 0;
}





bool TOpCharArray::IsInt(const char* data)
{
	int scan = 0; while (data[scan] && data[scan] == ' ') ++scan;
	if (!data[scan])
		return false;

	if (data[scan] == '-')
		++scan;

	if (data[scan] >= '0' && data[scan] <= '9')
		return true;

	return false;
}



int TOpCharArray::RemoveCharacter(char* buffer, char characterToRemove)
{
	if (characterToRemove == 0)
		return 0;

	char* pRead = buffer;
	char* pWrite = buffer;
	while (*pRead)
	{
		if (*pRead == characterToRemove)


			pRead++;
		else
			*pWrite++ = *pRead++;
	}

	if (pRead == pWrite)
		return 0;

	*pWrite = *pRead;
	return pRead - pWrite;
}



int TOpCharArray::GetCommaDelimitedNumberArray(const char* pInput, int* dDst, int maxDst)
{
	char buffer[512];
	StrCpy(buffer, pInput);
	RemoveCharacter(buffer, ' ');

	int nWritten = 0;
	int nString = GetDelimited_Count(buffer, ",");
	const char* pScan = buffer;
	for (int i = 0; i < nString; ++i)
	{
		char myString[256];
		GetDelimited_Value(myString, pScan, ",", sizeof(myString));

		dDst[nWritten++] = AToI(myString);

		if (nWritten == maxDst)
			return maxDst;
	}

	return nWritten;
}



void TOpCharArray::ToLower(char* buffer)
{
	for (int i = 0; buffer[i]; ++i)
	{
		if (buffer[i] >= 'A' && buffer[i] <= 'Z')
			buffer[i] += 'a' - 'A';
	}
}



float TOpCharArray::ToFloat(const char* buffer)
{
	return AToF(buffer);
}
























unsigned int TOpCharArray::SimpleHashI(const char* buffer)
{
	unsigned int iHash;
	const unsigned char* lpszTmp = reinterpret_cast<const unsigned char*>(buffer);
	for (iHash = 0; *lpszTmp != 0; ++lpszTmp)
	{
		iHash = ((iHash << 5) + *lpszTmp) % 17837;
	}

	return iHash + 1;
}


int TString::Length() const
{
	return GetLength();
}
