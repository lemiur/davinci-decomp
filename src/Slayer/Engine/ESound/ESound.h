#ifndef ESOUND_H
#define ESOUND_H

class TUpdateThrottle
{
	float m_delaySecs;
	unsigned int m_oldClocks;
public:
	TUpdateThrottle() : m_delaySecs(0.0f), m_oldClocks(0) {}
	void Init(float delaySecs);
	float QueryElapsed();
};
class TDuckingControl
{
	unsigned int m_duckMask;
	float m_intendedDuckVolume;
	float m_duration;
	float m_oldDuckVolume;
	float m_duckVolume;
	float m_elapsed;
public:
	TDuckingControl();
	void Set(unsigned int mask, float volume, float duration);
	void Update(float elapsed);
	float GetVolume(unsigned int mask);
};
#include "StdMathMatrix.h"
#include "GenSound.h"
#include "StdDynArray.h"
class TSoundManager : public TSoundInterface
{
public:
	class TLooping
	{
	public:
		int sound;
		void* sample;
		TSoundParams params;
		unsigned int slot;
		unsigned int loopCount;
		TLooping() : sound(0), sample(0), slot(1), loopCount(0) {}
	};
	TArray<CSoundBuffer*> g_dSoundBuffers;
	unsigned int m_updateCount;
	TUpdateThrottle m_throttle;
	TArray<CSample*> g_dSamples;
	int g_iMaxSoundBuffers;
	bool g_bLock;
	bool g_bSoundOn;
	bool g_displayedSlotWarning;
	bool g_bInitialized;
	void* g_pMainWindow;
	CSoundListener* g_pListener;
	CTimeStamp g_bUpdate;
	TAudioReverbParams g_currentReverbParams;
	TArray<TLooping> dLooping;
	TSoundManager(const TString&, bool systemEnabled, const TString*, int, void* pWindow);

	virtual ~TSoundManager();
	virtual void SetPositionUpdateRoutine(bool (*cbfn)(int, TVector&, TVector&));
	virtual void QuerySystemMemory_Sound(int& bytes, int& count);
	virtual void QuerySystemMemory_Music(int& bytes);
	virtual void Debug_QueryActiveSounds(TArray<TDebugSoundInfo>& dList);
	virtual void SetCollisionTree(TCollisionInterface* pData);
	virtual bool UpdateStatus(const TMatrix4* pCamera, float elapsed);
	virtual int Play(void* sample, const TSoundParams& params, unsigned int slot);
	virtual bool Stop(int handle, float fFadeOutTime);
	virtual void PlayPrepared(void* buffer, const TSoundParams& params);
	virtual void StopPrepared(void* buffer);
	virtual void FreePrepared(void* buffer);
	virtual bool SetVolume(int sample, float volume);
	virtual bool SetPitch(int sample, float pitch);
	virtual bool GetVolume(int sample, float& volume);
	virtual bool GetPitch(int sample, float& pitch);
	virtual void Set3DPosition(int sample, TVector& v);
	virtual bool SamplePause(int sample, bool On);
	virtual bool IsSamplePause(int sample);
	virtual bool IsSoundPlaying(int handle);
	virtual bool IsSoundPending(int handle);
	virtual bool IsSoundEnabled();
	virtual float GetSoundTotalLength(int sample);
	virtual float GetSampleTotalLength(void* sample);
	virtual float GetSoundPosition(int sample);
	virtual void SetMasterVolume(float volume);
	virtual void Pause(bool On);
	virtual bool IsPause();
	virtual void StopAll();
	virtual void StopAllSfx();
	virtual void KillAll();
	virtual void* PrepareSample(void* pMemory, unsigned int size, const TSoundParams& params, unsigned int slot, void* useSample);
	virtual bool FreeSample(void* handle, bool freeResourceMemory);
	virtual void SetMusicVolume(float m_fVolume);
	virtual void SetSFXVolume(float m_fVolume);
	virtual void SetVoiceVolume(float m_fVolume);
	virtual void SetDucking(unsigned int mask, float volume, float duration);
	virtual float GetMusicVolume();
	virtual float GetSFXVolume();
	virtual float GetVoiceVolume();
	virtual bool GetLockStatus();
	virtual bool LockSounds(bool bLock);
	virtual void SetHeadphones(bool);
	virtual void SetCompensation(bool bEnable);
	virtual bool FreezeSound(int handle, bool bEnable);
	virtual bool FreezeAll(bool bEnable, bool bFreezeMusic);
	virtual bool GetWaveInfo(unsigned int waveId, TWaveInfo& info);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool DeleteSample(void* handle);
	virtual CSoundBuffer* CreateSoundBuffer(void* sample, const TSoundParams& params, unsigned int) = 0;
	virtual int Start(void* sample, const TSoundParams& params, unsigned int slot);
	virtual bool Kill(int handle, char*, int);












	virtual void QuickShutdown() { }








	virtual void* CreateTTS(localization::TText); // NONMATCHING: needs localization::TText definition in the localization header
	virtual void* CookSample(void*, unsigned int, const TFileName&, int, const char*) { return 0; }
	virtual void* CookRawSample(void*, void*, unsigned int) { return 0; }








	virtual int DataStreamOpen(const char*, unsigned int, void*, unsigned int, unsigned int) { return -1; }



	virtual void DataStreamClose(int) { }
	virtual void DataStreamRequestBlock(int) { }
	virtual int DataStreamGetCurrentBlock() { return -1; }
	CSoundBuffer* FindSoundBuffer(int handle)
	{
		if (!handle) return 0;
		CSoundBuffer* result = 0;
		for (int i = 0, count = g_dSoundBuffers.Length(); i < count; i++)
		{
			CSoundBuffer* pBuffer = g_dSoundBuffers[i];
			if (handle == pBuffer->m_iUniqueHandle)
			{
				result = pBuffer;
				break;
			}
		}
		return result;
	}
	virtual void SubmitPrepared() { }
	virtual void MakeEmtpySlot(unsigned int slot);
	virtual bool CleanUpSample(void* sample, const TSoundParams& params, unsigned int slot);

	TLooping& AddLooping()
	{
		dLooping.Add(TLooping());
		return dLooping.Back();
	}






	virtual bool IsSoundBlockingFileIO() { return false; }


	static float g_fMasterVolume;
	static float g_fMusicVolume;
	static float g_fVoiceVolume;
	static float g_fSFXVolume;
	static float g_fStartLevelVolumeRamp;
	static bool g_bPause;
	static bool g_bCameraValid;
	static bool g_bCompensation;
	static TCollisionInterface* g_pCollisionTree;
	static bool (*g_PositionUpdater)(int, TVector&, TVector&);
	static TDuckingControl g_duckingControl;
	static TMatrix4 g_camera;












	virtual void* GetSoundCallBack() { return 0; }




	virtual void SetReverb(TAudioReverbParams&) { }







	virtual void SetMovieMode(bool) { }
};
#endif
