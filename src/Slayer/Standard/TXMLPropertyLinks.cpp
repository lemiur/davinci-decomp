#include "TXMLPropertyLinks.h"
#include "stdMemory.h"

// flags: -inline deferred
// Calls to later definitions in this unit are inlined.












TXMLPropNodeLink::~TXMLPropNodeLink()
{

	for (TXMLPropNodeLink* pWalk = m_pChild; pWalk; )
	{
		TXMLPropNodeLink* pSibling = pWalk->m_pSibling;
		delete pWalk;
		pWalk = pSibling;
	}
	delete m_pValue;
	for (int i = 0; i < m_attrList.Length(); ++i)
		delete m_attrList[i];
	m_attrList.Clear();
}






















































bool TXMLPropNodeLink::MeetsCriteria(const char* name, const char* selectAttrValue, const char* selectAttrName) const
{
	if (StrICmp(name, *m_name) != 0)
		return false;


	if (selectAttrValue && selectAttrName)
	{
		if (const TXMLPropAttrLink* pAttr = FindAttr(selectAttrName))
		{
			return !StrCmp(*pAttr->GetValue(), selectAttrValue);
		}
		return false;
	}
	return true;
}



const TXMLPropAttrLink* TXMLPropNodeLink::FindAttr(const char* name) const
{
	for (TXMLPropAttrLink* const* walk = m_attrList.Begin(); walk != m_attrList.End(); ++walk)
	{
		if (StrICmp(*(*walk)->m_attrName, name) == 0)
		{
			return *walk;
		}
	}
	return 0;
}



const TXMLPropNodeLink* TXMLPropNodeLink::GetSibling(const char* name) const
{
	for (TXMLPropNodeLink* pWalk = m_pSibling; pWalk; pWalk = pWalk->m_pSibling)
		if (StrICmp(*pWalk->m_name, name) == 0)
			return pWalk;
	return 0;
}
