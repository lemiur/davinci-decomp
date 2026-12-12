#include "StdFile.h"
#include <sifdev.h>
#include "StdString.h"

unsigned int StrLen(const char* text);
void MemCpy(void* dst, const void* src, unsigned int size);

static const unsigned int INITIAL_FILE_SIZE = 1024;

static inline int FileOpen(FILEHANDLE& fp, const char* path, unsigned int mode)
{
	switch (mode)
	{
	case FILE_CREATE:
		fp.handle = sceOpen(path, SCE_RDWR | SCE_CREAT | SCE_TRUNC, 0777);
		if (fp.handle < 0) return FILE_ERROR;
		return FILE_OK;
	case FILE_READ:
		fp.handle = sceOpen(path, SCE_RDONLY, 0444);
		if (fp.handle < 0) return FILE_NOT_FOUND;
		return FILE_OK;
	case FILE_WRITE:
		fp.handle = sceOpen(path, SCE_RDWR, 0777);
		if (fp.handle < 0) return FILE_ERROR;
		return FILE_OK;
	case FILE_APPEND:
		fp.handle = sceOpen(path, SCE_RDWR | SCE_APPEND, 0222);
		if (fp.handle < 0) return FILE_ERROR;
		return FILE_OK;
	}
	return FILE_ERROR;
}
static void FileClose(FILEHANDLE& fp)
{
	if (fp.handle < 0) return;
	sceClose(fp.handle);
	fp.handle = -1;
}
TFile::TFile()
{
	fp.handle = -1;
	read = false;
}

TFile::TFile(const TFileName& fileName)
{
	fp.handle = -1;
	name = fileName;
	read = false;
}

TFile::~TFile()
{
	if (fp.handle >= 0)
	{
		Close();
	}
}

const char* TFile::GetName()
{
	return name.GetFile();
}

TFileName TFile::GetFullFileName()
{
	return name;
}

const char* TFile::GetFilePath() const
{
	return name.GetFilePath();
}



bool TFile::Open(unsigned int nMode) { return Open(name, nMode); }


bool TFile::Open(const TFileName& tfnFileName, unsigned int nMode)
{
	const char* pszFileName = tfnFileName.GetFullFilePath();










	status = FileOpen(fp, pszFileName, nMode);

	return status == FILE_OK;
}

bool TFile::Close()
{
	FileClose(fp);

	return status == FILE_OK;
}

unsigned int TFile::Pos()
{
	return sceLseek(fp.handle, 0, SCE_SEEK_CUR);
}

unsigned int TFile::Eof()
{


	return sceLseek(fp.handle, 0, SCE_SEEK_CUR) < 0;
}






unsigned int TFile::SeekStart(int offset)
{
	return sceLseek(fp.handle, offset, SCE_SEEK_SET);
}





unsigned int TFile::SeekCur(int offset)
{
	return sceLseek(fp.handle, offset, SCE_SEEK_CUR);
}





unsigned int TFile::SeekEnd(int offset)
{
	return sceLseek(fp.handle, offset, SCE_SEEK_END);
}

unsigned int TFile::Length()
{
	unsigned int len, save;

	if (fp.handle >= 0)
	{
		save = Pos();
		len = sceLseek(fp.handle, 0, SCE_SEEK_END);
		SeekStart(save);
	}
	else
	{
		if (!Open(FILE_READ)) return 0;
		len = sceLseek(fp.handle, 0, SCE_SEEK_END);
		Close();
	}

	return len;
}

bool TFile::Read(void* pDst, unsigned int pLen)
{











	if (pLen != sceRead(fp.handle, pDst, pLen))
	{
		status = FILE_EOF;
	}

	return status == FILE_OK;
}

bool TFile::Write(const void* pData, unsigned int pLen)
{


	if (pLen != sceWrite(fp.handle, pData, pLen)) status = FILE_ERROR;




	return status == FILE_OK;
}



static unsigned int FileMin(unsigned int a, unsigned int b)
{
	return a < b ? a : b;
}

static unsigned int FileMax(unsigned int a, unsigned int b)
{
	return a > b ? a : b;
}



















TFileText::TFileText(const TFileName& fileName)
	: TFile(fileName)
{
}

TFileText::~TFileText()
{
}

bool TFileText::Open(const TFileName& tfnFileName, unsigned int nMode)
{

	const char* pszFileName = tfnFileName.GetFullFilePath();




	status = FileOpen(fp, pszFileName, nMode);

	return status == FILE_OK;
}















































bool TFileText::Write(const char* pData) // NONMATCHING: CRLF literal relocation and scheduling differ
{


	unsigned int len = StrLen(pData);

	if (len != sceWrite(fp.handle, pData, len)) status = FILE_ERROR;
	else if (sceWrite(fp.handle, "\r\n", 2) != 1) status = FILE_ERROR; // QUIRK: expects one byte for CRLF.









	return status == FILE_OK;
}

