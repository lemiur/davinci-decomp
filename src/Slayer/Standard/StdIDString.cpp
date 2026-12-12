#include "StdIDString.h"
#include "StdString.h"
#include "StdArchive.h"

































































































void ShutdownIDStringsDebugTable() { }


TIDString TIDStringLiteral(const char* stringLiteral)
{
	return TIDString(stringLiteral, TIDString::string_literal_initialization_helper());
}


























TIDString::TIDString(const char* s)
{

	m_CRC = stricrc32(s);
}


TIDString::TIDString(const TString& s)
	: m_CRC(stricrc32(*s))
{




}

















TArchive& operator<<(TArchive& a, TIDString& id)
{
	if (a.IsReading())
	{
		TString s;
		a << s;
		id = TIDString(s);
	}









	return a;
}
