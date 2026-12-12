// StdGlobalLocalizedText.cpp -- length-prefixed strings and editable copies
#include "StdGlobalLocalizedText.hpp"
#include "stdMemory.h"

namespace localization
{
	unsigned char g_hugeBuffer[4096];
}

using localization::g_hugeBuffer;













localization::TText::TText(unsigned char* value)
{
	m_Value = value;


}


TString localization::TText::ASCIIString() const
{



	if (m_Value)
		return TString(reinterpret_cast<char*>(m_Value + 2));

	return TString();

}


void localization::TTextModified::Clear()
{
	delete[] m_Value;
	m_Value = 0;
}





inline void localization::TTextModified::SetValue(const unsigned char* source, int length)
{
	delete[] m_Value;
	m_Value = new unsigned char[length + 3];
	MemCpy(m_Value + 2, source, length);
	m_Value[0] = length >> 8;
	m_Value[1] = length;
	m_Value[length + 2] = 0;
}






















localization::TTextModified::~TTextModified()
{
	delete[] m_Value;
}









void localization::TTextModified::ReplaceCharacterWithString(char characterToReplace, const TString& stringToInsert)
{
	ReplaceCharacterWithString(characterToReplace, *stringToInsert);
}

void localization::TTextModified::ReplaceCharacterWithString(char characterToReplace, const char* stringToInsert)
{
	if (IsEmpty())
		return;

	int pos = 0;



	for (const unsigned char* source = UnicodeString(); *source; source++)
	{

		if (*source == characterToReplace)
		{
			for (const char* c = stringToInsert; *c; c++)
			{
				g_hugeBuffer[pos++] = *c;

			}
		}
		else
		{
			g_hugeBuffer[pos++] = *source;

		}
	}

	SetValue(g_hugeBuffer, pos);
}

void localization::TTextModified::AppendText(const localization::TText& textToAppend)
{
	int pos = 0;
	if (IsEmpty() == false)
	{



		for (const unsigned char* source = UnicodeString(); *source; source++)
		{

			g_hugeBuffer[pos++] = *source;

		}
	}



	for (const unsigned char* source = textToAppend.UnicodeString(); *source; source++)
	{

		g_hugeBuffer[pos++] = *source;

	}

	SetValue(g_hugeBuffer, pos);
}

void localization::TTextModified::AppendText(const char* textToAppend)
{
	int pos = 0;
	if (IsEmpty() == false)
	{



		for (const unsigned char* source = UnicodeString(); *source; source++)
		{

			g_hugeBuffer[pos++] = *source;

		}
	}
	for (const char* c = textToAppend; *c; c++)
	{
		g_hugeBuffer[pos++] = *c;

	}

	SetValue(g_hugeBuffer, pos);
}























void localization::TTextModified::Trim(int lastChar)
{


	MemCpy(g_hugeBuffer, UnicodeString(), lastChar);
	SetValue(g_hugeBuffer, lastChar);
}