bool TFileText::WriteExact(const char* pData)
{





	unsigned int len = StrLen(pData);
	if (len != sceWrite(fp.handle, pData, len)) status = FILE_ERROR;

	return status == FILE_OK;
}

bool TFileText::Write(const TString& data) // NONMATCHING: needs TString::Length in StdString.h
{






	unsigned int len = StrLen(data.pData);

	if (len != sceWrite(fp.handle, data.pData, len)) status = FILE_ERROR;
	else if (sceWrite(fp.handle, "\r\n", 2) != 1) status = FILE_ERROR; // QUIRK: expects one byte for CRLF.




	return status == FILE_OK;
}

TFileText& TFileText::operator<<(const char* pData)
{

	sceWrite(fp.handle, pData, StrLen(pData));
	return *this;
}

TFileText& TFileText::operator<<(const TString& data) // NONMATCHING: needs TString::Length in StdString.h
{

	sceWrite(fp.handle, data.pData, StrLen(data.pData));
	return *this;
}



TFileMemory::TFileMemory()
{
	m_pData = 0;
	m_nSize = 0;
	m_nPos = 0;
	m_nEnd = 0;
}

TFileMemory::~TFileMemory()
{
	if (m_pData)
		Close();

	delete[] m_pData;
}

const char* TFileMemory::GetName()
{
	return m_name.GetFile();
}

TFileName TFileMemory::GetFullFileName()
{
	return m_name;
}

bool TFileMemory::Open(const TFileName&, unsigned int nMode) // NONMATCHING: Open(nMode) remains out of line
{

	return Open(nMode);
}

bool TFileMemory::Open(unsigned int nMode)
{
	Close();

	if (nMode == FILE_CREATE || nMode == FILE_WRITE)
	{
		delete[] m_pData;
		m_pData = new unsigned char[INITIAL_FILE_SIZE];
		m_nSize = INITIAL_FILE_SIZE;
		m_nPos = 0;
		m_nEnd = 0;
	}
	else if (nMode == FILE_READ)
	{
		if (!m_nSize)
			return false;
		m_nPos = 0;
	}

	return status == FILE_OK;
}

bool TFileMemory::Open(unsigned char* pData, unsigned int nSize)
{
	Close();

	if (m_nSize < nSize)
	{
		delete[] m_pData;
		m_pData = new unsigned char[nSize];
		m_nSize = nSize;
	}

	if (pData)
	{
		MemCpy(m_pData, pData, nSize);
	}

	m_nSize = nSize;
	m_nPos = 0;
	m_nEnd = nSize;

	return status == FILE_OK;
}

bool TFileMemory::Create(unsigned int nInitSize, bool bForceToSize)
{
	Close();

	if (nInitSize > m_nSize || bForceToSize)
	{
		delete[] m_pData;
		m_pData = new unsigned char[nInitSize];
		m_nSize = nInitSize;
	}

	m_nPos = 0;
	m_nEnd = 0;

	return status == FILE_OK;
}

bool TFileMemory::Close()
{
	status = FILE_OK;
	m_nPos = 0;
	return status == FILE_OK;
}





unsigned int TFileMemory::Pos() { return m_nPos; }


unsigned int TFileMemory::Eof()
{
	return m_nPos == m_nEnd;
}


unsigned int TFileMemory::SeekStart(int offset)
{
	m_nPos = offset;
	return m_nPos;
}


unsigned int TFileMemory::SeekCur(int offset)
{
	m_nPos = FileMin(m_nEnd, m_nPos + offset);
	return m_nPos;
}


unsigned int TFileMemory::SeekEnd(int offset)
{
	m_nPos = m_nEnd - offset;
	return m_nPos;
}

bool TFileMemory::Write(const void* pData, unsigned int pLen)
{


	status = FILE_OK;

	if (m_nPos + pLen >= m_nSize)
	{
		unsigned int nNewSize = m_nSize;
		do
		{
			nNewSize = nNewSize == 0 ? INITIAL_FILE_SIZE : nNewSize * 2;
		} while (m_nPos + pLen > nNewSize);


		unsigned char* pNewData = new unsigned char[nNewSize];

		if (pNewData)
		{
			MemCpy(pNewData, m_pData, m_nEnd);
			delete[] m_pData;

			m_pData = pNewData;
			m_nSize = nNewSize;
		}
		else
		{
			status = FILE_ERROR;
		}
	}

	if (status == FILE_OK)
	{
		MemCpy(m_pData + m_nPos, pData, pLen);
		m_nPos += pLen;
		m_nEnd = FileMax(m_nPos, m_nEnd);
	}

	return status == FILE_OK;
}

