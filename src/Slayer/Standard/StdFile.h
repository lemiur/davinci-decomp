#ifndef STDFILE_H
#define STDFILE_H

#include "StdArchive.h"
#include "StdIDString.h"

#include "StdFileName.h"
#include "StdDynArray.h"

class TTimerManager;

enum FileMode { FILE_CREATE, FILE_READ, FILE_WRITE, FILE_APPEND };
enum FileStatus { FILE_EOF = -2, FILE_ERROR, FILE_OK, FILE_NOT_FOUND };

struct TPS2PakFileEntryInfo
{
	unsigned int size;
	unsigned int offset;
	int lsn;
	TIDString name;
	unsigned char pakFileNum;

	TPS2PakFileEntryInfo() {}
	explicit TPS2PakFileEntryInfo(const TIDString& id) : name(id) {}
	TPS2PakFileEntryInfo(unsigned int size, unsigned int offset, int lsn, const TIDString& id, unsigned char pakFileNum)
		: size(size), offset(offset), lsn(lsn), name(id), pakFileNum(pakFileNum) {}

	bool operator<(const TPS2PakFileEntryInfo& other) const { return name.m_CRC < other.name.m_CRC; }
};

class FILEHANDLE
{
public:
	int handle;
	TPS2PakFileEntryInfo m_fileInfo;
};

















































































































































































































































































































































































































































class TFileInterface
{
public:
	TFileInterface() : status(FILE_OK) {}
	virtual ~TFileInterface() {}
	virtual const char* GetName() = 0;
	virtual TFileName GetFullFileName() = 0;
	virtual bool Open(const TFileName& tfnFileName, unsigned int nMode) = 0;
	virtual bool Close() = 0;
	virtual unsigned int Pos() = 0;
	virtual unsigned int Eof() = 0;
	virtual unsigned int SeekStart(int offset) = 0;
	virtual unsigned int SeekCur(int offset) = 0;
	virtual unsigned int SeekEnd(int offset) = 0;
	virtual unsigned int Length() = 0;
	virtual bool Read(void* pDst, unsigned int pLen) = 0;

















	virtual unsigned char Tag(const char* pTag);















	virtual const char* GetFilePath() const { return ""; }
	virtual bool Write(const void* pData, unsigned int pLen) = 0;








	void WriteShort(unsigned short value)
	{
		Write(&value, sizeof(value));
	}


	void WriteByte(unsigned char value)
	{
		Write(&value, sizeof(value));
	}



	virtual bool Tag(const char* pTag, unsigned char version)
	{
		Write(pTag, 4);
		WriteByte(version);

		return true;
	}

	int status;
	static bool PreSeek_Status(int, bool);
	static int PreSeek_Initiate(const TString&);
};














class TFile : public TFileInterface
{
public:
	virtual ~TFile();
	virtual const char* GetName();
	virtual TFileName GetFullFileName();
	virtual bool Open(const TFileName& tfnFileName, unsigned int nMode);
	virtual bool Close();
	virtual unsigned int Pos();
	virtual unsigned int Eof();
	virtual unsigned int SeekStart(int offset);
	virtual unsigned int SeekCur(int offset);
	virtual unsigned int SeekEnd(int offset);
	virtual unsigned int Length();
	virtual bool Read(void* pDst, unsigned int pLen);
	virtual const char* GetFilePath() const;
	virtual bool Write(const void* pData, unsigned int pLen);
	virtual bool Open(unsigned int nMode);
	virtual bool WriteAsync(const void*, unsigned int) { return true; }
	FILEHANDLE fp;
	TFileName name;
	bool read;
	TFile(const TFileName& fileName);
	TFile();
};


class TFileText : public TFile
{
public:
	virtual ~TFileText();
	virtual bool Open(const TFileName& tfnFileName, unsigned int nMode);
	virtual bool Write(const char* pData);
	virtual bool WriteExact(const char* pData);
	virtual bool Write(const TString& data);
	virtual TFileText& operator<<(const char* pData);
	virtual TFileText& operator<<(const TString& data);
	TFileText(const TFileName& fileName);
};













class TFileMemory : public TFileInterface
{
public:
	virtual ~TFileMemory();
	virtual const char* GetName();
	virtual TFileName GetFullFileName();
	virtual bool Open(const TFileName&, unsigned int nMode);
	virtual bool Close();
	virtual unsigned int Pos();
	virtual unsigned int Eof();
	virtual unsigned int SeekStart(int offset);
	virtual unsigned int SeekCur(int offset);
	virtual unsigned int SeekEnd(int offset);

	virtual unsigned int Length() { return m_nEnd; }
	virtual bool Read(void* pDst, unsigned int pLen);
	virtual bool Write(const void* pData, unsigned int pLen);
	virtual bool Open(unsigned char* pData, unsigned int nSize);
	virtual bool Create(unsigned int nInitSize, bool bForceToSize);
	virtual unsigned char* GetData() { return m_pData; }
	virtual unsigned int GetSize() { return m_nEnd; }



	virtual void SetName(const TFileName& _name) { m_name = _name; }
	unsigned char* m_pData;
	unsigned int m_nPos;
	unsigned int m_nEnd;
	unsigned int m_nSize;
	TFileName m_name;
	bool Open(unsigned int nMode);
	TFileMemory();
};











class TFileRead : public TFile
{
public:
	TFileRead() { read = true; }
	TFileRead(const TFileName& fileName) : TFile(fileName) { read = true; }

