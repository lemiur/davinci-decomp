#ifndef STDMOVIEPS2_H
#define STDMOVIEPS2_H

class TFileName;
struct TMovieCallbacks
{
	bool (*m_pSubtitles)(unsigned int);
	bool (*m_pMusic)(unsigned int);
	bool (*m_pInput)();

	void Clear()
	{
		m_pSubtitles = 0;
		m_pMusic = 0;
		m_pInput = 0;
	}
};

namespace StdMoviePlayer
{
	enum eStatusCode { MOVIE_OK, MOVIE_FINISHED };
	void SetVolume(float volume);
	void* Init(int xOffset, int yOffset, const TFileName& _movieName, void* pDecodingMemory, unsigned int flags, unsigned int ioSize, TMovieCallbacks* pCallbacks);
	eStatusCode Terminate();
	eStatusCode Pause(bool pauseFlg);
	eStatusCode Play();
	eStatusCode Update(float, bool);
	bool IsPlaying();
	eStatusCode PlayAsync();
	void* GetDecodeBuffer(bool raw);
	bool CreateBillboard(int width, int height);
	void DeleteBillboard();
	void SetIOP(void* pData);
	void ShutDownIOP();
}
#include <sifdev.h>
#include <eetypes.h>

class qwd128
{
public:
	union
	{
		u_long128 ul128;
		unsigned long ul64[2];
		unsigned int ui32[4];
		float fl32[4];
		unsigned short ui16[8];
	};
};
struct BINK
{
	unsigned int Width, Height, Frames, FrameNum;
	// Later members are not declared yet.
};
struct ThreadParam
{
	int status;
	void (*entry)(void*);
	void* stack;
	int stackSize;
	void* gpReg;
	int initPriority, currentPriority;
	unsigned int attr, option;
	int waitType, waitId, wakeupCount;
};
extern "C"
{
	void BinkSetMemory(void* (*alloc)(unsigned int), void (*free)(void*));
	void BinkSetVolume(BINK*, unsigned int, int);
	void BinkSetIOSize(unsigned int);
	void BinkSetSoundTrack(unsigned int, int*);
	BINK* BinkOpen(const void*, int);
	char* BinkGetError();
	void BinkClose(BINK*);
	int BinkPause(BINK*, int);
	int BinkWait(BINK*);
	int BinkDoFrame(BINK*);
	int BinkCopyToBuffer(BINK*, void*, int, unsigned int, unsigned int, unsigned int, unsigned int);
	void BinkNextFrame(BINK*);
	int RAD_IOPStartUp(int, int, void*, int);
	void RAD_IOPHardwareVolumes(int, int, int, int, int);
	void RAD_IOPShutDown();
	void BinkOpenRAD_IOP();
	void BinkSetSoundSystem(void (*)(), unsigned int);
	int sceGsSyncPath(int, int);
	int CreateThread(ThreadParam*);
	int StartThread(int, void*);
	int iReferThreadStatus(int, ThreadParam*);
	int iWakeupThread(int);
	void ExitDeleteThread();
	extern char _gp;
}

class TIF_Render_Implement
{
public:
	static qwd128* m_DMAPreSetMemory;
	// Other renderer members are not declared yet.
};

class PS2SimpleCacheBuffer;
class PS2SimpleCache
{
public:
	short m_address, m_size;
	unsigned short m_cacheID;
	unsigned char m_cacheStatus, m_managerIndex;
	PS2SimpleCacheBuffer* m_pBuffer;
	PS2SimpleCache* m_pNext;
};

class PS2Surface
{
public:
	static PS2Surface* Create(const char*, const void*, int, unsigned int, unsigned int, unsigned int,
		unsigned int, int, unsigned int, unsigned int, unsigned int, int, int);
	void Delete();
	bool SetExplicitSrcAddress(void*);
	void ExplicitTransfer(PS2Surface*);
	unsigned char unk0[0x30]; // m_desc (PS2SurfaceDesc)
	PS2SimpleCache* m_pVRAMMem;
	PS2SimpleCache** m_ppVRAMMem;
	// Later members are not declared yet.

	void SetSource(void* source)
	{
		if (SetExplicitSrcAddress(source))
			MarkDirty();
	}

	void MarkDirty()
	{
		if (*m_ppVRAMMem)
			(*m_ppVRAMMem)->m_cacheStatus |= 2;
	}
};

class CHardwareRenderDevice
{
public:
	void LoadingScnPresent(bool);
};

namespace TThreadManager
{
	void SleepOurThread(int, unsigned int);
	void WakeupMainThread(unsigned int);
}

extern TIF_Render_Implement* pRender;
extern CHardwareRenderDevice g_HardwareDevice;
extern int s_audioTrackId;
struct _PS2DisplayBuffer
{
	unsigned char unk0[0x10]; // m_dispfb, m_display
	PS2Surface* m_pSurface;
};

class PS2DisplayManager
{
public:
	unsigned char unk0[0xa5d0]; // PS2ViewPortManager base, m_currentMode, m_frameCount, m_halfSizeBuffer, m_doubleBuffer
	_PS2DisplayBuffer m_backBuffer;
	// Later members are not declared yet.
};

extern PS2DisplayManager g_display;
void SetMovieInterruptFlag(bool);
#endif
