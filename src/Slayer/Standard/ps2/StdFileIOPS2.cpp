#include "StdFileIOPS2.h"
#include <kernel.h>

struct SOUND_FILE_INFO
{
	unsigned int LSN;
	unsigned int Size;
	unsigned int Source;
	unsigned int Counter;
	int ATOpenFlag;
	int ATOpenID;
};

struct SOUND_FASTLOAD_INFO
{
	unsigned int StreamChannel;
	unsigned int TotalSize;
	unsigned int LoadSize;
	unsigned int Status;
	unsigned int AllowLoad;
	unsigned int EEStatus;
	unsigned int IOPStatus;
	unsigned int LoadStatus;
	unsigned int EEAddress;
	unsigned int Counter;
	unsigned int FileID;
};

struct RAD_IOP_ASYNC_OPEN_DATA
{
	volatile int status; // volatile: the IOP completion handler updates this during polling.
	int file_handle;
	unsigned int size;
	char* name;
	unsigned int group;
	void (*callback)(RAD_IOP_ASYNC_OPEN_DATA*);
	RAD_IOP_ASYNC_OPEN_DATA* prev;
	RAD_IOP_ASYNC_OPEN_DATA* next;
};

struct RAD_IOP_ASYNC_READ_DATA
{
	volatile int status; // volatile: the IOP completion handler updates this during polling.
	unsigned int bytes_read;
	unsigned int offset;
	unsigned int bytes_to_read;
	void* dest;
	unsigned int group;
	int file_handle;
	void (*callback)(RAD_IOP_ASYNC_READ_DATA*);
	RAD_IOP_ASYNC_READ_DATA* prev;
	RAD_IOP_ASYNC_READ_DATA* next;
};

extern "C"
{
	unsigned int strlen(const char*);
	char* strcpy(char*, const char*);
	void SOUND_GetFastLoadInfo(SOUND_FASTLOAD_INFO*);
	void SOUND_SetFastLoadCallback(int (*)());
	void SOUND_InitWaitUpdate();
	void SOUND_SetWaitUpdate();
	int SOUND_CheckForUpdate();
	void SOUND_CloseWaitUpdate();
	int SOUND_FlushIOPCommand(int);
	unsigned char SOUND_GetFileInfo(const char*);
	unsigned char SOUND_ReturnFileInfo(SOUND_FILE_INFO*);
	unsigned int SOUND_SetFileInfo(int, unsigned int, unsigned int, int, unsigned int);
	void SOUND_StoreHOST0FileName(int, const char*);
	void SOUND_FreeFileID(int);
	void SOUND_SetFileOffsetAndPlaySize(int, unsigned int, unsigned int);
	unsigned int SOUND_LoadFile(int, unsigned int, int, void*);
	int RAD_IOPQueueAsyncOpenFile(RAD_IOP_ASYNC_OPEN_DATA*);
	void RAD_IOPCloseFile(int);
	int RAD_IOPQueueAsyncReadAtTop(RAD_IOP_ASYNC_READ_DATA*);
}

void MemSet(void*, int, unsigned int);

namespace StdFileIO
{
	struct TFileData
	{
		unsigned int sig;
		char filename[256];
		eReadType readType;
		int thread;
		void* pDest;
		unsigned int offset;
		unsigned int size;
		volatile unsigned int flags; // volatile: LoadCompletionCallback clears BUSY from the sound thread.
		SOUND_FILE_INFO info;
		RAD_IOP_ASYNC_OPEN_DATA fileOpenStruct;
		RAD_IOP_ASYNC_READ_DATA fileReadStruct;
	};

	enum { BUSY = 2, OPEN = 4, MAX_STREAMS = 9 };
	enum { RAD_READING = 2, RAD_COMPLETE = 3, RAD_ERROR = 4 };
	enum { FREE_SIGNATURE = 'free', FILE_SIGNATURE = 'fdat' };

	static TFileData s_fileData[MAX_STREAMS];
	static void* s_hSASSClient;

	static void InitFiles()
	{
		MemSet(s_fileData, 0, sizeof(s_fileData));
		for (int i = 0; i < SASS::GetDataStreamCount(); ++i)
		{
			s_fileData[i].sig = FREE_SIGNATURE;
			s_fileData[i].thread = -1;
		}
	}

	static inline TFileData* AllocateFile()
	{
		for (int i = 0; i < SASS::GetDataStreamCount(); ++i)
		{
			TFileData* pData = &s_fileData[i];
			if (pData->sig == FREE_SIGNATURE)
			{
				MemSet(pData, 0, sizeof(TFileData));
				pData->sig = FILE_SIGNATURE;
				s_fileData[i].thread = -1;
				return pData;
			}
		}
		return 0;
	}

	static inline bool FlushCommands()
	{
		bool result = true;
		SOUND_InitWaitUpdate();
		SOUND_SetWaitUpdate();
		while (SOUND_CheckForUpdate())
		{
		}
		FlushCache(0);
		if (SOUND_FlushIOPCommand(0) == -1)
			result = false;
		SOUND_CloseWaitUpdate();
		return result;
	}

