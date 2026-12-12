// StdRtti.cpp -- runtime type identities
#include "StdRtti.h"

































































TTypeInfoPrim::TTypeInfoPrim()
{
	m_nID = 0;

}

TTypeInfoPrim::TTypeInfoPrim(const TTypeInfoPrim& aTypeInfo)
{
	m_nID = aTypeInfo.m_nID;
}

TTypeInfoPrim::TTypeInfoPrim(unsigned int nID)
{
	m_nID = nID;
}

bool TTypeInfoPrim::operator==(const TTypeInfoPrim& aTypeInfo) const
{
	return m_nID == aTypeInfo.m_nID;
}

bool TTypeInfoPrim::operator!=(const TTypeInfoPrim& aTypeInfo) const
{
	return m_nID != aTypeInfo.m_nID;
}
