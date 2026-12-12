// TModulatorTable.cpp -- sampled modulation curves
#include "TModulatorTable.h"
#include "StdArchive.h"
#include "stdMemory.h"





// TModulatorTable::TModulatorTable
TModulatorTable::TModulatorTable()
{

	StrCpy(m_pszName, "Unnamed");
}
// TModulatorTable::~TModulatorTable
TModulatorTable::~TModulatorTable()
{
}


// TModulatorTable::GetValue -- Interpolate neighboring byte samples for an input in [0,1].
float TModulatorTable::GetValue(float aTime)
{
	float fIndex = (MOD_TABLE_SIZE - 2) * aTime;
	int nIndex = static_cast<int>(fIndex);



	float fFrac = fIndex - nIndex;



	return (float)(m_LookupTable[nIndex] * (1.0f / 255.0f)) * (1.0f - fFrac) +
	       (float)(m_LookupTable[nIndex + 1] * (1.0f / 255.0f)) * fFrac;

}
// TModulatorTable::SetName -- Keep the original truncation and termination behavior for long names.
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


// TModulatorTable::SetName
bool TModulatorTable::SetName(TString aString) { return SetName(aString.GetBufPtr()); }




// TModulatorTable::GetName
const char* TModulatorTable::GetName() { return m_pszName; }

// TModulatorTable::IsName
bool TModulatorTable::IsName(const char* isname)
{
	return StrCmp(m_pszName, isname) == 0;

}
// TModulatorTable::CopyArchive -- Copy the archived name and samples into the live table.
void TModulatorTable::CopyArchive(TModulatorTableArchive* pSrc)
{


	StrCpy(m_pszName, pSrc->m_pszName);

	for (int ii = 0; ii < MOD_TABLE_SIZE; ii++)
	{
		m_LookupTable[ii] = pSrc->m_LookupTable[ii];
	}
}
// TModulatorTable::Serialize -- Stream the name followed by the samples.
bool TModulatorTable::Serialize(TArchive& aArchive)
{

	int tableSize = MOD_TABLE_SIZE;

	aArchive << tableSize;

	if (aArchive.IsReading())
	{
		if (tableSize > MOD_TABLE_SIZE) tableSize = MOD_TABLE_SIZE;

	}
	for (int ii = 0; ii < tableSize; ii++)
	{
		aArchive << m_LookupTable[ii];
	}

	return true;
}
















// TModulatorTableArchive::Serialize -- Use the same stream order as the live table.
bool TModulatorTableArchive::Serialize(TArchive& aArchive)
{


	TString strName;

	if (aArchive.IsReading())
	{
		aArchive << strName;
		StrCpy(m_pszName, strName.GetBufPtr());
	}
	else
	{
		strName.Set("%s", m_pszName);
		aArchive << strName;
	}

	for (int ii = 0; ii < MOD_TABLE_SIZE; ii++)
	{
		aArchive << m_LookupTable[ii];
	}

	return true;
}
// operator<<
TArchive& operator<<(TArchive& archive, TModulatorTableArchive& aModulatorTableArchive)
{
	aModulatorTableArchive.Serialize(archive);
	return archive;
}
