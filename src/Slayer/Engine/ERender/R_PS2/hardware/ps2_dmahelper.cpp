#include "ps2_dmahelper.h"

TDMAHelper* TDMAHelper::s_pInstance;
TDmaGifGen* TDMAHelper::s_pGifStream;
TDmaVif0Gen* TDMAHelper::s_pVif0Stream;
TDmaVif1Gen* TDMAHelper::s_pVif1Stream;
bool TDMAHelper::s_forceStall;









































void TDMAHelper::Create()
{
	if (!s_pInstance)
		s_pInstance = new TDMAHelper;
}
