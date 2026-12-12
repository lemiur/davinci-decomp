#ifndef PS2_KERNEL_H
#define PS2_KERNEL_H

#include <eetypes.h>

typedef void (*DebugHandler)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, u_long128*);
#ifdef __cplusplus
extern "C" DebugHandler SetDebugHandler(int cause, DebugHandler handler);
#else
DebugHandler SetDebugHandler(int cause, DebugHandler handler);
#endif

enum { INTC_VBLANK_S = 2 };
#define ExitHandler() asm { sync.l; ei }

struct ThreadParam
{
	int status;
	void (*entry)(void*);
	void* stack;
	int stackSize;
	void* gpReg;
	int initPriority, currentPriority;
	unsigned int attr, option;
	int waitType, waitId, wakeupCount;
};
#ifndef __cplusplus
typedef struct ThreadParam ThreadParam;
#endif

#ifdef __cplusplus
extern "C"
{
#endif
	int TerminateThread(int);
	int DeleteThread(int);
	void InvalidDCache(void*, void*);
	int DIntr(void);
	int EIntr(void);
	int WaitSema(int sema);
	int SignalSema(int sema);
	int GetThreadId();
	int SleepThread();
	int WakeupThread(int thread);
	void FlushCache(int operation);
	int CreateThread(ThreadParam* param);
	int StartThread(int thread, void* arg);
	int iReferThreadStatus(int thread, ThreadParam* status);
	int iWakeupThread(int thread);
	void ExitDeleteThread(void);
	extern char _gp;
#ifdef __cplusplus
}
#endif

#endif
