#include "ps2_dmahelper.h"

// Convert a packed byte length to the number of destination vectors.
static inline unsigned int UnpackCount(VifUnpackFormat format, unsigned int bytes)
{
	unsigned int bits = bytes * 8;
	return (bits * ((format >> 4) & 15)) >> (format >> 8);
}

static inline unsigned int UnpackCommand(VifUnpackFormat format, unsigned int mask,
	unsigned int count, unsigned int destination)
{
	return ((format & 15) << 24) | (mask | ((count << 16) | destination));
}



















void TDmaVifGen::InsertRef(unsigned int address, unsigned int qwcount, DmaTagInterrupt interrupt)
{
	InsertWord(qwcount | DMA_REF | interrupt);
	InsertWord(address);
}



void TDmaVifGen::BeginData(VifStallId stallType)
{
	if (stallType != VIFSTALL_NONE)
		InsertWord(stallType);


	m_pIntMarker = m_pCurrentWord;
	m_bIsUnpackingToVU = true;

	// Reserve the UNPACK command until the payload length is known.
	InsertWord(0);
}
void TDmaVifGen::EndData(VifVUUnpackMode unpackMode, unsigned int address, VifUnpackFormat format)

{
	unsigned int quadwordCount;




	// Format encodes a multiplier and a shift for the payload bit count.
	quadwordCount = UnpackCount(format, (unsigned int)m_pCurrentWord - (unsigned int)(m_pIntMarker + 1));

	if (m_wl > m_cl)
	{



		*m_pIntMarker = UnpackCommand(format, m_maskSet, m_wl * (quadwordCount / m_cl), unpackMode | address);
	}
	else
	{

		*m_pIntMarker = UnpackCommand(format, m_maskSet, quadwordCount, unpackMode | address);
	}

	m_bIsUnpackingToVU = false;
}





















































void TDmaVifGen::BeginGif(VifStallId stallType)
{



	if (!m_pLastGifTag)
	{

		if (stallType != VIFSTALL_NONE)
			InsertWord(stallType);

		// Pad to a quadword and use the final word for DIRECT.
		AlignGif();
		m_pIntMarker = m_pCurrentWord - 1;
	}
	else
	{











		m_pLastGifTag->bits.NLOOP = (TGifTag*)m_pCurrentWord - (m_pLastGifTag + 1);
		m_packetQWordCount += m_pLastGifTag->bits.NLOOP;
	}


	TGifTag gifTag;
	gifTag.m_quadword = 0;

	gifTag.bits.FLG = GIF_FLG_PACKED;
	gifTag.bits.NREG = 1;
	gifTag.bits.REGS0 = GIF_REG_AD;

	m_pLastGifTag = (TGifTag*)m_pCurrentWord;
	m_gifFormat = GIFFORMAT_PACKED_AD;

	InsertQWord(gifTag.m_quadword);
}





















































































void TDmaVifGen::EndGif(VifGSUploadMode uploadMode, GifPacketEOP eop)

{
	unsigned int numLoops;




	unsigned int packetSize = (TGifTag*)m_pCurrentWord - m_pLastGifTag;
	numLoops = packetSize - 1;





	switch (m_gifFormat)
	{
	case GIFFORMAT_PACKED_AD:
	case GIFFORMAT_IMAGE:
		m_pLastGifTag->bits.NLOOP = numLoops;
		m_pLastGifTag->bits.EOP = eop;
		break;



	case GIFFORMAT_PACKED_WITH_REGS:
		m_pLastGifTag->bits.NLOOP = numLoops / m_numRegisters;
		m_pLastGifTag->bits.EOP = eop;
		break;
	}


	*m_pIntMarker = uploadMode | (packetSize + m_packetQWordCount);

	m_pLastGifTag = 0;
	m_gifFormat = GIFFORMAT_UNSPECIFIED;
	m_packetQWordCount = 0;
}







TDmaVif0Gen::TDmaVif0Gen()
{
	ResetVif();
}







TDmaVif1Gen::TDmaVif1Gen()
{
	m_gifFormat = GIFFORMAT_UNSPECIFIED;
	m_pLastGifTag = 0;
	m_numRegisters = 0;
	m_currRegister = 0;

	ResetVif();
}
