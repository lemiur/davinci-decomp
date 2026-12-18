#ifndef TXMLPROPERTYFORMATTER_H
#define TXMLPROPERTYFORMATTER_H

#include "StdAssert.h"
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
	if (attr)
	{
		data = attr->GetValue();
		return true;
	}
	return false;
}

inline bool TXMLPropertyTextStreamReader::XML_Attr(const char* attrName, float& data)
{
	ValidateName(attrName);
	const TXMLPropAttrLink* attr = m_pCurrent->FindAttr(attrName);
	if (attr)
	{
		data = attr->GetValue().ToFloat();
		return true;
	}
	return false;
}

template <class T> inline bool TXMLPropertyTextStreamReader::XML_Attr(const char* attrName, T& data)
{
	ValidateName(attrName);
	const TXMLPropAttrLink* attr = m_pCurrent->FindAttr(attrName);
	if (attr)
	{
		XML_DeserializationDelegate(data, attr->GetValue());
		return true;
	}
	return false;
}

class TXMLPropertyFormatter
{
public:
	template <class T> bool XML_Attr(const char* attrName, T& data);
	template <class T> void XML_ElementList(const char* name, TArray<T>& list, int max = 0x7fffffff)
	{
		switch (m_format)
		{
		case FORMAT_TextRead:
			m_textReader.XML_ElementList(*this, name, list, max);
			break;
		case FORMAT_BinaryRead:
			m_binaryReader.XML_ElementList(*this, name, list, max);
			break;
		case FORMAT_TextWrite:
		case FORMAT_BinaryWrite:
			Abort(TString("XML output serialization is disabled!"));
		}
	}

	bool XML_IsReading() const { return m_format == FORMAT_TextRead || m_format == FORMAT_BinaryRead; }

	enum TFormat { FORMAT_TextRead, FORMAT_TextWrite, FORMAT_BinaryRead, FORMAT_BinaryWrite };
	TFormat m_format;
	TXMLPropertyTextStreamReader m_textReader;
	TXMLPropertyBinaryStreamReader m_binaryReader;
};

// Retail calls the float and unsigned char attributes out of line everywhere (one copy each, 001e3460 and
// 003b3dd0) but inlines TString, TIDString, bool, int, short and the unsigned ones: the template is not inline,
// and the inlined types are inline specializations of it.
template <class T> bool TXMLPropertyFormatter::XML_Attr(const char* attrName, T& data)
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
		Abort(TString("XML output serialization is disabled!"));
	}
	return false;
}

template <> inline bool TXMLPropertyFormatter::XML_Attr<TString>(const char* attrName, TString& data)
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
		Abort(TString("XML output serialization is disabled!"));
	}
	return false;
}


template <> inline bool TXMLPropertyFormatter::XML_Attr<TIDString>(const char* attrName, TIDString& data)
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
		Abort(TString("XML output serialization is disabled!"));
	}
	return false;
}


template <> inline bool TXMLPropertyFormatter::XML_Attr<bool>(const char* attrName, bool& data)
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
		Abort(TString("XML output serialization is disabled!"));
	}
	return false;
}


template <> inline bool TXMLPropertyFormatter::XML_Attr<int>(const char* attrName, int& data)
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
		Abort(TString("XML output serialization is disabled!"));
	}
	return false;
}


template <> inline bool TXMLPropertyFormatter::XML_Attr<short>(const char* attrName, short& data)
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
		Abort(TString("XML output serialization is disabled!"));
	}
	return false;
}


template <> inline bool TXMLPropertyFormatter::XML_Attr<unsigned short>(const char* attrName, unsigned short& data)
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
		Abort(TString("XML output serialization is disabled!"));
	}
	return false;
}


template <> inline bool TXMLPropertyFormatter::XML_Attr<unsigned int>(const char* attrName, unsigned int& data)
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
		Abort(TString("XML output serialization is disabled!"));
	}
	return false;
}

#endif