	virtual bool Open() { return TFile::Open(FILE_READ); }
	virtual bool Open(const TFileName& pszFileName) { return TFile::Open(pszFileName, FILE_READ); }
};









































































class TFileReadStream : public TFileRead
{
public:
	virtual ~TFileReadStream();
	virtual bool Open(const TFileName& tfnFileName, unsigned int);
	virtual bool Close();
	virtual unsigned int Pos();
	virtual unsigned int Eof();
	virtual unsigned int SeekStart(int offset);
	virtual unsigned int SeekCur(int offset);
	virtual unsigned int SeekEnd(int);
	virtual unsigned int Length();
	virtual bool Read(void* pDst, unsigned int pMaxLen);
	virtual const char* GetFilePath() const { return m_path; }
	virtual bool Open();
	char m_path[256];
	void (*m_callback)(unsigned int, unsigned int, TFileReadStream*);
	TTimerManager* m_pTimer;
	TPS2PakFileEntryInfo m_pakEntryInfo;
	unsigned char* m_pDataBuf;
	unsigned int m_Flags;
	unsigned int m_ulNextFileOffset;
	int m_Index;
	unsigned char* m_pHalfBuffer[2];
	int m_availableNext;
	unsigned int m_blockSize;
	unsigned int m_fileSize;
	bool m_dataLoaded;
	bool m_bOpen;
	unsigned int m_fileBeginBlock;
	unsigned int m_fileBlockOffset;
	int m_availableBytes;
	unsigned char* m_pData;
	unsigned int m_ulCurrentFileOffset;
	void* m_NewHandle;
	static bool s_UseMultiStreamFileIO;
	static void SetMultiStreamFileIOSystem(bool useMultiStreamFileIO);
	bool LoadBlock();
	TFileReadStream(const TFileName& fileName, int blockSize);
	TFileReadStream(TTimerManager* pTimer, bool dynamicAlloc);
};














































class TFileWrite : public TFile
{
public:
	TFileWrite(const TFileName& fileName) : TFile(fileName) { read = false; }


	virtual bool Open() { return TFile::Open(FILE_WRITE); }
	virtual bool Create() { return TFile::Open(FILE_CREATE); }
};











class TFileWriteText : public TFileText
{
public:
	TFileWriteText(const TFileName& fileName) : TFileText(fileName) { read = false; }

	virtual bool Open() { return TFile::Open(FILE_WRITE); } // NONMATCHING: missing profiling caller in StdTimer.cpp
	virtual bool Create() { return TFile::Open(FILE_CREATE); } // NONMATCHING: missing profiling caller in StdTimer.cpp
};












































class TArchiveReadFile : public TArchive
{
public:
	virtual ~TArchiveReadFile();
	virtual bool IsReading();
	virtual TArchive& operator<<(bool& v);
	virtual TArchive& operator<<(int& v);
	virtual TArchive& operator<<(unsigned int& v);
	virtual TArchive& operator<<(char& v);
	virtual TArchive& operator<<(unsigned char& v);
	virtual TArchive& operator<<(short& v);
	virtual TArchive& operator<<(unsigned short& v);
	virtual TArchive& operator<<(float& v);
	virtual TArchive& operator<<(double& v);
	virtual TArchive& operator<<(char*& v);
	virtual void Serialize(void* pBuffer, int len);
	virtual bool Tag(const char* value);
	virtual void LabelBegin(const char*);
	virtual void LabelEnd();
	virtual void Flush();
	virtual unsigned int Pos();

	virtual unsigned int Length() { return file->Length(); }
	virtual bool SeekPosition(int offset);
	virtual const char* GetName();
	virtual int SizePush();


	virtual int SizePop();
	virtual void MarkPushLocation() {}
	virtual void MarkPopLocation() {}
	virtual void MarkSkip(bool ignore);
	TFileInterface* file;
	TArray<int> aPosList;
	TArchiveReadFile(TFileInterface& _file, bool bReset);
};







class TArchiveWriteFile : public TArchive
{
public:
	virtual ~TArchiveWriteFile();
	virtual bool IsReading();
	virtual TArchive& operator<<(bool& v);
	virtual TArchive& operator<<(int& v);
	virtual TArchive& operator<<(unsigned int& v);
	virtual TArchive& operator<<(char& v);
	virtual TArchive& operator<<(unsigned char& v);
	virtual TArchive& operator<<(short& v);
	virtual TArchive& operator<<(unsigned short& v);
	virtual TArchive& operator<<(float& v);
	virtual TArchive& operator<<(double& v);
	virtual TArchive& operator<<(char*& v);
	virtual void Serialize(void* pBuffer, int len);
	virtual bool Tag(const char* value);
	virtual void LabelBegin(const char*);
	virtual void LabelEnd();
	virtual void Flush();
	virtual unsigned int Pos();

	virtual unsigned int Length() { return file->Length(); }
	virtual bool SeekPosition(int offset);
	virtual const char* GetName();
	virtual int SizePush();
	virtual int SizePop();
	virtual void MarkPushLocation();










	virtual void MarkPopLocation();
	virtual void MarkSkip(bool) {}
	virtual TArchive& operator<<(const char* v);
	TFileInterface* file;
	TArray<int> aPosList;
	TArray<int> m_markStack;
	TArchiveWriteFile(TFileInterface& _file, bool bReset);
};






#endif
