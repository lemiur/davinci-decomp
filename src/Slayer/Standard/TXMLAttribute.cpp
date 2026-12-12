#include "TXMLAttribute.h"














TXMLAttribute::TXMLAttribute(const char* qName, const char* value)
	: TXMLLeafData(qName), m_value(value)
{

}





































const TXMLAttribute* TSaxNameAttribMap::GetAttribute(int attributeIdx) const
{
	if (!m_dataMap)
		return 0;

	if (attributeIdx >= 0 && attributeIdx < Length())
		return &(*m_dataMap)[attributeIdx];
	return 0;
}
