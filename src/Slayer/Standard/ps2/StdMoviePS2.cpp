#include "StdMoviePS2.h"
#include "ps2StdFile.h"
#include "stdMemory.h"
#include "stdheap.h"
#include "PS2GlobalVSync.h"
#include "ps2Interrupt.h"
// flags: -inline deferred,auto,level=8,bottomup
// Init expands the later billboard functions while MovieThread calls Terminate.




























































































void InputSetCallback(void (*)());
void StdMoviePlayer_CallbackUpdate();
void MovieThread(void*);
int VsyncHandler();

struct TPreloadedBink
{
	TPreloadedBink* pNext;
	void* pData;
	unsigned int size;
	char name[64];
};

TPreloadedBink* g_pPreloadedList;
BINK* ghBinkFile;
PS2Surface* gpSurface;
PS2Surface* gpBillboardSurface;
qwd128* gpRgb32Buffer;
qwd128* gpBillboardBuffer;
int gMovieCount;
unsigned int gFlags;
bool gAllocatedBuffer;
unsigned int gBinkMemCount;
int gThreadId = -1;
float gNormalMovieVolume = 1.0f;
static TMovieCallbacks s_callbacks;
static unsigned char s_movieThreadStack[4096];

using namespace StdMoviePlayer;

enum { MOVIE_LOOP = 2, MOVIE_BILLBOARD = 4 };

static inline void* FindPreloaded(const char* name)
{
	for (TPreloadedBink* entry = g_pPreloadedList; entry; entry = entry->pNext)
		if (!StrICmp(name, entry->name))
			return entry->pData;
	return 0;
}

static inline void TransferMovie()
{
	gpSurface->SetSource(gpRgb32Buffer);

	PS2Surface* back = g_display.m_backBuffer.m_pSurface;
	if (back)
		gpSurface->ExplicitTransfer(back);
}




















































void* BinkAlloc(unsigned int size)
{
	if (!TIF_Render_Implement::m_DMAPreSetMemory)
	{
		unsigned int* ptr = new unsigned int[size / 4 + 1];

		return ptr;
	}
	else
	{
		unsigned int* ptr = (unsigned int*)(TIF_Render_Implement::m_DMAPreSetMemory + gBinkMemCount);

		gBinkMemCount += size / 16 + 1;

		return ptr;
	}
}


void BinkFree(void* ptr)
{
	if (!TIF_Render_Implement::m_DMAPreSetMemory)
	{
		delete (unsigned int*)ptr; // QUIRK: BinkAlloc uses new[] but BinkFree calls scalar delete.
	}
}





void StdMoviePlayer::SetVolume(float volume)
{
	gNormalMovieVolume = volume;

	int vol = (int)(52000 * volume);

	if (vol < 0) vol = 0;
	if (vol > 65536) vol = 65536;

	if (ghBinkFile)
	{

		BinkSetVolume(ghBinkFile, 0, vol);
		BinkSetVolume(ghBinkFile, 1, vol);
		BinkSetVolume(ghBinkFile, 2, vol);
		BinkSetVolume(ghBinkFile, 3, vol);
		BinkSetVolume(ghBinkFile, 4, vol);
	}
}





