	static inline eErrorCode RealClose(void* fileToClose)
	{
		TFileData* pData = static_cast<TFileData*>(fileToClose);
		if (!pData)
			return INVALID_ARG;
		if (TFileReadStream::s_UseMultiStreamFileIO)
		{
			SOUND_FreeFileID(SASS::GetFirstDataFile() + (pData - s_fileData));
			if (!FlushCommands())
				return IO_ERROR;
			pData->flags &= ~OPEN;
			pData->sig = FREE_SIGNATURE;
		}
		else
		{
			RAD_IOPCloseFile(pData->fileOpenStruct.file_handle);
			pData->flags &= ~OPEN;
			pData->sig = FREE_SIGNATURE;
		}
		return SUCCESS;
	}

	static inline eErrorCode StartRead(TFileData* pData, int index)
	{

		int file = SASS::GetFirstDataFile() + index;
		unsigned int stream = SASS::GetFirstDataStream() + index;
		SOUND_SetFileOffsetAndPlaySize(file, pData->offset, pData->size);
		if (SOUND_LoadFile(126, stream, file, pData->pDest) != stream)
			return IO_ERROR;
		pData->flags |= BUSY;
		if (!FlushCommands())
		{
			pData->flags &= ~BUSY;
			return IO_ERROR;
		}
		return SUCCESS;
	}
}

using namespace StdFileIO;






























































































































int StdFileIO::LoadCompletionCallback()
{

	SOUND_FASTLOAD_INFO sfli;
	SOUND_GetFastLoadInfo(&sfli);



	if (sfli.StreamChannel < SASS::GetFirstDataStream() || sfli.StreamChannel > SASS::GetLastDataStream()) return 0;


	TFileData* pData = s_fileData + sfli.StreamChannel - SASS::GetFirstDataStream();






	if (sfli.Status != 1)
	{

		return 0;
	}








	pData->flags &= ~BUSY;


	if (pData->readType == READ_SYNC)
	{









		WakeupThread(pData->thread);


		pData->thread = -1;
	}


	return 0;
}








eErrorCode StdFileIO::Init(void*)
{




	if (SASS::Init(s_hSASSClient, g_NewSoundSystemEnabled))
	{

		return IO_ERROR;
	}


	InitFiles();



	SOUND_SetFastLoadCallback(LoadCompletionCallback);


	return SUCCESS;
}










eErrorCode StdFileIO::Update(float deltaTime)
{



	if (TFileReadStream::s_UseMultiStreamFileIO)
	{

		if (SASS::Update(s_hSASSClient, deltaTime))
			return IO_ERROR;
	}



























	return SUCCESS;
}


eErrorCode StdFileIO::Terminate()
{














	return SASS::Terminate(s_hSASSClient) ? IO_ERROR : SUCCESS;



}






eErrorCode StdFileIO::RealOpen(const char* filename, unsigned int& size, void*& destinationHandle)
{



	SOUND_FILE_INFO info;
	TFileData* pData;




	if (!filename || !*filename)
		return INVALID_ARG;


	if (strlen(filename) >= sizeof(pData->filename))
		return INVALID_ARG;


	if (TFileReadStream::s_UseMultiStreamFileIO)
	{

		unsigned char id = SOUND_GetFileInfo(filename);


		if (!FlushCommands())
		{

			return IO_ERROR;
		}


		if (id != SOUND_ReturnFileInfo(&info))
			return IO_ERROR;


		if (!info.Size)
			return NOT_FOUND;


		pData = AllocateFile();





		pData->info = info;


		strcpy(pData->filename, filename);


		pData->flags |= OPEN;


		size = info.Size;


		destinationHandle = pData;


		SASS::GetFirstDataStream(); // QUIRK: original queries the channel but only uses the file ID.
		int file = SASS::GetFirstDataFile() + (pData - s_fileData);


		SOUND_SetFileInfo(file, pData->info.LSN, pData->info.Size, (int)pData->info.Source, 0);







		SOUND_StoreHOST0FileName(file, pData->filename);


		if (!FlushCommands())
		{

			return IO_ERROR;
		}
	}
	else
	{
		RAD_IOP_ASYNC_OPEN_DATA fileOpenStruct;


		fileOpenStruct.name = const_cast<char*>(filename);
		fileOpenStruct.callback = 0;

		int result = RAD_IOPQueueAsyncOpenFile(&fileOpenStruct);

		if (!result) return IO_ERROR;

		while (fileOpenStruct.status < RAD_COMPLETE) {}

		if (fileOpenStruct.status == RAD_ERROR)
		{

			return IO_ERROR;
		}


		if (!fileOpenStruct.size)
			return NOT_FOUND;


		pData = AllocateFile();





		strcpy(pData->filename, filename);


		pData->flags |= OPEN;

		pData->fileOpenStruct = fileOpenStruct;
		pData->fileOpenStruct.name = pData->filename;

		size = pData->fileOpenStruct.size;

		info.Size = size;


		pData->info = info; // QUIRK: only Size was initialized on the RAD path.


		destinationHandle = pData;
	}



	return SUCCESS;
}





