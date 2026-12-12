#include "ps2_dmamanager.h"
#include <kernel.h>
#include <sifdev.h>

TVIFDMAStream* gVifStream;
TGIFDMAStream* gGifStream;
unsigned int TVIFDMAStream::s_lastLabel;
bool TVIFDMAStream::s_restoreVif;

enum { DMA_ADDRESS_MASK = 0x0fffffff, UNCACHED_ACCELERATED = 0x30000000 };
enum { VIF_MSKPATH3 = 0x06000000, VIF_FLUSHA = 0x13000000 };
static unsigned int s_disablePath3[4] __attribute__((aligned(16))) =
{
	VIF_MSKPATH3 | 0x8000, 0, 0, 0
};

// volatile: DMAC and VIF1 memory-mapped registers
#define DMA_REGISTER(address) (*(volatile unsigned int*)(address)) // volatile: hardware register
#define D_STAT DMA_REGISTER(0x1000e010)
#define D1_CHCR DMA_REGISTER(0x10009000)
#define D1_QWC DMA_REGISTER(0x10009020)
#define D1_TADR DMA_REGISTER(0x10009030)
#define D2_CHCR DMA_REGISTER(0x1000a000)
#define D2_QWC DMA_REGISTER(0x1000a020)
#define D2_TADR DMA_REGISTER(0x1000a030)
#define VIF1_FBRST DMA_REGISTER(0x10003c20)
enum { DMA_SEND_CHAIN = 0x105, DMA_TTE = 0x40 };

inline void SyncDma()
{
	asm { sync }
}


TDMAManager::TDMAManager()
{
	m_labelID = 1;
	m_dmaBucketSend = 0;
	m_dmaBucketEditing = 0;
	m_dmaCurrentBucket = 0;
	m_dmaMemoryBuffer = 0;
	m_dmaBucketBuffer = 0;






}























void TDMAManager::Init(unsigned int numBucket, unsigned int bucketSize, void* memPointer)
{
	unsigned int buckeQwordSize;
	TDMAStreamBucket* pBucket;
	qwd128* pMemory;
	unsigned int i;

	buckeQwordSize = bucketSize / sizeof(qwd128);

	m_sizeMemory = numBucket * buckeQwordSize;

	if (!memPointer) m_dmaMemoryBuffer = new qwd128[m_sizeMemory + 8];
	else
	{





		m_dmaMemoryBuffer = (qwd128*)memPointer;
	}

	m_dmaBucketBuffer = new TDMAStreamBucket[numBucket];

	pBucket = m_dmaBucketBuffer;



	pMemory = (qwd128*)((((unsigned int)m_dmaMemoryBuffer + 127) & ~127) | UNCACHED_ACCELERATED);


	m_numBuckets = numBucket;

	for (i = 0; i < numBucket; i++)
	{
		pBucket[i].m_dmaPMemoryBuffer = pMemory;
		pBucket[i].m_bucketSize = buckeQwordSize;
		if (i != numBucket - 1)
		{
			pBucket[i].m_Next = &pBucket[i + 1];
		}
		else

			pBucket[i].m_Next = pBucket;


		pBucket[i].Reset();

		pMemory += buckeQwordSize;
	}

	ClearLabel();

	m_dmaBucketSend = 0;
	m_dmaBucketEditing = m_dmaBucketBuffer;
	m_dmaCurrentBucket = m_dmaBucketBuffer;
	m_dmaCurrentBucket->m_label = InsertLabel();
}


































void TDMAManager::Swap()
{
	CloseStream();
	ClearLabel();

	TDMAStreamBucket* pBucket = m_dmaCurrentBucket->m_Next;


	while (pBucket != m_dmaBucketEditing)
	{
		pBucket->Reset();
		pBucket = pBucket->m_Next;
	}


	m_dmaBucketSend = m_dmaBucketEditing;






















	RestoreStream();


	m_dmaBucketEditing = m_dmaCurrentBucket->m_Next;
	m_dmaCurrentBucket = m_dmaBucketEditing;

	m_dmaCurrentBucket->m_label = InsertLabel();




	Submit((unsigned int)m_dmaBucketSend->m_dmaPMemoryBuffer & DMA_ADDRESS_MASK);



}


