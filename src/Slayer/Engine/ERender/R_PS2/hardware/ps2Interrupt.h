#ifndef PS2INTERRUPT_H
#define PS2INTERRUPT_H
#include <kernel.h>

// SDK declarations awaiting consolidation in kernel.h.
enum { THS_WAIT = 4 };
extern "C"
{
	void ExitThread();
	int DisableIntc(int cause);
	int RemoveIntcHandler(int cause, int id);
	int AddIntcHandler(int cause, int (*handler)(int), int next);
	int EnableIntc(int cause);
	int CancelWakeupThread(int thread);
	int iCancelWakeupThread(int thread);
	int ReferThreadStatus(int thread, ThreadParam* status);
}

namespace TThreadManager
{
	void InitMainThread();
	void WakeupMainThread(unsigned int interrupt);
	void SleepOurThread(int threadID, unsigned int calledFromInterrupt);
	void WakeupOurThread(int threadID, unsigned int calledFromInterrupt);
}

class TPS2Interrupt
{
public:
	static unsigned int m_Flags;
	static int EnableInterrupt(unsigned int cause, int (*handler)(int));
	static void DisableInterrupt(unsigned int cause, int id);
};

#endif
