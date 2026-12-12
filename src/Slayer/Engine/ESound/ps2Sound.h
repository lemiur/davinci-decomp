#ifndef PS2SOUND_H
#define PS2SOUND_H

#include "ESound.h"
#include <sound.h>

// SASS.cpp still has signed local prototypes for these driver calls.
extern "C"
{
	void SOUND_InitCD(unsigned int type);
	int SOUND_SetMaxStreamLimit(unsigned int limit);
	int SOUND_AllocateStreamBuffer(int strm, unsigned int spuaddr, unsigned int size);
}

class TEInterface;
extern TEInterface* gI;
extern const TVector g_vY;
// Replace with engine->pSound when TEInterface is available.
TSoundInterface* GetSoundInterface(TEInterface* engine);
const int SPU_CHANNELS = 48;
const int SPU_MAX_VOLUME = 0x3fff;

class TStreamPosTracker
{
public:
	TStreamPosTracker() : m_count(0), m_last(0), m_position(0) { m_elapsed = m_startElapsed = 0.0f; }
	int m_count;
	unsigned int m_last;
	unsigned int m_position;
	float m_elapsed;
	float m_startElapsed;

	void Update(float elapsed)
	{
		if (m_startElapsed == 0.0f)
			m_startElapsed = elapsed;
		m_elapsed = elapsed;
	}

	float GetPosition(float length) const
	{
		return m_startElapsed == 0.0f ? 0.0f : 0.15f + (m_elapsed - m_startElapsed);
	}
};

class CSoundBufferPS2 : public CSoundBuffer
{
public:
	CSoundBufferPS2(CSample* sample) : CSoundBuffer(sample), m_channel(-1) {}
	virtual ~CSoundBufferPS2();
	virtual bool CreateSoundBuffer();
	virtual void ReleaseSoundBuffer();
	virtual float GetPosition();
	virtual bool GetStatus();
	virtual bool Play();
	virtual void Commit();
	virtual void Stop();
	virtual bool Freeze(bool bFreeze);
	virtual TString QueryDebugInfo();
	virtual unsigned int GetSoundBufferFlags();
	int m_channel;

	static bool IsValidChannel(int channel)
	{
		bool valid = channel >= 0;
		if (valid)
			valid = channel < SPU_CHANNELS;
		return valid;
	}
	float GetVolume()
	{
		return m_bPause || m_bFreezed ? 0.0f : m_Fader.m_fVolumeFactor * (0.01f * m_fVolume * GetMasterVolume());
	}
};

class CMusicBufferPS2 : public CSoundBufferPS2
{
public:
	CMusicBufferPS2(CSample* sample) : CSoundBufferPS2(sample), m_stream(-1) {}
	virtual ~CMusicBufferPS2();
	virtual float GetPosition();
	virtual bool GetStatus();
	virtual bool Play();
	virtual void Commit();
	virtual void Stop();
	virtual bool Freeze(bool bFreeze);
	virtual TString QueryDebugInfo();
	TStreamPosTracker tracker;
	int m_stream;

	void SetVolume(int volume)
	{
		SOUND_SetChannelVolumeSmooth(m_channel, volume, 0);
		SOUND_SetChannelVolumeSmooth(m_channel + 1, 0, volume);
	}
};

class CSoundBufferPS23D : public CSoundBufferPS2, public CSoundBuffer3D
{
public:
	CSoundBufferPS23D(CSample* sample, TVector pos, int posId, float minRadius, float maxRadius, float obstruction, const TSoundSourceI3D& source)
		: CSoundBufferPS2(sample), CSoundBuffer3D(sample, pos, posId, minRadius, maxRadius, obstruction, source), m_angle(0), m_bPhase(false) { m_l = m_r = 0.9f; }
	virtual ~CSoundBufferPS23D();
	virtual bool CreateSoundBuffer();
	virtual void Set3DPosition(TVector& v);
	virtual bool GetStatus();
	virtual float GetDistanceSquaredToListener(TVector& listenerPos);
	virtual bool Play();
	virtual void Commit();
	virtual TString QueryDebugInfo();
	virtual unsigned int GetSoundBufferFlags();
	virtual int ComputeDBVolume(float fVolume, float fader, bool);
	unsigned int m_angle;
	bool m_bPhase;
	float m_l;
	float m_r;
};

class CDialogBufferPS23D : public CSoundBufferPS23D
{
public:
	CDialogBufferPS23D(CSample* sample, TVector pos, int posId, float minRadius, float maxRadius, float obstruction, const TSoundSourceI3D& source)
		: CSoundBufferPS23D(sample, pos, posId, minRadius, maxRadius, obstruction, source), m_stream(-1) {}
	virtual ~CDialogBufferPS23D();
	virtual float GetPosition();
	virtual bool GetStatus();
	virtual bool Play();
	virtual void Stop();
	virtual TString QueryDebugInfo();
	TStreamPosTracker tracker;
	int m_stream;
};

class CSoundListenerPS2 : public CSoundListener
{
public:
	virtual ~CSoundListenerPS2();
	virtual void CreateListener();
	virtual void Commit();
};

class TPS2SoundManager : public TSoundManager
{
public:
	virtual ~TPS2SoundManager();
	virtual bool UpdateStatus(const TMatrix4* pCamera, float elapsed);
	virtual int DataStreamOpen(const char*, unsigned int, void*, unsigned int, unsigned int);
	virtual void DataStreamClose(int);
	virtual void DataStreamRequestBlock(int);
	virtual int DataStreamGetCurrentBlock();
	virtual bool IsSoundBlockingFileIO();
	virtual void KillAll();
	virtual void* CookSample(void* pMemory, unsigned int size, const TFileName& name, int offset, const char* subName);
	virtual void SetReverb(TAudioReverbParams& params);
	virtual void SetMovieMode(bool bOn);
	virtual bool Init();
	virtual bool Shutdown();
	virtual CSoundBuffer* CreateSoundBuffer(void* sample, const TSoundParams& params, unsigned int);
	virtual void SubmitPrepared();
	virtual void ServeStreams(float);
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
	TPS2SoundManager(const TString& soundFXDirectory, bool systemEnabled, const TString* pSoundDevice, int numChannels, void* pWindow);
};

#endif