void* StdMoviePlayer::Init(int xOffset, int yOffset, const TFileName& _movieName, void* pDecodingMemory, unsigned int flags, unsigned int ioSize, TMovieCallbacks* pCallbacks)
{


	char* pTerritoryPrefix = "English";



	TFileName movieName;

	unsigned int ioFlags = 0;


	movieName.Set(TString("movies\\%s\\%s.bik", pTerritoryPrefix, _movieName.GetFile()));


	BinkSetMemory(BinkAlloc, BinkFree);

	if (ioSize)
	{
		BinkSetIOSize(ioSize);
		ioFlags |= 0x01000000;
	}


	ioFlags |= 0x08200000;

	if (!(flags & MOVIE_BILLBOARD))
	{
		ioFlags |= 0x80000;
	}

	const char* pMoviePath = movieName.GetFullFilePath();

	if (s_audioTrackId == -1)
	{

		int zero = 0;
		BinkSetSoundTrack(1, &zero);
	}
	else
	{

		BinkSetSoundTrack(1, &s_audioTrackId);
		s_audioTrackId = -1;
	}

	if (flags & MOVIE_BILLBOARD)
	{
		BinkSetSoundTrack(0, 0);
	}
	else
	{
		ioFlags |= 0x4000;

		InputSetCallback(StdMoviePlayer_CallbackUpdate);
	}



	void* preloaded = FindPreloaded(movieName.GetFile());
	if (preloaded)
	{

		ghBinkFile = BinkOpen(preloaded, ioFlags | 0x04000000L);
	}
	else
	{


		TPS2PakFileEntryInfo fileInfo;
		if (!PakFileFind(pMoviePath, fileInfo))
			return 0;

		ghBinkFile = BinkOpen((void*)(fileInfo.lsn + 0x80000000), ioFlags | 0x00800000L);
	}



	if (!ghBinkFile)
	{
		scePrintf("Bink Error: %s\n", BinkGetError());
		return 0;
	}

	SetVolume(gNormalMovieVolume);



	if (flags & MOVIE_BILLBOARD)
	{
		if (ghBinkFile->Width > 64 || ghBinkFile->Height > 64)
		{

			BinkClose(ghBinkFile);
			ghBinkFile = 0;
			scePrintf("Bink movie %s is too big\n", pMoviePath);
			return 0;
		}



		DeleteBillboard();
		CreateBillboard(ghBinkFile->Width, ghBinkFile->Height);
	}



	if (pCallbacks)
	{
		s_callbacks = *pCallbacks;
	}
	else
	{
		s_callbacks.Clear();
	}

	++gMovieCount;

	if (gAllocatedBuffer)
	{
		if (gpRgb32Buffer)
			delete[] gpRgb32Buffer;
	}
	if (pDecodingMemory)
	{
		gpRgb32Buffer = (qwd128*)pDecodingMemory;
		gAllocatedBuffer = false;
	}
	else
	{
		if (!TIF_Render_Implement::m_DMAPreSetMemory)
		{
			gpRgb32Buffer = new qwd128[ghBinkFile->Width * ghBinkFile->Height * 4 / 16];
			gAllocatedBuffer = true;
		}
		else
		{
			gpRgb32Buffer = TIF_Render_Implement::m_DMAPreSetMemory + gBinkMemCount;

			gBinkMemCount += ghBinkFile->Width * ghBinkFile->Height * 4 / 16;

			gAllocatedBuffer = false;
		}
	}

	yOffset += (480 - ghBinkFile->Height) / 2;


	if (gpSurface)
		gpSurface->Delete();



	gpSurface = PS2Surface::Create("movie", 0, 0, 0, 225, ghBinkFile->Width, ghBinkFile->Height,
		0, 0, xOffset, yOffset, -1, ghBinkFile->Height / 4);

















	gFlags = flags;

	if (flags & MOVIE_BILLBOARD)
	{
		CreateBillboard(ghBinkFile->Width, ghBinkFile->Height); // QUIRK: The billboard is created again after the movie surface.
	}



	return ghBinkFile;

}







eStatusCode StdMoviePlayer::Terminate()
{



	if (ghBinkFile) BinkClose(ghBinkFile);
	ghBinkFile = 0;
	--gMovieCount;

	gBinkMemCount = 0;

	sceGsSyncPath(0, 0);

	if (gAllocatedBuffer)
	{
		if (gpRgb32Buffer)
			delete[] gpRgb32Buffer;
		gAllocatedBuffer = false;
	}
	gpRgb32Buffer = 0;


	if (gpSurface)
		gpSurface->Delete();
	gpSurface = 0;

	if (gFlags & MOVIE_BILLBOARD)
		DeleteBillboard();

	s_callbacks.Clear();

	gThreadId = -1;
	gFlags = 0;

	gNormalMovieVolume = 1.0f;

	InputSetCallback(0);








	return MOVIE_OK;

}








