#ifndef TXMLPROPERTYLINKS_H
#define TXMLPROPERTYLINKS_H

#include "StdString.h"
#include "StdDynArray.h"

class TXMLPropDataLink
{
public:
	TXMLPropDataLink(const TString& value) : m_value(value) {}
	TString m_value;
	const TString& GetValue() const { return m_value; }
};

class TXMLPropAttrLink : public TXMLPropDataLink
{
public:
	TXMLPropAttrLink(const TString& name, const TString& value) : TXMLPropDataLink(value), m_attrName(name) {}
	TString m_attrName;
};

class TXMLPropValueLink : public TXMLPropDataLink
{
public:
	TXMLPropValueLink(const TString& value) : TXMLPropDataLink(value) {}
};

class TXMLPropNodeLink
{
public:
	TXMLPropNodeLink(const TString& name) : m_name(name), m_pSibling(0), m_pChild(0), m_pValue(0) {}
	virtual ~TXMLPropNodeLink();
	const TString& GetName() const { return m_name; }
	void SetValue(TXMLPropValueLink* value) { m_pValue = value; }
	void AddAttr(TXMLPropAttrLink* attr) { m_attrList.Add(attr); }
	void AddChild(TXMLPropNodeLink* child)
	{
		TXMLPropNodeLink** walk = &m_pChild;
		while (*walk)
			walk = &(*walk)->m_pSibling;
		*walk = child;
	}
	bool MeetsCriteria(const char* name, const char* selectAttrValue, const char* selectAttrName) const;
	const TXMLPropAttrLink* FindAttr(const char* name) const;
	const TXMLPropNodeLink* GetSibling(const char* name) const;
	TString m_name;
	TXMLPropNodeLink* m_pSibling;
	TXMLPropNodeLink* m_pChild;
	TArray<TXMLPropAttrLink*> m_attrList;
	TXMLPropValueLink* m_pValue;
};
#endif
