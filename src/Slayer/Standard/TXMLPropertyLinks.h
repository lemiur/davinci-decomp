#ifndef TXMLPROPERTYLINKS_H
#define TXMLPROPERTYLINKS_H

#include "StdString.h"

class TXMLPropValueLink;























// The vtable pointer is at +0x0 (the first member is at +0x4); its functions are not reconstructed yet.
class TXMLPropNodeLink
{
public:
	virtual ~TXMLPropNodeLink();















	bool MeetsCriteria(const char* name, const char* selectAttrValue, const char* selectAttrName) const;
	const TXMLPropNodeLink* GetSibling(const char* name) const;

	TString m_name;
	TXMLPropNodeLink* m_pSibling;
	TXMLPropNodeLink* m_pChild;
	char unk10[0xc]; // m_attrList (an array of an element type not reconstructed yet)
	TXMLPropValueLink* m_pValue;
};

#endif
