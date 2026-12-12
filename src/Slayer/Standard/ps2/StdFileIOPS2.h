#ifndef STDFILEIOPS2_H
#define STDFILEIOPS2_H

#include "StdFile.h"

namespace StdFileIO
{
	enum eErrorCode { SUCCESS, NOT_FOUND, INVALID_ARG, NO_HANDLES, IO_ERROR };
	enum eReadType { READ_SYNC, READ_ASYNC };
	int LoadCompletionCallback();
	eErrorCode Init(void*);
	eErrorCode Update(float deltaTime);
	eErrorCode Terminate();
	eErrorCode RealOpen(const char* filename, unsigned int& size, void*& destinationHandle);
	eErrorCode Open(const TFileName& filename, unsigned int& size, void*& destinationHandle);
	eErrorCode Close(void* fileToClose);
	eErrorCode Read(void* fileHandle, StdFileIO::eReadType type, unsigned int offsetInFileToStartRead, unsigned int numberOfBytesToRead, void* destinationBuffer);
	eErrorCode ReadAsync(void* fileHandle, unsigned int offsetInFileToStartRead, unsigned int numberOfBytesToRead, void* destinationBuffer);
	eErrorCode ReadSync(void* fileHandle, unsigned int offsetInFileToStartRead, unsigned int numberOfBytesToRead, void* destinationBuffer);
	bool IsBusy(void* fileHandle);
}

namespace SASS
{
	extern int MSSema;
	int Init(void*&, bool);
	int Terminate(void*&);
	int Update(void*, float);
	int GetDataStreamCount();
	unsigned int GetFirstDataStream();
	unsigned int GetLastDataStream();
	int GetFirstDataFile();
}

extern bool g_NewSoundSystemEnabled;

#endif
