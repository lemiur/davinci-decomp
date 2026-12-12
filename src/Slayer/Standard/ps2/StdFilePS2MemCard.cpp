#include "StdFilePS2MemCard.h"

void MemCpy(void*, const void*, unsigned int);
unsigned int StrLen(const char*);

static const unsigned int BLOCK_SIZE = 30 * 1024;

inline void TFilePS2MemCard::FlushBlock()
{
	m_pFile->Write(m_pBuffer, m_blockOffset, 0);
	m_blockOffset = 0;
	m_blockAvailableBytes = BLOCK_SIZE;
}
































TFilePS2MemCard::TFilePS2MemCard(bool readFile, const TFileName& fileName)
{
	name = fileName;
	read = readFile;
	m_pMemCard = 0;

	m_fileSize = 0;
	m_dataLoaded = false;
	m_blockBegin = 0;
	m_blockOffset = 0;
	m_blockAvailableBytes = 0;
	m_pBuffer = new unsigned char[BLOCK_SIZE];
}






TFilePS2MemCard::~TFilePS2MemCard()
{
	if (m_pFile->IsInitialized()) // QUIRK: m_pFile is only assigned by Open.
		Close();

	delete[] m_pBuffer;
}






const char* TFilePS2MemCard::GetName()
{
	return name.GetFile();
}






const char* TFilePS2MemCard::GetFilePath() const
{
	return name.GetFilePath();
}








bool TFilePS2MemCard::Open(unsigned int nMode) { return Open(name, nMode); }







bool TFilePS2MemCard::Open(const TFileName& tfnFileName, unsigned int nMode) // NONMATCHING: root length comparison uses a different condition register
{
	const char* pszFileName = tfnFileName.GetFullFilePath();
	const char* pszRootName = TFileName::GetRoot();


	int len = StrLen(pszRootName);
	if (StrLen(pszFileName) >= len)
		pszFileName += len;

	m_pFile = m_pMemCard->OpenFile(pszFileName);
	if (!m_pFile)
	{
		status = FILE_ERROR;
		return false;
	}


	m_accessMode = nMode;
	if (m_accessMode == FILE_READ)
	{
		m_blockAvailableBytes = 0;
		m_fileSize = m_pFile->Length();
	}
	else
	{
		m_blockAvailableBytes = BLOCK_SIZE;
		m_fileSize = 0;
	}

	return status == FILE_OK;
}






bool TFilePS2MemCard::Close()
{
	if (m_accessMode == FILE_WRITE && m_blockOffset)
	{
		FlushBlock();
	}

	m_pFile->Close();

	return status == FILE_OK;
}






unsigned int TFilePS2MemCard::Pos()
{
	return m_blockBegin + m_blockOffset;
}








unsigned int TFilePS2MemCard::Eof()
{
	return m_fileSize == m_blockBegin + m_blockOffset;
}






unsigned int TFilePS2MemCard::SeekStart(int offset)
{


	if (m_fileSize < offset)
		offset = m_fileSize;

	unsigned int newOffset = offset - m_blockBegin;


	int forward = newOffset - m_blockOffset;
	m_blockOffset = newOffset;
	if (m_blockOffset >= BLOCK_SIZE)
		m_blockAvailableBytes = 0;
	else if (m_dataLoaded)
	{

		m_blockAvailableBytes -= forward;
	}

	return 0;
}









unsigned int TFilePS2MemCard::SeekCur(int offset)
{
	m_blockOffset += offset;

	if (m_blockOffset + m_blockBegin > m_fileSize)
		m_blockOffset = m_fileSize - m_blockBegin;

	if (m_blockOffset >= BLOCK_SIZE)
		m_blockAvailableBytes = 0;
	else if (m_dataLoaded)
		m_blockAvailableBytes -= offset;

	return Pos();
}











unsigned int TFilePS2MemCard::SeekEnd(int) { return m_fileSize; }