eStatusCode StdMoviePlayer::Pause(bool pauseFlg)
{
	BinkPause(ghBinkFile, pauseFlg);
	return MOVIE_OK;
}











eStatusCode StdMoviePlayer::Play()
{


	while (ghBinkFile)
	{
		if (!BinkWait(ghBinkFile))
		{
			BinkDoFrame(ghBinkFile);


			if (!BinkCopyToBuffer(ghBinkFile, gpRgb32Buffer, ghBinkFile->Width * 4, ghBinkFile->Height, 0, 0, 3))
			{



				TransferMovie();




				if (s_callbacks.m_pSubtitles) s_callbacks.m_pSubtitles(ghBinkFile->FrameNum);


				g_HardwareDevice.LoadingScnPresent(false);
			}


			BinkNextFrame(ghBinkFile);
		}



		if (ghBinkFile && ghBinkFile->FrameNum >= ghBinkFile->Frames)
		{
			if (!(gFlags & MOVIE_LOOP))
				break;

			ghBinkFile->FrameNum = 0;
		}



		if (ghBinkFile && s_callbacks.m_pMusic) s_callbacks.m_pMusic(ghBinkFile->FrameNum);
		if (s_callbacks.m_pInput)
		{
			if (!s_callbacks.m_pInput()) break;
		}
	}


	return MOVIE_FINISHED;

}

void StdMoviePlayer_CallbackUpdate()
{
	if (!BinkWait(ghBinkFile))
	{
		BinkDoFrame(ghBinkFile);


		if (!BinkCopyToBuffer(ghBinkFile, gpRgb32Buffer, ghBinkFile->Width * 4, ghBinkFile->Height, 0, 0, 3))
		{



			TransferMovie();




			if (s_callbacks.m_pSubtitles) s_callbacks.m_pSubtitles(ghBinkFile->FrameNum);


			g_HardwareDevice.LoadingScnPresent(false);
		}


		BinkNextFrame(ghBinkFile);
	}



	if (ghBinkFile && s_callbacks.m_pMusic) s_callbacks.m_pMusic(ghBinkFile->FrameNum);

}









eStatusCode StdMoviePlayer::Update(float, bool)
{
	eStatusCode results = MOVIE_OK;

	if (!BinkWait(ghBinkFile))
	{
		BinkDoFrame(ghBinkFile);


		if (!BinkCopyToBuffer(ghBinkFile, gpRgb32Buffer, ghBinkFile->Width * 4, ghBinkFile->Height, 0, 0, 3))
		{







			if (pRender)
			{
				if (gFlags & MOVIE_BILLBOARD)
				{


					int ints = ghBinkFile->Width * ghBinkFile->Height;
					int* pDest = (int*)gpBillboardBuffer;
					int* pSrc = (int*)gpRgb32Buffer;

					for (int i = 0; i < ints; ++i)
						pDest[i] = pSrc[i] | 0xff000000;
				}
				else
				{
					TransferMovie();
				}
			}
		}



		BinkNextFrame(ghBinkFile);
	}


	if (s_callbacks.m_pSubtitles) s_callbacks.m_pSubtitles(ghBinkFile->FrameNum);
	if (s_callbacks.m_pMusic) s_callbacks.m_pMusic(ghBinkFile->FrameNum);

	if (ghBinkFile && ghBinkFile->FrameNum >= ghBinkFile->Frames)
	{
		if (!(gFlags & MOVIE_LOOP))
			results = MOVIE_FINISHED;
		else
			ghBinkFile->FrameNum = 0;
	}

	return results;

}












bool StdMoviePlayer::IsPlaying() {
	return ghBinkFile != 0;



}










