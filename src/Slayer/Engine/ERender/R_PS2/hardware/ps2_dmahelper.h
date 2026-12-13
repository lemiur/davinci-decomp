#ifndef PS2_DMAHELPER_H
#define PS2_DMAHELPER_H
#include "ps2_DmaHelperBase.hpp"

// Stream formats are flags. GIFtag FLG uses a separate hardware encoding.
enum GifDataFormat { GIFFORMAT_UNSPECIFIED, GIFFORMAT_PACKED_AD, GIFFORMAT_PACKED_WITH_REGS, GIFFORMAT_REGLIST = 4, GIFFORMAT_IMAGE = 8 };
enum GifPacketEOP { GIFPACKET_DONT_CLOSE, GIFPACKET_CLOSE };
enum DmaTagInterrupt { DMATAG_DISABLE_INTERRUPT = 0, DMA_IRQ = 0x80000000 };
enum VifStallId { VIFSTALL_NONE = -1, VIFSTALL_WAIT_FOR_PROG_GS = 0x11000000 };
enum VifGSUploadMode { VIFUPLOAD_TO_GS = 0x50000000, VIFUPLOAD_DIRECT_WAIT_PATH3 = 0x51000000 };
enum VifVUUnpackMode { VIFUNPACK_SIGNED = 0x60000000, VIFUNPACK_RELATIVE_SIGNED = 0x60008000 };
enum VifUnpackFormat { VIFFORMAT_V4_32 = 0x71c };
enum { GIF_FLG_PACKED = 0, GIF_REG_AD = 14, DMA_REF = 0x30000000 };

class TDmaGifGen : public TDMABaseStream
{
	GifDataFormat m_gifFormat;
	TGifTag* m_pLastGifTag;
	unsigned char m_numRegisters;
	unsigned char m_currRegister;
public:
	TDmaGifGen();
	void BeginDataPacked();
	void EndData(GifPacketEOP eop);
};

class TDmaVifGen : public TDMABaseStream
{
protected:
	unsigned int m_wl;
	unsigned int m_cl;
	unsigned int m_maskSet;
	unsigned int* m_pIntMarker;
	GifDataFormat m_gifFormat;
	TGifTag* m_pLastGifTag;
	unsigned char m_numRegisters;
	unsigned char m_currRegister;
	unsigned int m_packetQWordCount;

	void ResetVif()
	{
		m_bIsUnpackingToVU = false;
		m_pIntMarker = 0;
		m_maskSet = 0;
		m_wl = 1;
		m_cl = 1;
	}

	TDmaVifGen()
	{
		m_pStream = gVifStream;
		ResetVif();
	}
public:
	void Nop(const unsigned int& code = 0) { InsertWord(code); }
	void OpenPacket(unsigned int numQWords, const unsigned long& vifCode = 0)
	{
		OpenUserDMABlock(0, numQWords);
		m_pDmaTag = (DmaRefClass*)m_pCurrentWord;
		*(unsigned long*)m_pCurrentWord = (vifCode << 32) | ((unsigned int)DMA_CNT_TAG << 16);
		m_pCurrentWord += 2;
		m_packetQWordCount = 0;
	}
	void ClosePacket()
	{
		m_pDmaTag->qwc = (DmaRefClass*)m_pCurrentWord - (m_pDmaTag + 1);
		CommitBlock();
	}
	void UnpackVectors(unsigned int count, unsigned int address)
	{
		InsertWord(0x6c000000 | (count << 16) | m_maskSet | address);
	}
	void InsertRef(unsigned int address, unsigned int qwcount, DmaTagInterrupt interrupt);
	void BeginData(VifStallId stallType);
	void EndData(VifVUUnpackMode unpackMode, unsigned int address, VifUnpackFormat format);
	void BeginGif(VifStallId stallType);
	void EndGif(VifGSUploadMode uploadMode, GifPacketEOP eop);
};

class TDmaVif0Gen : public TDmaVifGen
{
public:
	TDmaVif0Gen();
};

class TDmaVif1Gen : public TDmaVifGen
{
public:
	TDmaVif1Gen();
};

class TDMAHelper
{
	static TDMAHelper* s_pInstance;
	static TDmaGifGen* s_pGifStream;
	static TDmaVif0Gen* s_pVif0Stream;
	static TDmaVif1Gen* s_pVif1Stream;

	TDMAHelper()
	{
		if (!s_pGifStream)
			s_pGifStream = new TDmaGifGen;
		if (!s_pVif0Stream)
			s_pVif0Stream = new TDmaVif0Gen;
		if (!s_pVif1Stream)
			s_pVif1Stream = new TDmaVif1Gen;
	}
public:
	static void Create();

	static bool s_forceStall;



































































































































































































































































































































































	static TDmaVif1Gen* Vif1Stream() { return s_pVif1Stream; }
	static unsigned int s_vuBase;













	static void DMASetUploadBase(unsigned int vuBase)
	{

		if (s_vuBase != vuBase)
		{
			DmaRefClass* dmaTagPtr = (DmaRefClass*)s_pVif1Stream->OpenUserDMABlock(0, 1);
			dmaTagPtr->qwc = 0;
			dmaTagPtr->cmd = DMA_CNT_TAG;
			dmaTagPtr->addr = 0;
			dmaTagPtr->vifInst0 = 0x03000000 | vuBase;
			dmaTagPtr->vifInst1 = 0x02000000 | ((1024 - vuBase) / 2);

			s_pVif1Stream->SetCurrentDMABuff((qwd128*)(dmaTagPtr + 1));
			s_pVif1Stream->CommitBlock();
			s_vuBase = vuBase;
			s_forceStall = true;
		}


















	}
};

#endif
