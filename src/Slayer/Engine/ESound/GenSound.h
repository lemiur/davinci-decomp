#ifndef GENSOUND_H
#define GENSOUND_H

#include "Sample.h"
#include "StdMathVector.h"

class CTimeStamp
{
public:
	CTimeStamp() { m_iFrequency = 10; m_iCount = 10; m_bValue = true; }
	int m_iCount;
	int m_iFrequency;
	bool m_bValue;
	bool Get(bool& value);
};
class CEnvelop
{
public:
	CEnvelop() : m_fOldValue(0.0f), m_fNewValue(0.0f), m_iChangeTime(300), m_iStartTime(0), m_bEnveloped(false) {}
	float m_fOldValue;
	float m_fNewValue;
	int m_iChangeTime;
	int m_iStartTime;
	bool m_bEnveloped;
	float Get();
	void Set(float value);
	int GetElapsed();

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
	TSoundSourceI3D();
};

class CVolumeFader
{
public:
	CVolumeFader() : m_fVolumeFactor(1.0f), m_fVolumeSpeed(0.0f), m_bStopAtZero(false) {}

	float m_fVolumeFactor;
	float m_fVolumeSpeed;
	bool m_bStopAtZero;
	bool IsFadingOut() const { return m_bStopAtZero && m_fVolumeSpeed < 0.0f; }
	void Update(float elapsed)
	{
		m_fVolumeFactor += m_fVolumeSpeed * elapsed;
		if (m_fVolumeFactor > 1.0f)
			m_fVolumeFactor = 1.0f;
		if (m_fVolumeFactor < 0.0f)
			m_fVolumeFactor = 0.0f;
	}
};

class CEnvelopTimer
{
public:
	static unsigned int m_time;
};









































class CSoundBuffer
{
public:
	CSample* m_pSample;
	unsigned int m_iSlot;
	CVolumeFader m_Fader;
	float m_fFadeOut;
	float m_fFadeIn;
	float m_fVolume;
	float m_fPitch;
	float m_fPan;
	unsigned int m_iUniqueHandle;
	int m_iLogVolume;
	unsigned int m_CheckSumm;
	unsigned int m_ticked;
	float m_elapsed;
	bool m_bPause : 1;
	bool m_bLooping : 1;
	bool m_bFreezed : 1;
	bool m_bDisableDrop : 1;
	CSoundBuffer(CSample* pSample);
	virtual ~CSoundBuffer();
	virtual bool CreateSoundBuffer() = 0;
	virtual void ReleaseSoundBuffer() = 0;
	virtual float GetPosition() = 0;




	virtual void Set3DPosition(TVector&) {}
	virtual bool GetStatus() = 0;


	virtual float GetDistanceSquaredToListener(TVector&) { return 0.0f; }
	virtual bool Play() = 0;
	virtual void Commit() = 0;
	virtual void Stop() = 0;
	virtual bool Freeze(bool bFreeze) = 0;
	virtual bool IsPending();
	virtual float GetLength();
	virtual float GetMasterVolume();
	virtual TString QueryDebugInfo();
};

class CSoundBuffer3D
{
public:
	TVector m_position;
	TVector m_velocity;
	int m_positionId;
	float m_fMinRadius;
	float m_fMaxRadius;
	float m_fObstructionRadius;
	CEnvelop m_fObstruction;
	CTimeStamp m_bObstruction;
	CEnvelop m_fOcclusion;
	CTimeStamp m_bOcclusion;
	float m_fAttenuation;
	TSoundSourceI3D m_SoundSource;
	virtual ~CSoundBuffer3D();
	virtual void Commit();
	virtual bool GetStatus();
	float GetOcclusionFactor();
	CSoundBuffer3D(CSample*, const TVector& pos, int posId, float minRad, float maxRad, float obsRange, const TSoundSourceI3D& soundSource);
};





































class CSoundListener
{
public:
	virtual ~CSoundListener()
	{
	}
	virtual void CreateListener() = 0;
	virtual void Commit() = 0;
};

#endif
