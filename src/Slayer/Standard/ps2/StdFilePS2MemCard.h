#ifndef STDFILEPS2MEMCARD_H
#define STDFILEPS2MEMCARD_H

#include "StdFile.h"
#include "MemoryCard.h"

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