eErrorCode StdFileIO::Open(const TFileName& filename, unsigned int& size, void*& destinationHandle)
{




	if (TFileReadStream::s_UseMultiStreamFileIO)
	{
		WaitSema(SASS::MSSema);
	}



	eErrorCode result = RealOpen(filename.GetFullFilePath(), size, destinationHandle);

	if (TFileReadStream::s_UseMultiStreamFileIO)
	{
		SignalSema(SASS::MSSema);
	}

	return result;
}

























































































eErrorCode StdFileIO::Close(void* fileToClose)
{



	if (TFileReadStream::s_UseMultiStreamFileIO)
	{
		WaitSema(SASS::MSSema);
	}


	eErrorCode result = RealClose(fileToClose);

	if (TFileReadStream::s_UseMultiStreamFileIO)
	{
		SignalSema(SASS::MSSema);
	}

	return result;
}






eErrorCode StdFileIO::Read(void* fileHandle, StdFileIO::eReadType type, unsigned int offsetInFileToStartRead, unsigned int numberOfBytesToRead, void* destinationBuffer)
{



	TFileData* pData = static_cast<TFileData*>(fileHandle);




	if (TFileReadStream::s_UseMultiStreamFileIO)
	{


		while (pData->flags & BUSY) {}











		if (!destinationBuffer || ((unsigned int)destinationBuffer & 15))
		{

			return INVALID_ARG;
		}


		if ((unsigned long)numberOfBytesToRead + offsetInFileToStartRead > pData->info.Size)
		{

			return INVALID_ARG;
		}


		if (!numberOfBytesToRead)
		{

			return SUCCESS;
		}


		pData->readType = type;
		pData->pDest = destinationBuffer;
		pData->offset = offsetInFileToStartRead;
		pData->size = numberOfBytesToRead;





		return StartRead(pData, pData - s_fileData);
	}
	else
	{






		if (!destinationBuffer || ((unsigned int)destinationBuffer & 15))
		{

			return INVALID_ARG;
		}


		if ((unsigned long)numberOfBytesToRead + offsetInFileToStartRead > pData->info.Size)
		{

			return INVALID_ARG;
		}


		if (!numberOfBytesToRead)
		{

			return SUCCESS;
		}

		pData->fileReadStruct.offset = offsetInFileToStartRead;
		pData->fileReadStruct.bytes_to_read = numberOfBytesToRead;
		pData->fileReadStruct.dest = destinationBuffer;
		pData->fileReadStruct.file_handle = pData->fileOpenStruct.file_handle;
		pData->fileReadStruct.callback = 0;

		RAD_IOPQueueAsyncReadAtTop(&pData->fileReadStruct);

		if (type == READ_SYNC)
		{
			while (pData->fileReadStruct.status < RAD_COMPLETE) {}

			if (pData->fileReadStruct.status == RAD_ERROR)
			{

				return IO_ERROR;
			}
		}

		return SUCCESS;
	}


}







eErrorCode StdFileIO::ReadAsync(void* fileHandle, unsigned int offsetInFileToStartRead, unsigned int numberOfBytesToRead, void* destinationBuffer)
{



	if (TFileReadStream::s_UseMultiStreamFileIO)
	{
		WaitSema(SASS::MSSema);
	}


	eErrorCode result = Read(fileHandle, READ_ASYNC, offsetInFileToStartRead, numberOfBytesToRead, destinationBuffer);





	if (TFileReadStream::s_UseMultiStreamFileIO)
	{
		SignalSema(SASS::MSSema);
	}


	return result;
}










































eErrorCode StdFileIO::ReadSync(void* fileHandle, unsigned int offsetInFileToStartRead, unsigned int numberOfBytesToRead, void* destinationBuffer)
{














	if (TFileReadStream::s_UseMultiStreamFileIO)
	{
		WaitSema(SASS::MSSema);
	}




	static_cast<TFileData*>(fileHandle)->thread = GetThreadId();


	eErrorCode result = Read(fileHandle, READ_SYNC, offsetInFileToStartRead, numberOfBytesToRead, destinationBuffer);






	if (TFileReadStream::s_UseMultiStreamFileIO)
	{

		if (result == SUCCESS)
		{



			SignalSema(SASS::MSSema);








			SleepThread();




			WaitSema(SASS::MSSema);


		}
		else
			static_cast<TFileData*>(fileHandle)->thread = -1;

		SignalSema(SASS::MSSema);
	}











	return result;
}













bool StdFileIO::IsBusy(void* fileHandle)
{
	TFileData* pData = static_cast<TFileData*>(fileHandle);
	if (TFileReadStream::s_UseMultiStreamFileIO)
		return (pData->flags & BUSY) != 0;
	return pData->fileReadStruct.status == RAD_READING;



}
