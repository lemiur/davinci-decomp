#ifndef EGLOBALSOUND_H
#define EGLOBALSOUND_H
#include "StdMathVector.h"
#include "StdDynArray.h"
#include "StdString.h"
class TAudioReverbParams
{
public:
	int m_type;
	float m_volume;
	float m_delay;
	float m_feedback;

	char* GetReverbName();
	TAudioReverbParams() : m_type(0), m_volume(0.1f), m_delay(0.1f), m_feedback(0.1f) {}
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


namespace localization { class TText; }
class TVector;

class TCollisionInterface;
class TMatrix4;

class TFileName;






class TDebugSoundInfo
{
public:
	TString info;
	unsigned char alpha;
};

class TWaveInfo
{
public:
	float m_duration;
	bool m_bStreaming;
	unsigned int m_memorySize;
	unsigned int m_numChannels;
	unsigned int m_sampleRate;
};












































































































































class TSoundSourceI3D
{
public:
	float Direct;
	float DirectHF;
	float Room;
	float RoomHF;
	float RoomRolloffFactor;
	float OcclusionHF;
	float OcclusionLFRatio;
	float ObstructionHF;
	float ObstructionLFRatio;
	TSoundSourceI3D()
	{
		Direct = 100.0f;
		DirectHF = 100.0f;
		Room = 96.0f;
		RoomHF = 100.0f;
		RoomRolloffFactor = 0.2f;
		ObstructionHF = 0.0f;
		ObstructionLFRatio = 0.15f;
		OcclusionHF = 0.0f;
		OcclusionLFRatio = 0.15f;
	}

};























class TSoundParams
{
public:
	bool useDefault;
	float eventSoundRadius;
	bool pause;
	float pan;
	int loopCount;
	float volume;
	float pitch;
	float range;
	float minRange;
	float obstructionRange;
	TVector position;
	TVector positionOffset;
	int objectID;
	int sectorBinded;
	int offsetMS;
	bool is2D;
	float fadeInDuration;
	float fadeOutDuration;
	bool disableDrop;
	float bNoDuplicateLimit;
	TSoundSourceI3D I3DSource;
	TSoundParams();
};






// inline TSoundParams::TSoundParams() // NONMATCHING: inlining the default constructor loses the call at 004e738c in TSoundManager::Play
// {
// 	useDefault = true;
// 	eventSoundRadius = 0.0f;
// 	pause = false;
// 	pan = 0.0f;
// 	loopCount = 1;
// 	volume = 100.0f;
// 	pitch = 1.0f;

// 	range = 0.0f;
// 	minRange = 0.0f;
// 	obstructionRange = 0.0f;

// 	position.Set(0.0f, 0.0f, 0.0f);
// 	objectID = 0;

// 	sectorBinded = -1;
// 	offsetMS = 0;

// 	fadeInDuration = 0.0f;
// 	fadeOutDuration = 0.0f;

// 	is2D = true;

// 	disableDrop = false;

// 	bNoDuplicateLimit = 0.0f;
// }
















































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

#endif