void TDMAManager::LinkBucket(unsigned int)
{
	TDMAStreamBucket* nextBucket;
	nextBucket = m_dmaCurrentBucket->m_Next;

	unsigned int currentLable;

	if (nextBucket->m_label != -1)
	{

		currentLable = GetLabel();

		if (nextBucket->m_label < currentLable)
		{





			nextBucket->Reset();
		}

		else
		{

			scePrintf("We are stalling the %s DMA line right now %d currentLabel %d! Need to increate the memory\n",
				GetDescription(), nextBucket->m_label, currentLable);



			while (nextBucket->m_label >= currentLable)
			{
				currentLable = GetLabel();
			}

			nextBucket->Reset();
		}
	}
	else nextBucket->Reset();


	DmaRefClass* ptr = (DmaRefClass*)m_dmaCurrentBucket->m_dmaPCurBuffer;

	ptr->qwc = 0;
	ptr->cmd = DMA_NEXT_TAG;

	ptr->addr = (unsigned int)nextBucket->m_dmaPCurBuffer & DMA_ADDRESS_MASK;



	ptr->vifInst0 = 0;
	ptr->vifInst1 = 0;

	m_dmaCurrentBucket->m_dmaPCurBuffer++;


	m_dmaCurrentBucket = nextBucket;
	m_dmaCurrentBucket->m_label = InsertLabel();
}



void TDMAManager::DisablePath3()
{
	*(volatile u_long128*)0x10005000 = *(u_long128*)s_disablePath3; // volatile: VIF1 FIFO
}

// Wait for the DMAC condition before starting a new chain.
inline void WaitDma()
{
	asm
	{
	waitDma:
		nop
		nop
		nop
		nop
		nop
		bc0f waitDma
		nop
	}
}



void TVIFDMAStream::CloseStream()
{
	DmaRefClass* pDMATagPtr;

	CopyMemFromScratchPad();

	s_lastLabel = InsertLabel();


	pDMATagPtr = (DmaRefClass*)m_dmaCurrentBucket->m_dmaPCurBuffer;


	pDMATagPtr->qwc = 0;
	pDMATagPtr->cmd = DMA_END_TAG;
	pDMATagPtr->addr = 0;
	pDMATagPtr->vifInst0 = VIF_MSKPATH3;
	pDMATagPtr->vifInst1 = VIF_FLUSHA;

	m_dmaCurrentBucket->m_dmaPCurBuffer++;

}









void TVIFDMAStream::Submit(unsigned int dmaAddress) // MATCH-PENDING: R18, needs SyncDma and WaitDma in config/rules.tsv
{

	VIF1_FBRST = 6;

	FlushCache(0);

	WaitDma();


	D_STAT = 1 << 1;
	SyncDma();


	D1_QWC = 0;
	SyncDma();


	D1_TADR = dmaAddress;
	SyncDma();


	D1_CHCR = DMA_SEND_CHAIN | DMA_TTE;
	SyncDma();
}


void TGIFDMAStream::CloseStream() // NONMATCHING: needs _sceDmaTag in include/libdma.h
{
	DmaRefClass* dmaTagPtr = (DmaRefClass*)m_dmaCurrentBucket->m_dmaPCurBuffer;
	qwd128* gsData = (qwd128*)(dmaTagPtr + 1);
	_sceDmaTag* dmaEndTagPtr;


	dmaTagPtr->qwc = 1;
	dmaTagPtr->cmd = DMA_CNT_TAG;
	dmaTagPtr->addr = 0;
	dmaTagPtr->vifInst0 = 0;
	dmaTagPtr->vifInst1 = 0;

	// End the GIF packet with an empty A+D tag.
	gsData->ul64[0] = 0x8000;
	gsData->ul64[1] = 0xe;

	m_dmaCurrentBucket->m_dmaPCurBuffer += 2;


	dmaEndTagPtr = (_sceDmaTag*)m_dmaCurrentBucket->m_dmaPCurBuffer;


	dmaEndTagPtr->qwc = 0;
	dmaEndTagPtr->mark = 0;
	dmaEndTagPtr->id = DMA_END_TAG >> 8;
	dmaEndTagPtr->next = 0;
	dmaEndTagPtr->p[0] = 0;
	dmaEndTagPtr->p[1] = 0;

	m_dmaCurrentBucket->m_dmaPCurBuffer++;

}


void TGIFDMAStream::Submit(unsigned int dmaAddress) // MATCH-PENDING: R18, needs SyncDma in config/rules.tsv
{
	FlushCache(0);




	D_STAT = 1 << 2;
	SyncDma();


	D2_QWC = 0;
	SyncDma();


	D2_TADR = dmaAddress & DMA_ADDRESS_MASK;
	SyncDma();


	D2_CHCR = DMA_SEND_CHAIN;
	SyncDma();
}
