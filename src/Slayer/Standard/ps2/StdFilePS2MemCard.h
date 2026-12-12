#ifndef STDFILEPS2MEMCARD_H
#define STDFILEPS2MEMCARD_H

#include "StdFile.h"

struct MemCardStatus
{
	enum StatusCode {};
	bool m_bStatus;
	StatusCode m_StatusCode;
};

class TMemCardFile
{
public:
	enum SeekMode {};
	virtual int Read(const unsigned char* Buf, unsigned int NumBytes, MemCardStatus* pStatus) = 0;
	virtual bool ReadAsync(const unsigned char* Buf, unsigned int NumBytes, unsigned int* pNumRead) = 0;
	virtual int Write(const unsigned char* Buf, unsigned int NumBytes, MemCardStatus* pStatus) = 0;
	virtual bool WriteAsync(const unsigned char* Buf, unsigned int NumBytes, unsigned int* pNumWritten) = 0;
	virtual MemCardStatus Seek(int Offset, TMemCardFile::SeekMode Mode, int* pos) = 0;
	virtual bool SeekAsync(int Offset, TMemCardFile::SeekMode Mode) = 0;
	virtual MemCardStatus Flush() = 0;
	virtual bool FlushAsync() = 0;
	virtual MemCardStatus Close() = 0;
	virtual bool IsInitialized() = 0;
	virtual int GetPosition() = 0;
	virtual int Length() = 0;
};

class TMemCard
{
public:
	struct DirEntryItem;
	virtual int GetBlockSize(MemCardStatus* pStatus) = 0;
	virtual MemCardStatus Format() = 0;
	virtual bool FormatAsync() = 0;
	virtual MemCardStatus Unformat() = 0;
	virtual bool UnformatAsync() = 0;
	virtual unsigned int GetCardId() = 0;
	virtual void SetCardId(int id) = 0;
	virtual int GetDirectoryList(TArray<TString>& entries, MemCardStatus* pStatus) = 0;
	virtual int GetFileList(const char* Name, TMemCard::DirEntryItem* entries, unsigned int MaxEntries, MemCardStatus* pStatus) = 0;
	virtual bool GetFileListAsync(const char* Name, TMemCard::DirEntryItem* Entries, unsigned int MaxEntries, unsigned int* pNumFound) = 0;
	virtual bool SetFileDateTime(const char* filename, bool setModified) = 0;
	virtual MemCardStatus CreateFile(const char* FileName, unsigned int Attr) = 0;
	virtual bool CreateFileAsync(const char* FileName, unsigned int Attr) = 0;
	virtual MemCardStatus DeleteFile(const char* FileName) = 0;
	virtual bool DeleteFileAsync(const char* FileName) = 0;
	virtual TMemCardFile* OpenFile(const char* FileName) = 0;
	virtual bool OpenFileAsync(const char* FileName, TMemCardFile** ppFile) = 0;
	virtual MemCardStatus CopyFile(const char* SourceName, const char* DestName) = 0;
	virtual bool CopyFileAsync(const char* SourceName, const char* DestName) = 0;
	virtual MemCardStatus RenameFile(const char* OldName, const char* NewName) = 0;
	virtual bool RenameFileAsync(const char* OldName, const char* NewName) = 0;
	virtual MemCardStatus GetCurrentDirectory(char* CurrentDirectory, int) = 0;
	virtual MemCardStatus CreateDirectory(const char* DirName, int) = 0;
	virtual bool CreateDirectoryAsync(const char* DirName, int) = 0;
	virtual MemCardStatus DeleteDirectory(const char* DirName) = 0;
	virtual bool DeleteDirectoryAsync(const char* DirName) = 0;
	virtual MemCardStatus IsValidDirectory(const char* DirName) = 0;
	virtual MemCardStatus ChangeDirectory(const char* DirName) = 0;
	virtual bool ChangeDirectoryAsync(const char* DirName) = 0;
	virtual MemCardStatus RenameDirectory(const char* OldName, const char* NewName) = 0;
	virtual bool RenameDirectoryAsync(const char* OldName, const char* NewName) = 0;
	virtual bool GetValid() = 0;
};

class TFilePS2MemCard : public TFile
{
public:
	virtual ~TFilePS2MemCard();
	virtual const char* GetName();
	virtual bool Open(const TFileName& tfnFileName, unsigned int nMode);
	virtual bool Close();
	virtual unsigned int Pos();
	virtual unsigned int Eof();
	virtual unsigned int SeekStart(int offset);
	virtual unsigned int SeekCur(int offset);
	virtual unsigned int SeekEnd(int);
	virtual unsigned int Length();
	virtual bool Read(void* pDst, unsigned int pLen);
	virtual const char* GetFilePath() const;
	virtual bool Write(const void* pData, unsigned int pLen);
	virtual bool Open(unsigned int nMode);
	virtual bool WriteAsync(const void* pData, unsigned int pLen);
	TMemCard* m_pMemCard;
	TMemCardFile* m_pFile;
	unsigned int m_accessMode;
	unsigned int m_fileSize;
	bool m_dataLoaded;
	unsigned int m_blockBegin;
	unsigned int m_blockOffset;
	int m_blockAvailableBytes;
	unsigned char* m_pBuffer;
	void LoadBlock();
	void FlushBlock();
	TFilePS2MemCard(bool readFile, const TFileName& fileName);
};

#endif
