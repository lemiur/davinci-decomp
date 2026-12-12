#include "ps2_DmaHelperBase.hpp"













TGifDesc::TGifDesc()
{
	m_gifTag.m_quadword = 0;
}





























































TDMABaseStream::TDMABaseStream()
{
	ResetTag();
}

void TDMABaseStream::Reset()
{
	m_pDmaTag = 0;
	m_bIsUnpackingToVU = false;
}
