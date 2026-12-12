#include "ps2Interrupt.h"
unsigned int TPS2Interrupt::m_Flags;
static int sMainThreadId = -1;
enum { MAX_WAKEUPS = 7 };












void TPS2Interrupt::DisableInterrupt(unsigned int interruptID, int interruptHandleID) // NONMATCHING: needs DisableIntc and RemoveIntcHandler in include/kernel.h
{
	if (interruptHandleID < 0)
		return;
	DisableIntc(interruptID);

	RemoveIntcHandler(interruptID, interruptHandleID);
}


int TPS2Interrupt::EnableInterrupt(unsigned int interruptID, int (*callback)(int)) // NONMATCHING: needs AddIntcHandler and EnableIntc in include/kernel.h
{
	int interruptHandle = -1;

	if (callback)
	{
		interruptHandle = AddIntcHandler(interruptID, callback, 0);

		EnableIntc(interruptID);
	}

	return interruptHandle;
}








void TThreadManager::InitMainThread() // NONMATCHING: needs CancelWakeupThread in include/kernel.h
{
	sMainThreadId = GetThreadId();

	if (sMainThreadId >= 0)
		CancelWakeupThread(sMainThreadId);
}




















void TThreadManager::WakeupMainThread(unsigned int interrupt) // NONMATCHING: needs ReferThreadStatus in include/kernel.h
{
	if (sMainThreadId < 0)
		return;

	ThreadParam tp;
	unsigned int count = 0;

	if (interrupt)
	{

		iReferThreadStatus(sMainThreadId, &tp);



		while (tp.status == THS_WAIT)
		{

			iWakeupThread(sMainThreadId);

			iReferThreadStatus(sMainThreadId, &tp);

			count++;

			if (count >= MAX_WAKEUPS)
				break;

		}

	}
	else
	{

		ReferThreadStatus(sMainThreadId, &tp);



		while (tp.status == THS_WAIT)
		{

			WakeupThread(sMainThreadId);

			ReferThreadStatus(sMainThreadId, &tp);

			count++;

			if (count >= MAX_WAKEUPS)
				break;

		}

	}
}


void TThreadManager::SleepOurThread(int threadID, unsigned int calledFromInterrupt) // NONMATCHING: needs CancelWakeupThread and iCancelWakeupThread in include/kernel.h
{
	if (threadID >= 0)
	{
		if (calledFromInterrupt)
		{
			iCancelWakeupThread(threadID);
		}
		else
		{
			CancelWakeupThread(threadID);
		}
	}

	SleepThread(); // QUIRK: even a negative ID skips only cancellation.
}


void TThreadManager::WakeupOurThread(int threadID, unsigned int calledFromInterrupt) // NONMATCHING: needs ReferThreadStatus in include/kernel.h
{
	if (threadID < 0)
		return;

	ThreadParam tp;

	if (calledFromInterrupt)
	{

		iReferThreadStatus(threadID, &tp);



		while (tp.status == THS_WAIT)
		{


			iWakeupThread(threadID);

			iReferThreadStatus(threadID, &tp);


		}

	}
	else
	{

		ReferThreadStatus(threadID, &tp);



		while (tp.status == THS_WAIT)
		{


			WakeupThread(threadID);

			ReferThreadStatus(threadID, &tp);


		}

	}
}
