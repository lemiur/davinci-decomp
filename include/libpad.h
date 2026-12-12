#ifndef PS2_LIBPAD_H
#define PS2_LIBPAD_H

#ifdef __cplusplus
extern "C" {
#endif

int scePadInit(int mode);
int scePadInit2(int mode);
int scePadEnd(void);
int scePadPortOpen(int port, int slot, void* area);
int scePadPortClose(int port, int slot);
void* scePadGetDmaStr(int port, int slot, void* data);
int scePadGetFrameCount(int port, int slot);
int scePadRead(int port, int slot, unsigned char* data);
int scePadGetState(int port, int slot);
void scePadStateIntToStr(int state, char* text);
int scePadSetReqState(int port, int slot, int state);
int scePadGetReqState(int port, int slot);
void scePadReqIntToStr(int state, char* text);
int scePadInfoAct(int port, int slot, int actuator, int term);
int scePadInfoComb(int port, int slot, int combination, int term);
int scePadInfoMode(int port, int slot, int info, int index);
int scePadSetMainMode(int port, int slot, int mode, int lock);
int scePadSetActDirect(int port, int slot, unsigned char* data);
int scePadSetActAlign(int port, int slot, unsigned char* alignment);
int scePadGetButtonMask(int port, int slot);
int scePadSetButtonInfo(int port, int slot, int mask);
int scePadInfoPressMode(int port, int slot);
int scePadEnterPressMode(int port, int slot);
int scePadExitPressMode(int port, int slot);
int scePadSetVrefParam(int port, int slot, unsigned char* param);
int scePadGetPortMax(void);
int scePadGetSlotMax(int port);
int scePadGetModVersion(void);
int scePadSetWarningLevel(int level);
typedef void (*scePadDmaCallback)(int);
scePadDmaCallback scePadSetDmaCallback(scePadDmaCallback callback);
int scePadSetFlushRate(int rate);

#ifdef __cplusplus
}
#endif

#endif
