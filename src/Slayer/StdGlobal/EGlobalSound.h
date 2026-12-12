#ifndef EGLOBALSOUND_H
#define EGLOBALSOUND_H

extern char* g_pPS2ReverbPresets[];

class TAudioReverbParams
{
public:
	int m_type;
	float m_volume;
	float m_delay;
	float m_feedback;

	char* GetReverbName();
};

class TPhonemeWord
{
public:
	unsigned short startTime;
	unsigned short finishTime;
};

class TPhoneme
{
public:
	unsigned short time;
	union
	{
		struct
		{
			unsigned char m_viseme;
			unsigned char m_energy;
		};
		unsigned short unicodePhoneme;
	};
};

// Packed stream of counted word and phoneme arrays.
class TPhonemeData
{
public:
	void* GetDataStart();
	TPhonemeWord* GetWord(unsigned short index);
	TPhoneme* GetPhoneme(unsigned short index);

	unsigned short GetPhonemeOffset() { return sizeof(unsigned short) + sizeof(TPhonemeWord) * GetWordCount(); }
	unsigned short GetWordCount() { return *static_cast<unsigned short*>(GetDataStart()); }
};

template<class T> class TArray;
namespace localization { class TText; }
class TVector;
class TDebugSoundInfo;
class TCollisionInterface;
class TMatrix4;
class TSoundParams;
class TFileName;
class TWaveInfo;

class TSoundInterface
{
public:
































































































































































































































































































































	virtual ~TSoundInterface() {}
	virtual void QuickShutdown() = 0;
	virtual void SetPositionUpdateRoutine(bool (*cbfn)(int, TVector&, TVector&)) = 0;
	virtual void QuerySystemMemory_Sound(int& bytes, int& count) = 0;
	virtual void QuerySystemMemory_Music(int& bytes) = 0;
	virtual void Debug_QueryActiveSounds(TArray<TDebugSoundInfo>& dList) = 0;
	virtual void SetCollisionTree(TCollisionInterface* pData) = 0;
	virtual bool UpdateStatus(const TMatrix4* pCamera, float elapsed) = 0;
	virtual int DataStreamOpen(const char*, unsigned int, void*, unsigned int, unsigned int) = 0;
	virtual void DataStreamClose(int) = 0;
	virtual void DataStreamRequestBlock(int) = 0;
	virtual int DataStreamGetCurrentBlock() = 0;
	virtual int Play(void* sample, const TSoundParams& params, unsigned int slot) = 0;
	virtual bool Stop(int handle, float fFadeOutTime) = 0;
	virtual void PlayPrepared(void* buffer, const TSoundParams& params) = 0;
	virtual void StopPrepared(void* buffer) = 0;
	virtual void FreePrepared(void* buffer) = 0;
	virtual bool SetVolume(int sample, float volume) = 0;
	virtual bool SetPitch(int sample, float pitch) = 0;
	virtual bool GetVolume(int sample, float& volume) = 0;
	virtual bool GetPitch(int sample, float& pitch) = 0;
	virtual void Set3DPosition(int sample, TVector& v) = 0;
	virtual bool SamplePause(int sample, bool On) = 0;
	virtual bool IsSamplePause(int sample) = 0;
	virtual bool IsSoundPlaying(int handle) = 0;
	virtual bool IsSoundPending(int handle) = 0;
	virtual bool IsSoundEnabled() = 0;
	virtual bool IsSoundBlockingFileIO() = 0;
	virtual float GetSoundTotalLength(int sample) = 0;
	virtual float GetSampleTotalLength(void* sample) = 0;
	virtual float GetSoundPosition(int sample) = 0;
	virtual void SetMasterVolume(float volume) = 0;
	virtual void Pause(bool On) = 0;
	virtual bool IsPause() = 0;
	virtual void StopAll() = 0;
	virtual void StopAllSfx() = 0;
	virtual void KillAll() = 0;
	virtual void* CreateTTS(localization::TText) = 0;

























	virtual void* CookSample(void*, unsigned int, const TFileName&, int, const char*) { return 0; }
	virtual void* CookRawSample(void*, void*, unsigned int) { return 0; }
	virtual void* PrepareSample(void*, unsigned int, const TSoundParams&, unsigned int, void*) { return 0; }
	virtual bool FreeSample(void*, bool) { return true; }
	virtual void SetMusicVolume(float m_fVolume) = 0;
	virtual void SetSFXVolume(float m_fVolume) = 0;
	virtual void SetVoiceVolume(float m_fVolume) = 0;
	virtual void SetDucking(unsigned int mask, float volume, float duration) = 0;
	virtual float GetMusicVolume() = 0;
	virtual float GetSFXVolume() = 0;
	virtual float GetVoiceVolume() = 0;
	virtual void* GetSoundCallBack() = 0;
	virtual bool GetLockStatus() = 0;
	virtual bool LockSounds(bool bLock) = 0;
	virtual void SetReverb(TAudioReverbParams&) = 0;
	virtual void SetHeadphones(bool) = 0;
	virtual void SetCompensation(bool bEnable) = 0;
	virtual bool FreezeSound(int handle, bool bEnable) = 0;
	virtual bool FreezeAll(bool bEnable, bool bFreezeMusic) = 0;
	virtual bool GetWaveInfo(unsigned int waveId, TWaveInfo& info) = 0;
	virtual void SetMovieMode(bool) = 0;
};

