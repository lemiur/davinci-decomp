#include "ps2_dmahelper.h"














TDmaGifGen::TDmaGifGen()
{
	m_pStream = gGifStream;

	m_gifFormat = GIFFORMAT_UNSPECIFIED;
	m_pLastGifTag = 0;
	m_numRegisters = 0;
	m_currRegister = 0;
}



































































void TDmaGifGen::BeginDataPacked()
{





	if (m_pLastGifTag)
	{







		m_pLastGifTag->bits.NLOOP = (TGifTag*)m_pCurrentWord - (m_pLastGifTag + 1);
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



































































































void TDmaGifGen::EndData(GifPacketEOP eop)

{
	unsigned int numLoops;




	numLoops = (TGifTag*)m_pCurrentWord - m_pLastGifTag - 1;





	switch (m_gifFormat)
	{
	case GIFFORMAT_PACKED_AD:
	case GIFFORMAT_IMAGE:
		m_pLastGifTag->bits.NLOOP = numLoops;
		m_pLastGifTag->bits.EOP = eop;
		break;



	case GIFFORMAT_PACKED_WITH_REGS:
	case GIFFORMAT_REGLIST:
		m_pLastGifTag->bits.NLOOP = numLoops / m_numRegisters;
		m_pLastGifTag->bits.EOP = eop;
		break;
	}

	m_pLastGifTag = 0;
	m_gifFormat = GIFFORMAT_UNSPECIFIED;
}