unsigned int TFilePS2MemCard::Length()
{

	int len;
	if (m_pFile->IsInitialized())
		len = m_fileSize;
	else
	{
		if (!Open(FILE_READ))
			return 0;

		len = m_pFile->Length();

		m_pFile->Close();
	}

	return len;
}






void TFilePS2MemCard::LoadBlock()
{
	if (Eof())
		return;




	if (m_dataLoaded)
	{
		while (m_blockOffset - BLOCK_SIZE >= BLOCK_SIZE)
		{

			m_blockOffset -= BLOCK_SIZE;
			m_blockBegin += BLOCK_SIZE;
		}
	}
	else
	{
		unsigned int forward = m_blockOffset / BLOCK_SIZE;
		m_blockOffset -= forward * BLOCK_SIZE;
		m_blockBegin += forward * BLOCK_SIZE;
	}


	if (m_dataLoaded)
	{
		m_blockOffset -= BLOCK_SIZE;

		m_blockBegin += BLOCK_SIZE;
	}

	unsigned int readBytes = BLOCK_SIZE;

	if (m_blockBegin + readBytes > m_fileSize)
		readBytes = m_fileSize - m_blockBegin;

	m_pFile->Read(m_pBuffer, readBytes, 0);

	m_blockAvailableBytes = readBytes - m_blockOffset;

	m_dataLoaded = true;
}






bool TFilePS2MemCard::Read(void* pDst, unsigned int pLen)
{


	if (!pDst)
	{

		return pLen == 0;
	}




	if (pLen < m_blockAvailableBytes)
	{
		MemCpy(pDst, m_pBuffer + m_blockOffset, pLen);
		m_blockOffset += pLen;
		m_blockAvailableBytes -= pLen;
		return true;
	}


	if (m_blockOffset >= BLOCK_SIZE)
		LoadBlock();

	if (!m_dataLoaded)
		LoadBlock();


	unsigned char* pWrite = static_cast<unsigned char*>(pDst);
	unsigned int bytes = pLen;
	while (bytes > 0)
	{
		if (Eof())
		{
			return false;
		}

		unsigned int readBytes = bytes;
		if (m_blockOffset + readBytes > BLOCK_SIZE)
			readBytes = BLOCK_SIZE - m_blockOffset;

		MemCpy(pWrite, m_pBuffer + m_blockOffset, readBytes);
		m_blockAvailableBytes -= readBytes;
		bytes -= readBytes;
		pWrite += readBytes;
		m_blockOffset += readBytes;

		if (m_blockOffset == BLOCK_SIZE)
			LoadBlock();
	}

	return true;
}



















bool TFilePS2MemCard::Write(const void* pData, unsigned int pLen) // NONMATCHING: write loop entry and block flush scheduling differ
{


	if (!pData)
	{

		return pLen == 0;
	}

	const unsigned char* pWrite = static_cast<const unsigned char*>(pData);


	if (pLen < m_blockAvailableBytes)
	{
		MemCpy(m_pBuffer + m_blockOffset, pWrite, pLen);
		m_blockOffset += pLen;
		m_blockAvailableBytes -= pLen;
		return true;
	}



	unsigned int bytes = pLen;
	while (bytes > 0)
	{
		unsigned int writeBytes = bytes;
		if (m_blockOffset + writeBytes > BLOCK_SIZE)
			writeBytes = BLOCK_SIZE - m_blockOffset;

		MemCpy(m_pBuffer + m_blockOffset, pWrite, writeBytes);
		m_blockAvailableBytes -= writeBytes;
		bytes -= writeBytes;
		pWrite += writeBytes;
		m_blockOffset += writeBytes;

		if (m_blockOffset == BLOCK_SIZE)
			FlushBlock();
	}

	return true;
}






bool TFilePS2MemCard::WriteAsync(const void* pData, unsigned int pLen) // NONMATCHING: virtual WriteAsync result has an extra byte mask
{


	if (!pData)
		return false;


	unsigned int bytesWritten;
	bool result = m_pFile->WriteAsync(static_cast<const unsigned char*>(pData), pLen, &bytesWritten);

	return result;
}

