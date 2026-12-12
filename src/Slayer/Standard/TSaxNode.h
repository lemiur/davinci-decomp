#ifndef TSAXNODE_H
#define TSAXNODE_H

class TXMLLeafData;
class TSaxNameAttribMap;

class TSaxNode
{
public:
	const TXMLLeafData* m_pData;
	const TSaxNameAttribMap* m_pAttributes;

	TSaxNode(const TXMLLeafData* pData, const TSaxNameAttribMap* pAttribute);
};

#endif
