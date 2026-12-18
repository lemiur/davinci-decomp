#ifndef PS2_DMAMANAGER_H
#define PS2_DMAMANAGER_H
#include "ps2_vu0.h"

// Pending transfer to the SDK stand-in libdma.h. DWARF records a 16-byte tag.
class _sceDmaTag
{
public:
	unsigned short qwc;
	unsigned char mark;
	unsigned char id;
	_sceDmaTag* next;
	unsigned int p[2];
};

class DmaRefClass
{
public:
	unsigned short qwc;
	unsigned short cmd;
	unsigned int addr;
	unsigned int vifInst0;
	unsigned int vifInst1;
};

// Register names inferred from the VIF1 and GS memory maps.
#define VIF1_MARK (*(volatile unsigned int*)0x10003c30) // volatile: VIF1 writes MARK
#define GS_SIGLBLID (*(volatile unsigned long*)0x12001080) // volatile: GS writes LABEL
enum { DMA_CNT_TAG = 0x1000, DMA_NEXT_TAG = 0x2000, DMA_END_TAG = 0x7000 };
enum { VIF_MARK = 0x07000000, GS_LABEL = 0x62 };

class TDMAStreamBucket
{
public:
	qwd128* m_dmaPMemoryBuffer;
	qwd128* m_dmaPCurBuffer;
	unsigned int m_bucketSize;
	int m_label;
	TDMAStreamBucket* m_Next;

	void Reset()
	{
		m_dmaPCurBuffer = m_dmaPMemoryBuffer;
		m_label = -1;
	}
};

class TDMAManager
{
public:
	unsigned int m_labelID;
	qwd128* m_dmaMemoryBuffer;
	TDMAStreamBucket* m_dmaBucketBuffer;
	TDMAStreamBucket* m_dmaBucketSend;
	TDMAStreamBucket* m_dmaBucketEditing;
	TDMAStreamBucket* m_dmaCurrentBucket;
	unsigned int m_sizeMemory;
	unsigned int m_numBuckets;

	virtual void RestoreStream() = 0;
	virtual void CopyMemFromScratchPad() = 0;
	virtual void ClearLabel() = 0;
	virtual unsigned int GetLabel() = 0;
	virtual unsigned int InsertLabel() = 0;
	virtual void CloseStream() = 0;
	virtual char* GetDescription() = 0;
	virtual void Submit(unsigned int dmaAddress) = 0;

	TDMAManager();
	void Init(unsigned int numBucket, unsigned int bucketSize, void* memPointer);
	void Swap();
	void LinkBucket(unsigned int);
	void CheckBuffer(unsigned int count)
	{
		int used = m_dmaCurrentBucket->m_dmaPCurBuffer - m_dmaCurrentBucket->m_dmaPMemoryBuffer;
		if (used + count + 32 > m_dmaCurrentBucket->m_bucketSize)
			LinkBucket(count);
	}
	static void DisablePath3();
};

class TVIFDMAStream : public TDMAManager
{
public:
	static unsigned int s_lastLabel;
	static bool s_restoreVif;
	virtual inline void RestoreStream();
	virtual inline void CopyMemFromScratchPad();
	virtual inline void ClearLabel();
	virtual inline unsigned int GetLabel();
	virtual inline unsigned int InsertLabel();
	virtual void CloseStream();
	virtual inline char* GetDescription();
	virtual void Submit(unsigned int dmaAddress);
};

class TGIFDMAStream : public TDMAManager
{
public:
	qwd128 s_labelGifTag;
	qwd128 s_labelCntTag;

	virtual inline void RestoreStream();
	virtual inline void CopyMemFromScratchPad();
	virtual inline void ClearLabel();
	virtual inline unsigned int GetLabel();
	virtual inline unsigned int InsertLabel();
	virtual void CloseStream();
	virtual inline char* GetDescription();
	virtual void Submit(unsigned int dmaAddress);
};

extern TVIFDMAStream* gVifStream;
extern TGIFDMAStream* gGifStream;



















































































































































































































inline void TVIFDMAStream::ClearLabel()
{
	VIF1_MARK = 0;
	m_labelID = 1;
}

inline unsigned int TVIFDMAStream::GetLabel()
{
	return VIF1_MARK;
}

inline void TVIFDMAStream::RestoreStream()
{
	if (s_restoreVif)
	{
		TDMAStreamBucket* pBucket = m_dmaBucketBuffer;

		for (unsigned int i = 0; i < m_numBuckets; i++)
		{
			if (i != m_numBuckets - 1)
			{
				pBucket[i].m_Next = &pBucket[i + 1];
			}
			else
			{
				pBucket[i].m_Next = pBucket;
			}
		}

		s_restoreVif = false;
	}
}


inline unsigned int TVIFDMAStream::InsertLabel()
{
	DmaRefClass* ptr = (DmaRefClass*)m_dmaCurrentBucket->m_dmaPCurBuffer;
	unsigned int id = m_labelID++;

	ptr->qwc = 0;
	ptr->cmd = DMA_CNT_TAG;
	ptr->addr = 0;
	ptr->vifInst0 = VIF_MARK | id;
	ptr->vifInst1 = 0;

	m_dmaCurrentBucket->m_dmaPCurBuffer++;

	return id;
}

inline char* TVIFDMAStream::GetDescription()
{
	return "Vif Stream";
}

















inline void TVIFDMAStream::CopyMemFromScratchPad() {}
















































inline void TGIFDMAStream::ClearLabel()
{
	GS_SIGLBLID = 0;
	m_labelID = 1;
}

inline unsigned int TGIFDMAStream::GetLabel()
{
	return GS_SIGLBLID >> 32;
}



inline void TGIFDMAStream::RestoreStream() {}


inline unsigned int TGIFDMAStream::InsertLabel()
{
	qwd128* dmaTagPtr = m_dmaCurrentBucket->m_dmaPCurBuffer;
	unsigned int id = m_labelID++;

	qwd128* gifData = m_dmaCurrentBucket->m_dmaPCurBuffer + 1;

	dmaTagPtr->ul128 = s_labelCntTag.ul128;
	gifData->ul128 = s_labelGifTag.ul128;

	// Update every bit of the GS label.
	gifData[1].ul64[0] = 0xffffffff00000000UL | id;
	gifData[1].ul64[1] = GS_LABEL;

	m_dmaCurrentBucket->m_dmaPCurBuffer += 3;

	return id;
}
inline char* TGIFDMAStream::GetDescription()
{
	return "Gif Stream";
}

inline void TGIFDMAStream::CopyMemFromScratchPad() {}

#endif
