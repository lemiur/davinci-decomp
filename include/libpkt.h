#ifndef PS2_LIBPKT_H
#define PS2_LIBPKT_H

#include <eetypes.h>

struct sceGifPacket
{
	unsigned int* pCurrent;
	u_long128* pBase;
	u_long128* pDmaTag;
	unsigned long* pGifTag;
};

enum { SCE_GIF_PACKED_AD = 14 };
extern "C"
{
	void sceGifPkInit(sceGifPacket* packet, u_long128* base);
	void sceGifPkReset(sceGifPacket* packet);
	void sceGifPkAddGsData(sceGifPacket* packet, unsigned long data);
	void sceGifPkTerminate(sceGifPacket* packet);
	int sceGifPkSize(sceGifPacket* packet);
}

#endif
