#ifndef PS2_KERNEL_H
#define PS2_KERNEL_H

#include <eetypes.h>

typedef void (*DebugHandler)(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, u_long128*);
extern "C" DebugHandler SetDebugHandler(int cause, DebugHandler handler);

enum { INTC_VBLANK_S = 2 };
#define ExitHandler() asm { sync.l; ei }

extern "C"
{
	int WaitSema(int sema);
	int SignalSema(int sema);
	int GetThreadId();
	int SleepThread();
	int WakeupThread(int thread);
	void FlushCache(int operation);
}

#endif
