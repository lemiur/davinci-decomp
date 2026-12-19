#ifndef STDIDSTRING_H
#define STDIDSTRING_H

#include "crc32.h"

class TString;
class TArchive;

class TIDString
{
public:
	struct string_literal_initialization_helper {};
	TIDString();
	TIDString(const char* name);
	TIDString(const TString& s);
	TIDString(const char* name, string_literal_initialization_helper) : m_CRC(stricrc32(name)) {}
	unsigned int m_CRC;
	bool IsEmpty() const { return m_CRC == 0; }
	friend bool operator==(const TIDString& left, const TIDString& right) { return left.m_CRC == right.m_CRC; }
	bool operator!=(const TIDString& other) const { return m_CRC != other.m_CRC; }
};

void ShutdownIDStringsDebugTable();
TIDString TIDStringLiteral(const char* stringLiteral);
TArchive& operator<<(TArchive& a, TIDString& id);

#include "StdIDString.hpp"

#endif
