#ifndef TXMLPROPERTYTEXTSTREAM_H
#define TXMLPROPERTYTEXTSTREAM_H

#include "StdDynArray.h"
#include "TXMLPropertyLinks.h"

class TXMLPropertyFormatter;

class TXMLPropertyTextStream
{
public:
	const TXMLPropNodeLink* FindChild(const char* name, const char* selectAttrValue, const char* selectAttrName) const;

	const TXMLPropNodeLink* m_pCurrent;
};

class TXMLPropertyTextStreamReader : public TXMLPropertyTextStream
{
public:
	bool XML_Attr(const char* attrName, TString& data);
	bool XML_Attr(const char* attrName, float& data);
	template <class T> void XML_ElementList(TXMLPropertyFormatter& f, const char* name, TArray<T>& list, int max);
	template <class T> bool XML_Attr(const char* attrName, T& data);
};
#include "TXMLPropertyTextStream.hpp"

#endif