bool TFileMemory::Read(void* pDst, unsigned int pLen)
{
	if (!pLen)
		return true;



	pLen = FileMin(m_nPos + pLen, m_nEnd) - m_nPos;
	MemCpy(pDst, m_pData + m_nPos, pLen);
	m_nPos += pLen;

	if (m_nPos == m_nEnd)
	{
		status = FILE_EOF;
	}
	else
	{
		status = FILE_OK;
	}

	return true;



}












































































































































































































































































































































































































































































































































































int StrCmp(const char*, const char*);
int StrNCmp(const char*, const char*, unsigned int);
TArchive& operator<<(TArchive& archive, TString& str);

static const unsigned int RAW_TAG_VERSION = 0x2004b;
static const int MAX_TAG_LENGTH = 128;


































struct TArchiveMark
{
	TArchiveMark(unsigned int offset = 0) : m_mark(0xbeef), m_offset(offset) {}

	unsigned int m_mark;
	unsigned int m_offset;
};

static void ReadInt(TFileInterface* file, int& v)
{
	unsigned int data;
	file->Read(&data, sizeof(data));
	v = data;
}

static void WriteInt(TFileInterface* file, int v)
{
	unsigned int data = v;
	file->Write(&data, sizeof(data));
}




























TArchiveReadFile::TArchiveReadFile(TFileInterface& _file, bool bReset)
{
	file = &_file;

	if (bReset)
	{
		file->SeekStart(0);
	}
}
TArchiveReadFile::~TArchiveReadFile() // NONMATCHING: needs TArray<int> destruction in StdDynArray.h
{
	if (aPosList.Length())
	{
		SizePop();
	}
}


const char* TArchiveReadFile::GetName() { return file->GetFilePath(); }




bool TArchiveReadFile::IsReading() { return true; }

TArchive& TArchiveReadFile::operator<<(bool& v)
{
	unsigned int data;
	file->Read(&data, sizeof(data));


	v = data != 0;
	return *this;
}
TArchive& TArchiveReadFile::operator<<(int& v)
{
	ReadInt(file, v);

	return *this;
}
TArchive& TArchiveReadFile::operator<<(unsigned int& v)
{
	file->Read(&v, sizeof(v));

	return *this;
}
TArchive& TArchiveReadFile::operator<<(char& v)
{
	file->Read(&v, sizeof(v));
	return *this;
}
TArchive& TArchiveReadFile::operator<<(unsigned char& v)
{
	file->Read(&v, sizeof(v));
	return *this;
}
TArchive& TArchiveReadFile::operator<<(short& v)
{
	file->Read(&v, sizeof(v));

	return *this;
}
TArchive& TArchiveReadFile::operator<<(unsigned short& v)
{
	file->Read(&v, sizeof(v));

	return *this;
}
TArchive& TArchiveReadFile::operator<<(float& v)
{
	file->Read(&v, sizeof(v));

	return *this;
}
TArchive& TArchiveReadFile::operator<<(double& v)
{
	file->Read(&v, sizeof(v));

	return *this;
}
TArchive& TArchiveReadFile::operator<<(char*& v)
{
	file->Read(v, StrLen(v));
	return *this;
}


void TArchiveReadFile::Serialize(void* pBuffer, int len) { file->Read(pBuffer, len); }

bool TArchiveReadFile::Tag(const char* value) // NONMATCHING: needs TString constructors and destructor in StdString.h
{
	bool bReturn = false;
	unsigned int nPos = Pos();

	if (!file->Eof())
	{
		if (version != -1 && version >= RAW_TAG_VERSION)
		{
			int nLen = StrLen(value);

			if (nLen > MAX_TAG_LENGTH)
			{
				nLen = MAX_TAG_LENGTH;
			}

			char szTag[MAX_TAG_LENGTH];

			file->Read(szTag, nLen);

			if (!StrNCmp(value, szTag, nLen))
			{

				bReturn = true;
			}
			else
				file->SeekStart(nPos);

		}
		else
		{
			TString str = { 0 };

			*this << str;

			if (!StrCmp(value, str.pData))
			{
				bReturn = true;
			}



		}
	}


	return bReturn;
}


void TArchiveReadFile::LabelBegin(const char*) {}


void TArchiveReadFile::LabelEnd() {}


void TArchiveReadFile::Flush() {}


unsigned int TArchiveReadFile::Pos() { return file->Pos(); }

bool TArchiveReadFile::SeekPosition(int offset)
{


	return !file->SeekStart(offset);
}


