#ifndef PS2_LIBDMA_H
#define PS2_LIBDMA_H

struct tD_CHCR
{
	unsigned int DIR : 1;
	unsigned int p0 : 1;
	unsigned int MOD : 2;
	unsigned int ASP : 2;
	unsigned int TTE : 1;
	unsigned int TIE : 1;
	unsigned int STR : 1;
	unsigned int p1 : 7;
	unsigned int TAG : 16;
};

struct sceDmaChan
{
	volatile tD_CHCR chcr; // volatile: DMA hardware updates the channel control register.
	// Remaining channel registers are not used by the shell.
};

extern "C" void sceDmaReset(int mode);
enum { SCE_DMA_GIF = 2 };
extern "C" sceDmaChan* sceDmaGetChan(int id);
extern "C" int sceDmaSendN(sceDmaChan* channel, void* data, int qwc);

#endif
