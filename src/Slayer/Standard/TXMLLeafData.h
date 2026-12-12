#ifndef TXMLLEAFDATA_H
#define TXMLLEAFDATA_H

class TXMLLeafData
{
public:
	const char* m_namespaceURI;
	const char* m_localName;
	const char* m_qualifiedName;

	TXMLLeafData(const char* qName);
};

#endif