eStatusCode StdMoviePlayer::PlayAsync()
{
	ThreadParam threadParam;


	threadParam.status = 16;
	threadParam.entry = MovieThread;
	threadParam.stack = s_movieThreadStack;
	threadParam.stackSize = sizeof(s_movieThreadStack);
	threadParam.gpReg = &_gp;
	threadParam.currentPriority = threadParam.initPriority = 7;


	threadParam.attr = 0;
	threadParam.option = 0;
	threadParam.waitType = 0;
	threadParam.waitId = 0;
	threadParam.wakeupCount = 0;

	gThreadId = CreateThread(&threadParam);
	StartThread(gThreadId, 0);

	return MOVIE_OK;
}









void* StdMoviePlayer::GetDecodeBuffer(bool raw) {
	return raw ? (void*)gpRgb32Buffer : (void*)gpBillboardSurface;


}



bool StdMoviePlayer::CreateBillboard(int width, int height)
{


	gpBillboardBuffer = new qwd128[width * height * 4 / 16];
	gpBillboardSurface = PS2Surface::Create("moviebillboard", gpBillboardBuffer, 0, 0, 33,
		width, height, 0, 0, 0, 0, -1, -1);









	return true;
}



void StdMoviePlayer::DeleteBillboard()
{
	if (gpBillboardSurface)
	{
		gpSurface->Delete(); // QUIRK: The billboard check guards deletion of the main surface.
		gpSurface = 0;
	}

	if (gpBillboardBuffer)
		delete[] gpBillboardBuffer;

	gpBillboardSurface = 0;
	gpBillboardBuffer = 0;

}

void StdMoviePlayer::SetIOP(void* pData)
{






	BinkSetMemory(Heap_Alloc, Heap_Free);



	if (RAD_IOPStartUp(8, -1, pData, 1))
	{


		RAD_IOPHardwareVolumes(0, 16383, 16383, 32767, 32767);
		RAD_IOPHardwareVolumes(1, 16383, 16383, 32767, 32767);
		BinkSetSoundSystem(BinkOpenRAD_IOP, 0);
	}

}


void StdMoviePlayer::ShutDownIOP() {
	RAD_IOPShutDown();

}









void MovieThread(void*) // NONMATCHING: needs TPS2Interrupt::m_Flags in ps2Interrupt.h
{


	int vsyncId = PS2VSyncMgr::SetCallback(VsyncHandler);
	PS2VSyncMgr::EnableCallback(vsyncId);

	while (ghBinkFile)
	{


		SetMovieInterruptFlag(true);
		if (!BinkWait(ghBinkFile))
		{
			BinkDoFrame(ghBinkFile);


			if (!BinkCopyToBuffer(ghBinkFile, gpRgb32Buffer, ghBinkFile->Width * 4, ghBinkFile->Height, 0, 0, 3))
			{



				TransferMovie();



				if (s_callbacks.m_pSubtitles) s_callbacks.m_pSubtitles(ghBinkFile->FrameNum);


				g_HardwareDevice.LoadingScnPresent(false);



				if (ghBinkFile->FrameNum >= ghBinkFile->Frames)
				{
					if (!(gFlags & MOVIE_LOOP))
						break;

					ghBinkFile->FrameNum = 0;
				}
			}

			BinkNextFrame(ghBinkFile);
		}



		if (ghBinkFile && s_callbacks.m_pMusic) s_callbacks.m_pMusic(ghBinkFile->FrameNum);
		if (s_callbacks.m_pInput)
		{
			if (!s_callbacks.m_pInput())
				break;
		}

		SetMovieInterruptFlag(false);
		TThreadManager::SleepOurThread(gThreadId, 0);

	}

	SetMovieInterruptFlag(false);
	Terminate();
	PS2VSyncMgr::RemoveCallback(vsyncId);
	TThreadManager::WakeupMainThread(0);
	ExitDeleteThread();

}








int VsyncHandler()
{
	ThreadParam tp;



	iReferThreadStatus(gThreadId, &tp);
	if (tp.status == 4)
		iWakeupThread(gThreadId);

	return 0;
}
