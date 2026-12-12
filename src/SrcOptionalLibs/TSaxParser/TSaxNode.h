#ifndef TSAXNODE_H
#define TSAXNODE_H

#include "StdDynArray.h"

class TXMLLeafData
{
public:
	TXMLLeafData(const char* qName);
	const char* m_namespaceURI;
	const char* m_localName;
	const char* m_qualifiedName;
};

class TXMLAttribute : public TXMLLeafData
{
public:
	TXMLAttribute(const char* qName, const char* value);
	const char* m_value;
};

class TSaxNameAttribMap
{
public:
	TSaxNameAttribMap() : m_dataMap(0) {}
	TArray<TXMLAttribute>* m_dataMap;
};

class TSaxNode
{
public:
	TSaxNode(const TXMLLeafData* pData, const TSaxNameAttribMap* pAttribute);
	const TXMLLeafData* m_pData;
	const TSaxNameAttribMap* m_pAttributes;
};

#endif
