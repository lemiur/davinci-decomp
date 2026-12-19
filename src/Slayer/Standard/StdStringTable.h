#ifndef STDSTRINGTABLE_H
#define STDSTRINGTABLE_H

#include "stdMemory.h"
#include "StdDynArray.h"
#include "StdArchive.h"
class TStrTable
{
public: friend class TMMesh; friend TArchive& operator<<(TArchive& archive, TStrTable& table);
	TStrTable(int defaultSize = 2048);
	~TStrTable();
	unsigned short Insert(const char* pData, bool useDuplicateIfAvail);
	unsigned char Find(const char* pData, unsigned short& idx);
	void Reset(); void TrackNullString();
	const char* operator[](unsigned short idx) const; int StringCount() const { return m_dString.Length(); } int CharCountUsed() const { return m_offsetCur; }
protected:
	unsigned short InsertRawString(const char* pData, bool useDuplicateIfAvail);
	void Resize();
	unsigned int m_bytesTotal;
	unsigned int m_bytesFree;
	unsigned int m_offsetCur;
	TArray<unsigned int> m_dString;
	char* m_pBuffer;
	int m_baseSize;
	bool m_trackNullString;
};





inline const char* TStrTable::operator[](unsigned short idx) const { return idx == 0xffff ? "" : m_pBuffer + m_dString[idx]; }
inline void TStrTable::Reset()
{
	delete[] m_pBuffer;
	m_dString.Reset();
	m_offsetCur = 0;
	m_bytesFree = 0;
	m_bytesTotal = 0;
	m_pBuffer = 0;
	m_trackNullString = 0;
}

// operator<< -- Archive a string table. A written table is packed: its free tail is not stored.
inline TArchive& operator<<(TArchive& archive, TStrTable& table)
{
	archive.IsReading(); // QUIRK: retail asks once more here and drops the answer.
	if (archive.IsReading())
		archive << table.m_bytesTotal << table.m_bytesFree;
	else
	{
		unsigned int bytesTotal = table.m_bytesTotal;
		bytesTotal -= table.m_bytesFree;
		unsigned int bytesFree = 0;
		archive << bytesTotal << bytesFree;
	}
	archive << table.m_offsetCur;
	archive << table.m_dString;
	if (archive.IsReading())
		table.m_pBuffer = new char[table.m_bytesTotal];
	archive.Serialize(table.m_pBuffer, table.m_offsetCur);
	return archive;
}
inline TStrTable::TStrTable(int defaultSize)
{
	m_pBuffer = 0;
	m_baseSize = defaultSize;
	Reset();
}







































inline TStrTable::~TStrTable()
{
	delete[] m_pBuffer;
}










inline unsigned short TStrTable::Insert(const char* pData, bool useDuplicateIfAvail)
{

	if (*pData == 0)
	{

		if (m_trackNullString) return 0; return (unsigned short)-1;
	}



	return InsertRawString(pData, useDuplicateIfAvail);
}


inline unsigned short TStrTable::InsertRawString(const char* pData, bool useDuplicateIfAvail)
{ unsigned short idx; unsigned int len;
	if (useDuplicateIfAvail)
	{

		if (Find(pData, idx))
		{
			return m_dString.Add(m_dString[idx]);
		}
	}

	len = StrLen(pData) + 1;
	while (len > m_bytesFree)
		Resize();

	idx = m_dString.Add(m_offsetCur);

	MemCpy(m_pBuffer + m_offsetCur, pData, len);
	m_offsetCur += len;
	m_bytesFree -= len;

	return idx;
}


inline unsigned char TStrTable::Find(const char* pData, unsigned short& idx)
{
	for (int i = 0; i < m_dString.Length(); i++)
		if (StrCmp((*this)[i], pData) == 0)
		{
			idx = i;
			return 1;
		}
	return 0;
}


inline void TStrTable::TrackNullString()
{
	m_trackNullString = true;
	InsertRawString("", false);
}























inline void TStrTable::Resize()
{
	if (!m_bytesTotal)
	{
		m_bytesTotal = m_bytesFree = m_baseSize;
		m_pBuffer = new char[m_bytesTotal];
	}
	else
	{
		char* pNewBuffer = new char[m_bytesTotal * 2];
		MemCpy(pNewBuffer, m_pBuffer, m_bytesTotal);
		delete[] m_pBuffer;
		m_pBuffer = pNewBuffer;
		m_bytesFree += m_bytesTotal;
		m_bytesTotal *= 2;
	}
}
#endif
