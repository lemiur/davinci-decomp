#include "StdFileIOPS2.h"
#include <kernel.h>
#include <string.h>
#include <sound.h>
#include <rad_iop.h>








































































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
		volatile unsigned int flags; // volatile: LoadCompletionCallback clears kPending from the sound thread.
		SOUND_FILE_INFO info;
		RAD_IOP_ASYNC_OPEN_DATA fileOpenStruct;
		RAD_IOP_ASYNC_READ_DATA fileReadStruct;
	};

	enum { kPending = 2, OPEN = 4, MAX_STREAMS = 9 };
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
		return kSuccess;
	}

	static inline eErrorCode StartRead(TFileData* pData, int index)
	{

		int file = SASS::GetFirstDataFile() + index;
		unsigned int stream = SASS::GetFirstDataStream() + index;
		SOUND_SetFileOffsetAndPlaySize(file, pData->offset, pData->size);
		if (SOUND_LoadFile(126, stream, file, (unsigned int)pData->pDest) != stream)
			return IO_ERROR;
		pData->flags |= kPending;
		if (!FlushCommands())
		{
			pData->flags &= ~kPending;
			return IO_ERROR;
		}
		return kSuccess;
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








	pData->flags &= ~kPending;


	if (pData->readType == kSync)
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


	return kSuccess;
}










eErrorCode StdFileIO::Update(float deltaTime)
{



	if (TFileReadStream::s_UseMultiStreamFileIO)
	{

		if (SASS::Update(s_hSASSClient, deltaTime))
			return IO_ERROR;
	}



























	return kSuccess;
}


eErrorCode StdFileIO::Terminate()
{














	return SASS::Terminate(s_hSASSClient) ? IO_ERROR : kSuccess;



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



	return kSuccess;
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


		while (pData->flags & kPending) {}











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

			return kSuccess;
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

			return kSuccess;
		}

		pData->fileReadStruct.offset = offsetInFileToStartRead;
		pData->fileReadStruct.bytes_to_read = numberOfBytesToRead;
		pData->fileReadStruct.dest = destinationBuffer;
		pData->fileReadStruct.file_handle = pData->fileOpenStruct.file_handle;
		pData->fileReadStruct.callback = 0;

		RAD_IOPQueueAsyncReadAtTop(&pData->fileReadStruct);

		if (type == kSync)
		{
			while (pData->fileReadStruct.status < RAD_COMPLETE) {}

			if (pData->fileReadStruct.status == RAD_ERROR)
			{

				return IO_ERROR;
			}
		}

		return kSuccess;
	}


}







eErrorCode StdFileIO::ReadAsync(void* fileHandle, unsigned int offsetInFileToStartRead, unsigned int numberOfBytesToRead, void* destinationBuffer)
{



	if (TFileReadStream::s_UseMultiStreamFileIO)
	{
		WaitSema(SASS::MSSema);
	}


	eErrorCode result = Read(fileHandle, kAsync, offsetInFileToStartRead, numberOfBytesToRead, destinationBuffer);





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


	eErrorCode result = Read(fileHandle, kSync, offsetInFileToStartRead, numberOfBytesToRead, destinationBuffer);






	if (TFileReadStream::s_UseMultiStreamFileIO)
	{

		if (result == kSuccess)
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
		return (pData->flags & kPending) != 0;
	return pData->fileReadStruct.status == RAD_READING;



}
