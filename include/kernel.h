#ifndef PS2_KERNEL_H
#define PS2_KERNEL_H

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