class TString;
class CSoundBuffer;

class TSoundManager : public TSoundInterface
{
public:
	virtual ~TSoundManager();
	virtual void QuickShutdown();
	virtual void SetPositionUpdateRoutine(bool (*cbfn)(int, TVector&, TVector&));
	virtual void QuerySystemMemory_Sound(int& bytes, int& count);
	virtual void QuerySystemMemory_Music(int& bytes);
	virtual void Debug_QueryActiveSounds(TArray<TDebugSoundInfo>& dList);
	virtual void SetCollisionTree(TCollisionInterface* pData);
	virtual bool UpdateStatus(const TMatrix4* pCamera, float elapsed);
	virtual int DataStreamOpen(const char*, unsigned int, void*, unsigned int, unsigned int);
	virtual void DataStreamClose(int);
	virtual void DataStreamRequestBlock(int);
	virtual int DataStreamGetCurrentBlock();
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
	virtual bool IsSoundBlockingFileIO();
	virtual float GetSoundTotalLength(int sample);
	virtual float GetSampleTotalLength(void* sample);
	virtual float GetSoundPosition(int sample);
	virtual void SetMasterVolume(float volume);
	virtual void Pause(bool On);
	virtual bool IsPause();
	virtual void StopAll();
	virtual void StopAllSfx();
	virtual void KillAll();
	virtual void* CreateTTS(localization::TText);
	virtual void* CookSample(void*, unsigned int, const TFileName&, int, const char*);
	virtual void* CookRawSample(void*, void*, unsigned int);
	virtual void* PrepareSample(void*, unsigned int, const TSoundParams&, unsigned int, void*);
	virtual bool FreeSample(void*, bool);
	virtual void SetMusicVolume(float m_fVolume);
	virtual void SetSFXVolume(float m_fVolume);
	virtual void SetVoiceVolume(float m_fVolume);
	virtual void SetDucking(unsigned int mask, float volume, float duration);
	virtual float GetMusicVolume();
	virtual float GetSFXVolume();
	virtual float GetVoiceVolume();
	virtual void* GetSoundCallBack();
	virtual bool GetLockStatus();
	virtual bool LockSounds(bool bLock);
	virtual void SetReverb(TAudioReverbParams&);
	virtual void SetHeadphones(bool);
	virtual void SetCompensation(bool bEnable);
	virtual bool FreezeSound(int handle, bool bEnable);
	virtual bool FreezeAll(bool bEnable, bool bFreezeMusic);
	virtual bool GetWaveInfo(unsigned int waveId, TWaveInfo& info);
	virtual void SetMovieMode(bool);
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool DeleteSample(void* handle);
	virtual CSoundBuffer* CreateSoundBuffer(void* sample, const TSoundParams& params, unsigned int) = 0;
	virtual int Start(void* sample, const TSoundParams& params, unsigned int slot);
	virtual bool Kill(int handle, char*, int);
	virtual void SubmitPrepared();
	virtual void MakeEmtpySlot(unsigned int slot);
	virtual bool CleanUpSample(void* sample, const TSoundParams& params, unsigned int slot);

private:
	unsigned char unk4[0x5c]; // g_dSoundBuffers, m_updateCount, m_throttle, g_dSamples, g_iMaxSoundBuffers, g_bLock, g_bSoundOn, g_displayedSlotWarning, g_bInitialized, g_pMainWindow, g_pListener, g_bUpdate, g_currentReverbParams, dLooping
};

class TPS2SoundManager : public TSoundManager
{
public:
	TPS2SoundManager(const TString& soundFXDirectory, bool systemEnabled, const TString* pSoundDevice, int numChannels, void* pWindow);
	virtual ~TPS2SoundManager();
	virtual bool UpdateStatus(const TMatrix4* pCamera, float elapsed);
	virtual int DataStreamOpen(const char*, unsigned int, void*, unsigned int, unsigned int);
	virtual void DataStreamClose(int);
	virtual void DataStreamRequestBlock(int);
	virtual int DataStreamGetCurrentBlock();
	virtual bool IsSoundBlockingFileIO();
	virtual void KillAll();
	virtual void* CookSample(void*, unsigned int, const TFileName&, int, const char*);
	virtual void SetReverb(TAudioReverbParams&);
	virtual void SetMovieMode(bool);
	virtual bool Init();
	virtual bool Shutdown();
	virtual CSoundBuffer* CreateSoundBuffer(void* sample, const TSoundParams& params, unsigned int);
	virtual void SubmitPrepared();
	virtual void ServeStreams(float);

private:
	unsigned int m_FXID;
	unsigned int m_FXIDOverflow;
	unsigned int m_FileID;
	unsigned int m_FileIDOverflow;
	unsigned int m_SPUBaseAddress;
	unsigned int m_SPUBaseAddressOverflow;
	unsigned int m_streamAddress;
	unsigned int m_dataBlockSize;
	unsigned int m_numBlocksToLoadEachRead;
	int m_streamBlockLoadRequested;
	int m_streamBlockLoaded;
	bool m_bStreamStarted;
	bool m_bMovieMode;
};

#endif