int TArchiveReadFile::SizePush()
{
	unsigned int nPos = file->Pos();
	unsigned int nSize = 0;

	*this << nSize;
	aPosList.Add(nPos + nSize);

	return nPos + nSize;
}

int TArchiveReadFile::SizePop() // NONMATCHING: needs TArrayImpl::Remove in StdDynArray.hpp
{


	int nLast = aPosList.Length() - 1;
	int current = file->Pos();
	int shouldBe = aPosList[nLast];

	if (current != shouldBe)
		file->SeekStart(shouldBe);
	--aPosList.nItem;

	return current - shouldBe;
}





TArchiveWriteFile::TArchiveWriteFile(TFileInterface& _file, bool bReset)
{
	file = &_file;

	if (bReset)
	{
		file->SeekStart(0);
	}
}
TArchiveWriteFile::~TArchiveWriteFile() // NONMATCHING: needs TArray<int> destruction in StdDynArray.h
{
	if (aPosList.Length())
	{
		SizePop();
	}
}


const char* TArchiveWriteFile::GetName() { return file->GetName(); }





bool TArchiveWriteFile::IsReading() { return false; }
TArchive& TArchiveWriteFile::operator<<(bool& v)
{

	unsigned int data = v;
	file->Write(&data, sizeof(data));
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(int& v) // NONMATCHING: signed value copy scheduled after file load
{
	WriteInt(file, v);
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(unsigned int& v)
{
	file->Write(&v, sizeof(v));
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(char& v)
{
	file->Write(&v, sizeof(v));
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(unsigned char& v)
{
	file->Write(&v, sizeof(v));
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(short& v)
{
	file->Write(&v, sizeof(v));
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(unsigned short& v)
{
	file->Write(&v, sizeof(v));
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(float& v)
{
	file->Write(&v, sizeof(v));
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(double& v)
{
	file->Write(&v, sizeof(v));
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(char*& v)
{
	file->Write(v, StrLen(v));
	return *this;
}
TArchive& TArchiveWriteFile::operator<<(const char* v)
{
	file->Write(v, StrLen(v));
	return *this;
}


void TArchiveWriteFile::Serialize(void* pBuffer, int len) { file->Write(pBuffer, len); }

bool TArchiveWriteFile::Tag(const char* value) // NONMATCHING: needs TString constructors and destructor in StdString.h
{
	if (version != -1 && version >= RAW_TAG_VERSION)
	{
		int nLen = StrLen(value);

		if (nLen > MAX_TAG_LENGTH)
		{
			nLen = MAX_TAG_LENGTH;
		}

		file->Write(value, nLen);
	}
	else
	{
		TString str = { const_cast<char*>(value) };
		*this << str;
	}
	return true;
}


void TArchiveWriteFile::LabelBegin(const char*) {}


void TArchiveWriteFile::LabelEnd() {}


void TArchiveWriteFile::Flush() {}


unsigned int TArchiveWriteFile::Pos() { return file->Pos(); }

bool TArchiveWriteFile::SeekPosition(int offset)
{


	return !file->SeekStart(offset);
}

int TArchiveWriteFile::SizePush() // NONMATCHING: position stack Add and temporary write differ
{
	int nPos = file->Pos();

	aPosList.Add(nPos);

	unsigned int nTemp = 0;

	*this << nTemp;

	return nPos;
}

int TArchiveWriteFile::SizePop() // NONMATCHING: needs TArrayImpl::Remove in StdDynArray.hpp
{


	int nLast = aPosList.Length() - 1;
	unsigned int nNewPos = file->Pos();
	unsigned int nOldPos = aPosList[nLast];

	file->SeekStart(nOldPos);

	unsigned int nPos = nNewPos - nOldPos;

	*this << nPos;

	file->SeekStart(nNewPos);
	--aPosList.nItem;

	return nNewPos - nOldPos - sizeof(nPos);
}











void TArchiveReadFile::MarkSkip(bool ignore)
{

	TArchiveMark mark;
	file->Read(&mark, sizeof(mark));

	if (!ignore)
		file->SeekStart(mark.m_offset);
}

void TArchiveWriteFile::MarkPushLocation()
{
	int currentFilePos = file->Pos();
	TArchiveMark mark;
	file->Write(&mark, sizeof(mark));
	m_markStack.Add(currentFilePos);
}

void TArchiveWriteFile::MarkPopLocation() // NONMATCHING: needs TArrayImpl::Pop in StdDynArray.hpp
{

	int nPos = m_markStack[--m_markStack.nItem];
	unsigned int currentFilePos = file->Pos();





	TArchiveMark mark(currentFilePos);

	file->SeekStart(nPos);
	file->Write(&mark, sizeof(mark));
	file->SeekStart(currentFilePos);
}
