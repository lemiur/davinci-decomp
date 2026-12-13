// PS2 memory card file operations.
#include "ps2MemoryCard.h"
#include <sifdev.h>
#include <stdio.h>





















// TPS2MemCardFile::TPS2MemCardFile
TPS2MemCardFile::TPS2MemCardFile()
	: m_bInitialized(false), m_LastAsyncReturnStatus(MemCardStatus::kSuccess)
{


}





// TPS2MemCardFile::~TPS2MemCardFile
TPS2MemCardFile::~TPS2MemCardFile()
{
}





// TPS2MemCardFile::Read -- Report a zero-byte transfer as a failed read.
int TPS2MemCardFile::Read(const unsigned char* Buf, unsigned int NumBytes, MemCardStatus* pStatus)
{
	if (pStatus)
		*pStatus = MemCardStatus::ERROR;



	if (!Buf)
	{
		if (pStatus)
			*pStatus = MemCardStatus::kInvalidArgument;

		return -1;
	}

	int r1 = sceMcRead(m_FileDescriptor, const_cast<unsigned char*>(Buf), NumBytes);

	if (r1 < 0)
		return -1;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, false);

	if (pStatus)
		*pStatus = s;

	if (r3 > 0)
		return r3;

	return -1;

}





// TPS2MemCardFile::ReadAsync
bool TPS2MemCardFile::ReadAsync(const unsigned char* Buf, unsigned int NumBytes, unsigned int* pNumRead)
{

	if (!Buf)
	{
		return false;
	}


	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();


	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;

	int r = sceMcRead(m_FileDescriptor, const_cast<unsigned char*>(Buf), NumBytes);

	if (r < 0)
		return false;


	pManager->RegisterAsyncFunction(pNumRead, 0, 0);

	return true;
}





// TPS2MemCardFile::Write
int TPS2MemCardFile::Write(const unsigned char* Buf, unsigned int NumBytes, MemCardStatus* pStatus)
{
	if (pStatus)
		*pStatus = MemCardStatus::ERROR;


	if (!Buf)
	{
		if (pStatus)
			*pStatus = MemCardStatus::kInvalidArgument;

		return -1;
	}

	int r1 = sceMcWrite(m_FileDescriptor, Buf, NumBytes);

	if (r1 < 0)
		return -1;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	if (pStatus)
		*pStatus = s;

	if (r3 > 0)
		return r3;

	return -1;

}





// TPS2MemCardFile::WriteAsync
bool TPS2MemCardFile::WriteAsync(const unsigned char* Buf, unsigned int NumBytes, unsigned int* pNumWritten)
{

	if (!Buf)
	{
		return false;
	}


	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();


	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;

	int r = sceMcWrite(m_FileDescriptor, Buf, NumBytes);

	if (r < 0)
		return false;


	pManager->RegisterAsyncFunction(pNumWritten, 0, 0);

	return true;
}





// TPS2MemCardFile::Seek
MemCardStatus TPS2MemCardFile::Seek(int Offset, SeekMode Mode, int* pos)
{
	int ps2mode;

	if (Mode == TMemCardFile::SeekSet)
		ps2mode = SCE_SEEK_SET;
	else if (Mode == TMemCardFile::FROM_CURRENT)
		ps2mode = SCE_SEEK_CUR;
	else
		ps2mode = SCE_SEEK_END;
	int r2, r3;
	int r1 = sceMcSeek(m_FileDescriptor, Offset, ps2mode);

	if (r1 < 0)
		return MemCardStatus::ERROR;


	MemCardStatus s = _SyncWait(r2, r3);

	if (pos)
		*pos = r3;

	return s;
}





// TPS2MemCardFile::SeekAsync
bool TPS2MemCardFile::SeekAsync(int Offset, SeekMode Mode)
{
	printf("SeekAsync()\n");


	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();


	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;

	int ps2mode;

	if (Mode == TMemCardFile::SeekSet)
		ps2mode = SCE_SEEK_SET;
	else if (Mode == TMemCardFile::FROM_CURRENT)
		ps2mode = SCE_SEEK_CUR;
	else
		ps2mode = SCE_SEEK_END;

	int r1 = sceMcSeek(m_FileDescriptor, Offset, ps2mode);

	if (r1 < 0)
		return false;


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}





// TPS2MemCardFile::Flush
MemCardStatus TPS2MemCardFile::Flush()
{
	int r1 = sceMcFlush(m_FileDescriptor);

	if (r1 < 0)
		return MemCardStatus::ERROR;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	return s;
}





// TPS2MemCardFile::FlushAsync
bool TPS2MemCardFile::FlushAsync()
{

	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();


	if (pManager->GetAsyncStatus() == MemCardStatus::kPending)
		return false;

	int r1 = sceMcFlush(m_FileDescriptor);

	if (r1 < 0)
		return false;


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}





// TPS2MemCardFile::Close
MemCardStatus TPS2MemCardFile::Close()
{
	int r1 = sceMcClose(m_FileDescriptor);

	if (r1 < 0)
		return MemCardStatus::ERROR;

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	if (s)
		m_bInitialized = false;

	return s;
}





// TPS2MemCardFile::_Initialize -- Take ownership of the descriptor returned by the card manager.
bool TPS2MemCardFile::_Initialize(int FileDescriptor)
{
	m_bInitialized = true;
	m_FileDescriptor = FileDescriptor;

	return true;
}





// TPS2MemCardFile::Length -- Seek to the end for the size and rewind the file.
int TPS2MemCardFile::Length()
{
	int position;

	if (!Seek(0, TMemCardFile::FROM_END, &position))
		return -1;


	bool success = Seek(0, TMemCardFile::SeekSet, 0);
	return success ? position : -1;


}





// TPS2MemCardFile::GetPosition -- Query the current offset with a relative seek of zero.
int TPS2MemCardFile::GetPosition()
{
	int position;

	const MemCardStatus& status = Seek(0, TMemCardFile::FROM_CURRENT, &position);
	return status ? position : -1;


}
