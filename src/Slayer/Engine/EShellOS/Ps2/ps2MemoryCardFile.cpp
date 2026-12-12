// PS2 memory card file operations.
#include "ps2MemoryCard.h"
#include <sifdev.h>

using namespace MemCard;
extern "C" int printf(const char*, ...);




















TPS2MemCardFile::TPS2MemCardFile() // NONMATCHING: bytes exact, needs MemCardStatus default initialization in StdFilePS2MemCard.h for line 28
	: m_bInitialized(false)
{
	SetStatus(m_LastAsyncReturnStatus, SUCCESS);

}






TPS2MemCardFile::~TPS2MemCardFile()
{
}






int TPS2MemCardFile::Read(const unsigned char* Buf, unsigned int NumBytes, MemCardStatus* pStatus) // NONMATCHING: needs MemCardStatus construction and copy in StdFilePS2MemCard.h
{
	if (pStatus)
		SetStatus(*pStatus, ERROR);



	if (!Buf)
	{
		if (pStatus)
			SetStatus(*pStatus, INVALID_ARGUMENT);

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






bool TPS2MemCardFile::ReadAsync(const unsigned char* Buf, unsigned int NumBytes, unsigned int* pNumRead)
{

	if (!Buf)
	{
		return false;
	}


	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();


	if (pManager->GetAsyncStatus().m_StatusCode == BUSY)
		return false;

	int r = sceMcRead(m_FileDescriptor, const_cast<unsigned char*>(Buf), NumBytes);

	if (r < 0)
		return false;


	pManager->RegisterAsyncFunction(pNumRead, 0, 0);

	return true;
}






int TPS2MemCardFile::Write(const unsigned char* Buf, unsigned int NumBytes, MemCardStatus* pStatus) // NONMATCHING: needs MemCardStatus construction and copy in StdFilePS2MemCard.h
{
	if (pStatus)
		SetStatus(*pStatus, ERROR);


	if (!Buf)
	{
		if (pStatus)
			SetStatus(*pStatus, INVALID_ARGUMENT);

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






bool TPS2MemCardFile::WriteAsync(const unsigned char* Buf, unsigned int NumBytes, unsigned int* pNumWritten)
{

	if (!Buf)
	{
		return false;
	}


	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();


	if (pManager->GetAsyncStatus().m_StatusCode == BUSY)
		return false;

	int r = sceMcWrite(m_FileDescriptor, Buf, NumBytes);

	if (r < 0)
		return false;


	pManager->RegisterAsyncFunction(pNumWritten, 0, 0);

	return true;
}






MemCardStatus TPS2MemCardFile::Seek(int Offset, SeekMode Mode, int* pos) // NONMATCHING: needs MemCardStatus construction and copy in StdFilePS2MemCard.h
{
	int ps2mode;

	if (Mode == FROM_START)
		ps2mode = SCE_SEEK_SET;
	else if (Mode == FROM_CURRENT)
		ps2mode = SCE_SEEK_CUR;
	else
		ps2mode = SCE_SEEK_END;
	int r2, r3;
	int r1 = sceMcSeek(m_FileDescriptor, Offset, ps2mode);

	if (r1 < 0)
		return Status(ERROR);


	MemCardStatus s = _SyncWait(r2, r3);

	if (pos)
		*pos = r3;

	return s;
}






bool TPS2MemCardFile::SeekAsync(int Offset, SeekMode Mode)
{
	printf("SeekAsync()\n");


	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();


	if (pManager->GetAsyncStatus().m_StatusCode == BUSY)
		return false;

	int ps2mode;

	if (Mode == FROM_START)
		ps2mode = SCE_SEEK_SET;
	else if (Mode == FROM_CURRENT)
		ps2mode = SCE_SEEK_CUR;
	else
		ps2mode = SCE_SEEK_END;

	int r1 = sceMcSeek(m_FileDescriptor, Offset, ps2mode);

	if (r1 < 0)
		return false;


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}






MemCardStatus TPS2MemCardFile::Flush() // NONMATCHING: needs MemCardStatus construction and copy in StdFilePS2MemCard.h
{
	int r1 = sceMcFlush(m_FileDescriptor);

	if (r1 < 0)
		return Status(ERROR);

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	return s;
}






bool TPS2MemCardFile::FlushAsync()
{

	TPS2MemCardManager* pManager = TPS2MemCardManager::GetManager();


	if (pManager->GetAsyncStatus().m_StatusCode == BUSY)
		return false;

	int r1 = sceMcFlush(m_FileDescriptor);

	if (r1 < 0)
		return false;


	pManager->RegisterAsyncFunction(0, 0, 0);

	return true;
}






MemCardStatus TPS2MemCardFile::Close() // NONMATCHING: needs MemCardStatus construction and copy in StdFilePS2MemCard.h
{
	int r1 = sceMcClose(m_FileDescriptor);

	if (r1 < 0)
		return Status(ERROR);

	int r2, r3;
	MemCardStatus s = _SyncWait(r2, r3, true);

	if (s.m_bStatus)
		m_bInitialized = false;

	return s;
}






bool TPS2MemCardFile::_Initialize(int FileDescriptor)
{
	m_bInitialized = true;
	m_FileDescriptor = FileDescriptor;

	return true;
}






int TPS2MemCardFile::Length() // NONMATCHING: bytes exact, the second seek result is tested one instruction late in the line table
{
	int position;

	if (!Seek(0, FROM_END, &position).m_bStatus)
		return -1;


	bool success = Seek(0, FROM_START, 0).m_bStatus;
	return success ? position : -1;


}






int TPS2MemCardFile::GetPosition()
{
	int position;

	const MemCardStatus& status = Seek(0, FROM_CURRENT, &position);
	return status.m_bStatus ? position : -1;


}
