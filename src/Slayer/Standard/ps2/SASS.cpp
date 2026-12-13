#include "sass.h"
#include <sound.h>

extern "C"
{
	int ChangeThreadPriority(int thread, int priority);
	int SOUND_InitIOP();
	void SOUND_InitSPU();
	void SOUND_InitCD(int mode);
	void SOUND_InitStreamData(int first, int count, int size);
	int SOUND_SetMaxStreamLimit(int count);
	int SOUND_AllocateStreamBuffer(int stream, int channels, int size);
	int SOUND_InitFastLoad(int priority, void* stack, int size);
	int SOUND_SetFastLoadMode(int mode);
	int SOUND_CloseFastLoad();
	int SOUND_MemAllocClose();
	int FlushIOPCommand(int type);
}

namespace SASS
{
struct SassConfig
{
	bool cooperative_audio;
	int first_audio_stream;
	int last_audio_stream;
	int first_data_stream;
	int last_data_stream;
	int first_audio_file;
	int last_audio_file;
	int first_data_file;
	int last_data_file;
};

Semaphore MSSema;
static int s_clientCount;
static unsigned char s_stackBuffer[4096];
static SassConfig s_sassConfig = { false, 0, 11, 12, 14, 0, 99, 100, 102 };



















































































int GetFirstDataStream()
{
	return s_sassConfig.first_data_stream;
}

int GetLastDataStream()
{
	return s_sassConfig.last_data_stream;
}

int GetDataStreamCount()
{
	return GetLastDataStream() - GetFirstDataStream() + 1;
}































int GetFirstDataFile()
{
	return s_sassConfig.first_data_file;
}













void InitConfig(bool bCooperativeAudio)
{
	s_sassConfig.cooperative_audio = bCooperativeAudio;


	if (bCooperativeAudio)
	{
		s_sassConfig.first_audio_stream = 0;
		s_sassConfig.last_audio_stream = 11;
		s_sassConfig.first_data_stream = 13;
		s_sassConfig.last_data_stream = 15;
		s_sassConfig.first_audio_file = 0;
		s_sassConfig.last_audio_file = 23;
		s_sassConfig.first_data_file = 24;
		s_sassConfig.last_data_file = 27;
	}
	else

	{
		s_sassConfig.first_audio_stream = 0;
		s_sassConfig.last_audio_stream = 11;
		s_sassConfig.first_data_stream = 12;
		s_sassConfig.last_data_stream = 14;
		s_sassConfig.first_audio_file = 0;
		s_sassConfig.last_audio_file = 99;
		s_sassConfig.first_data_file = 100;
		s_sassConfig.last_data_file = 199;
	}
}

eErrorCode Init(void*& hClient, bool bCoop)
{



	hClient = 0;


	if (!s_clientCount)
	{
		s_clientCount = 1;




		InitConfig(bCoop);


		if (s_sassConfig.cooperative_audio)
		{




			if (SOUND_InitIOP() < 0)
			{

				return IO_ERROR;
			}


			SOUND_InitSPU();





			SOUND_InitCD(2);



			SOUND_InitStreamData(0, s_sassConfig.last_data_file - s_sassConfig.first_audio_file + 1, 1024);
		}




		if (SOUND_SetMaxStreamLimit(s_sassConfig.last_data_stream - s_sassConfig.first_audio_stream + 1) == -1)
		{

			return IO_ERROR;
		}


		for (int i = GetFirstDataStream(); i <= GetLastDataStream(); ++i)
		{
			if (SOUND_AllocateStreamBuffer(i, 1, 128 * 1024))
			{

				return IO_ERROR;
			}
		}


		if (ChangeThreadPriority(GetThreadId(), 10) == -1)
		{

			return IO_ERROR;
		}



		if (SOUND_InitFastLoad(8, s_stackBuffer, sizeof(s_stackBuffer)))
		{

			return IO_ERROR;
		}


		if (SOUND_SetFastLoadMode(1))
		{

			return IO_ERROR;
		}


		if (SOUND_FlushIOPCommand(0) == -1)
		{

			return IO_ERROR;
		}
	}







	hClient = (void*)s_clientCount;


	return kSuccess;
}

eErrorCode Update(void* hClient, float deltaTime)
{
	static float totalTime;
	if ((int)hClient != 1)
	{

		return kSuccess;
	}








	if (deltaTime < 0.001f)
	{
		deltaTime = 1.0f / 59.97f;
	}


	totalTime += deltaTime;




	if (totalTime >= 1.0f / 59.97f - 0.001f)
	{


		WaitSema(MSSema);



















		SignalSema(MSSema);


		totalTime = 0.0f;
	}




	return kSuccess;
}

eErrorCode Terminate(void*& hClient)
{



	hClient = 0;





	if (s_clientCount == 1)
	{












		s_clientCount = 0;
		SOUND_SetFastLoadCallback(0);


		if (SOUND_SetFastLoadMode(0) == -1)
		{

			return IO_ERROR;
		}


		if (SOUND_CloseFastLoad() == -1)
		{

			return IO_ERROR;
		}













		if (s_sassConfig.cooperative_audio)
		{


			if (SOUND_SetMaxStreamLimit(0) == -1)
			{

				return IO_ERROR;
			}


			if (SOUND_MemAllocClose() == -1)
			{

				return IO_ERROR;
			}
		}


		if (FlushIOPCommand(0) == -1)
		{

			return IO_ERROR;
		}
	}





	return kSuccess;
}
}
