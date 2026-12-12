#ifndef TXMLATTRIBUTE_H
#define TXMLATTRIBUTE_H
#include "TXMLLeafData.h"
#include "StdDynArray.h"

class TXMLAttribute : public TXMLLeafData
{
public:
	const char* m_value;

	TXMLAttribute(const char* qName, const char* value);
};

class TSaxNameAttribMap
{
public:
	// TSaxNameAttribMap -- The parser supplies a borrowed array only when attributes exist.
	TSaxNameAttribMap() : m_dataMap(0) {}
	TArray<TXMLAttribute>* m_dataMap;
	// Length
	int Length() const { return m_dataMap ? m_dataMap->Length() : 0; }
	const TXMLAttribute* GetAttribute(int attributeIdx) const;
};

#endif
