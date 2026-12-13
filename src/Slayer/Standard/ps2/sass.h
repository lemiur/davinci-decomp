#ifndef SASS_H
#define SASS_H

#include <kernel.h>

extern "C" int DeleteSema(int sema);

class Semaphore
{
	int m_sema;
public:
	operator int() const { return m_sema; }


















	~Semaphore()
	{
		DeleteSema(m_sema);
		m_sema = -1;
	}
};

namespace SASS
{
	enum eErrorCode { kSuccess, INVALID_CLIENT, IO_ERROR };
	extern Semaphore MSSema;
	int GetFirstDataStream();
	int GetLastDataStream();
	int GetDataStreamCount();
	int GetFirstDataFile();
	void InitConfig(bool bCooperativeAudio);
	eErrorCode Init(void*& hClient, bool bCoop);
	eErrorCode Update(void* hClient, float deltaTime);
	eErrorCode Terminate(void*& hClient);
}

#endif
