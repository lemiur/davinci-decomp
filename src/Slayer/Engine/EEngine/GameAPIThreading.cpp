// GameAPIThreading.cpp -- PS2 thread and mutex interfaces
#include "GameAPIImplement.h"





























































































class TThread_Implement : public TThread
{
public:
	virtual ~TThread_Implement() { }
	virtual void Resume() { }
	virtual void Suspend() { }
};



class TMutex_Implement : public TMutex
{
public:
	virtual ~TMutex_Implement() { }
	virtual void Lock() { }
	virtual void Unlock() { }
};





TThread* TIF_EngineAPI_Implement::Threading_SpawnThread(TThreadStart*) const
{
	return new TThread_Implement;
}



void TIF_EngineAPI_Implement::Threading_KillThread(TThread* pThread) const
{
	delete pThread;
}



TMutex* TIF_EngineAPI_Implement::Threading_CreateMutex() const
{
	return new TMutex_Implement;
}



void TIF_EngineAPI_Implement::Threading_KillMutex(TMutex* pMutex) const
{
	delete pMutex;
}
