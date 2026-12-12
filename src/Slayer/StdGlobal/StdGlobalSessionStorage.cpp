// StdGlobalSessionStorage.cpp -- session storage defaults and file ownership
#include "StdGlobalSessionStorage.h"




Sessions::TSessionStorageInterface::TSessionStorageInterface()
	: m_allowBlocking(true), m_persistentDataSize(0), m_lastError(TError(0)), m_ps2IF(0)
{
}




void Sessions::TSessionStorageInterface::System_Init(int persistentDataSize) { m_persistentDataSize = persistentDataSize; }
Sessions::TSessionFile::TSessionFile(TFileInterface* file)
	: m_file(file), m_ref(new int(1))
{
}
















Sessions::TSessionFile::~TSessionFile()
{
	if (--*m_ref == 0)
	{
		delete m_file;
		delete m_ref;
	}
}
