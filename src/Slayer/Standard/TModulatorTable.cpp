// TModulatorTable.cpp -- sampled modulation curves
#include "TModulatorTable.h"
#include "StdArchive.h"
#include "stdMemory.h"






TModulatorTable::TModulatorTable() // NONMATCHING: string pool offsets need StdString.h literals
{

	StrCpy(m_pszName, "Unnamed");
}

TModulatorTable::~TModulatorTable()
{
}



float TModulatorTable::GetValue(float aTime) // NONMATCHING: sample interpolation evaluation order
{
	float fIndex = (MOD_TABLE_SIZE - 2) * aTime;
	int nIndex = static_cast<int>(fIndex);



	float fFrac = fIndex - nIndex;

	const float scale = 1.0f / 255.0f;

	return (1.0f - fFrac) * (scale * m_LookupTable[nIndex]) +
	       fFrac * (scale * m_LookupTable[nIndex + 1]);

}

bool TModulatorTable::SetName(const char* pszName)
{


	int sLen = StrLen(pszName);
	if (sLen < MOD_NAME_SIZE)
	{
		StrNCpy(m_pszName, pszName, sLen);
		m_pszName[sLen] = 0;
	}
	else
	{
		StrNCpy(m_pszName, pszName, MOD_NAME_SIZE - 1);
		m_pszName[MOD_NAME_SIZE] = 0; // BUG: the original writes one byte past the name.
	}
	m_pszName[MOD_NAME_SIZE - 1] = 0;

	return true;
}



bool TModulatorTable::SetName(TString aString) { return SetName(aString.pData); } // NONMATCHING: needs TString copy constructor in StdString.h





const char* TModulatorTable::GetName() { return m_pszName; }


bool TModulatorTable::IsName(const char* isname)
{
	return StrCmp(m_pszName, isname) == 0;

}

void TModulatorTable::CopyArchive(TModulatorTableArchive* pSrc)
{


	StrCpy(m_pszName, pSrc->m_pszName);

	for (int ii = 0; ii < MOD_TABLE_SIZE; ii++)
	{
		m_LookupTable[ii] = pSrc->m_LookupTable[ii];
	}
}
/*
bool TModulatorTable::Serialize(TArchive& aArchive) // NONMATCHING: needs IsLoading and stream operators in StdArchive.h
{

	int tableSize = MOD_TABLE_SIZE;

	aArchive << tableSize;

	if (aArchive.IsLoading())
	{
		if (tableSize > MOD_TABLE_SIZE)
			tableSize = MOD_TABLE_SIZE;
	}
	for (int ii = 0; ii < tableSize; ii++)
	{
		aArchive << m_LookupTable[ii];
	}

	return true;
}
*/















/*
bool TModulatorTableArchive::Serialize(TArchive& aArchive) // NONMATCHING: needs StdArchive.h stream operators and TString::Set in StdString.h
{


	TString strName;

	if (aArchive.IsLoading())
	{
		aArchive << strName;
		StrCpy(m_pszName, strName.pData);
	}
	else
	{
		strName.Set(m_pszName);
		aArchive << strName;
	}

	for (int ii = 0; ii < MOD_TABLE_SIZE; ii++)
	{
		aArchive << m_LookupTable[ii];
	}
	return true;
}
*/

TArchive& operator<<(TArchive& archive, TModulatorTableArchive& aModulatorTableArchive)
{
	aModulatorTableArchive.Serialize(archive);
	return archive;
}
