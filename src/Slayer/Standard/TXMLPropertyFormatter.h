#ifndef TXMLPROPERTYFORMATTER_H
#define TXMLPROPERTYFORMATTER_H

#include "StdSimple.h"
#include "stdMemory.h"
#include "TXMLPropertyTextStream.h"
#include "TXMLPropertyBinaryStream.hpp"









































inline void ValidateName(const char* name)
{
	for (int i = 0, n = StrLen(name); i < n; ++i)
	{
		if (name[i] == ' ' || name[i] == '\t')
		{
			Warning(WARNING_Programming, TString("Whitespace in XML name %s", name));
			break;
		}
	}
}

inline bool TXMLPropertyTextStreamReader::XML_Attr(const char* attrName, TString& data)
{
	ValidateName(attrName);
	const TXMLPropAttrLink* attr = m_pCurrent->FindAttr(attrName);
	if (!attr)
		return false;
	data = attr->GetValue();
	return true;
}

inline bool TXMLPropertyTextStreamReader::XML_Attr(const char* attrName, float& data)
{
	ValidateName(attrName);
	const TXMLPropAttrLink* attr = m_pCurrent->FindAttr(attrName);
	if (!attr)
		return false;
	data = attr->GetValue().ToFloat();
	return true;
}

class TXMLPropertyFormatter
{
public:
	template <class T> bool XML_Attr(const char* attrName, T& data)
	{
		ValidateName(attrName);
		switch (m_format)
		{
		case FORMAT_TextRead:
			return m_textReader.XML_Attr(attrName, data);
		case FORMAT_BinaryRead:
			return m_binaryReader.XML_Attr(attrName, data);
		case FORMAT_TextWrite:
		case FORMAT_BinaryWrite:
			IStandard->base.pAbort(*TString("XML output serialization is disabled!"));
		}
		return false;
	}

	bool XML_IsReading() const { return m_format == FORMAT_TextRead || m_format == FORMAT_BinaryRead; }

	enum TFormat { FORMAT_TextRead, FORMAT_TextWrite, FORMAT_BinaryRead, FORMAT_BinaryWrite };
	TFormat m_format;
	TXMLPropertyTextStreamReader m_textReader;
	TXMLPropertyBinaryStreamReader m_binaryReader;
};

#endif
