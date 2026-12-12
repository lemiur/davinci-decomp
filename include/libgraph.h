#ifndef PS2_LIBGRAPH_H
#define PS2_LIBGRAPH_H

#define D_PMODE reinterpret_cast<volatile unsigned long*>(0x12000000)
#define D_DISPFB1 reinterpret_cast<volatile unsigned long*>(0x12000070)
#define D_DISPLAY1 reinterpret_cast<volatile unsigned long*>(0x12000080)

enum
{
	SCE_GS_PRIM = 0, SCE_GS_RGBAQ = 1, SCE_GS_XYZF2 = 4, SCE_GS_XYOFFSET_1 = 0x18,
	SCE_GS_PRMODECONT = 0x1a, SCE_GS_SCISSOR_1 = 0x40, SCE_GS_TEST_1 = 0x47, SCE_GS_FRAME_1 = 0x4c,
	SCE_GS_PRIM_SPRITE = 6
};

#define SCE_GS_SET_RGBAQ(r, g, b, a, q) ((unsigned long)(r) | ((unsigned long)(g) << 8) | \
	((unsigned long)(b) << 16) | ((unsigned long)(a) << 24) | ((unsigned long)(q) << 32))

struct sceGsAlphaEnv
{
	unsigned long alpha, alphaaddr;
	unsigned long pabe, pabeaddr;
	unsigned long fba, fbaaddr;
	unsigned long texa, texaaddr;
};

extern "C" int sceGsSetDefAlphaEnv(sceGsAlphaEnv* env, int context);
extern "C" void sceGsResetPath();
extern "C" void sceGsResetGraph(short mode, short interlace, short videoMode, short frame);

extern "C" int sceGsSyncV(int mode);
extern "C" int sceGsSyncPath(int mode, unsigned short timeout);

#endif
