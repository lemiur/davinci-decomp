// gensound.cpp -- shared sound buffers and positional audio
#include "ESound.h"
#include "StdFileName.h"
#include "StdMathTrig.h"
#include "StdCollide.h"
#include <stdlib.h>

int g_iUniqueHandle = 1;
unsigned int CEnvelopTimer::m_time;

float TSoundManager::g_fMasterVolume;
float TSoundManager::g_fMusicVolume;
float TSoundManager::g_fVoiceVolume;
float TSoundManager::g_fSFXVolume;
float TSoundManager::g_fStartLevelVolumeRamp;
bool TSoundManager::g_bPause;
bool TSoundManager::g_bCameraValid;
bool TSoundManager::g_bCompensation;
TCollisionInterface* TSoundManager::g_pCollisionTree;
bool (*TSoundManager::g_PositionUpdater)(int, TVector&, TVector&);
TDuckingControl TSoundManager::g_duckingControl;
const unsigned int MUSIC_SLOT = 0x80000040;

bool PlaySound_Start(CSoundBuffer* pSoundBuffer, const TSoundParams& params, int slot);
TMatrix4 TSoundManager::g_camera;

inline int CEnvelop::GetElapsed()
{
	return int(CEnvelopTimer::m_time) - m_iStartTime;
}

static inline float Min(float a, float b)
{
	if (b <= a)
		a = b;
	return a;
}

static inline float Max(float a, float b)
{
	if (a < b)
		a = b;
	return a;
}

static inline bool IsValidSoundBuffer(CSoundBuffer* buffer)
{
	if (!buffer)
		return false;
	if (buffer->m_CheckSumm == 0x534f554e)
		return true;
	return false;
}

static inline float GetAttenuation(const TVector& offset, float minRadius, float maxRadius)
{
	if (!TSoundManager::g_bCameraValid)
		return 0.0f;
	float distance = MSqrt(offset.LengthSquared());
	if (distance > maxRadius)
		return 0.0f;
	if (distance < minRadius)
		return 1.0f;
	return 1.0f - (distance - minRadius) / (maxRadius - minRadius);
}

// Needs the collision interface's virtual trace declaration at slot 11.
bool TraceSoundOcclusion(TCollisionInterface* tree, TCollision& dest, const TVector& listener, const TVector& source);

inline bool CTimeStamp::Get(bool& value)
{
	if (++m_iCount >= m_iFrequency)
	{
		m_iCount = rand() % 2;
		return false;
	}
	value = m_bValue;
	return true;
}






































































































float CEnvelop::Get() // NONMATCHING: interpolation multiply has the floating-point operands reversed
{



	if (m_fOldValue == m_fNewValue)
		return m_fOldValue;





	if (GetElapsed() > m_iChangeTime)
	{

		m_fOldValue = m_fNewValue;
		return m_fOldValue;
	}




	return m_fOldValue + (float(GetElapsed()) / m_iChangeTime) * (m_fNewValue - m_fOldValue);


}






inline void CEnvelop::Set(float value)
{
	if (!m_bEnveloped)
	{
		m_fOldValue = m_fNewValue = value;
		m_bEnveloped = true;
	}
	else if (m_fNewValue != value)
	{
		m_fOldValue = Get();
		m_fNewValue = value;
		m_iStartTime = CEnvelopTimer::m_time;
	}
}





















































CSoundBuffer::CSoundBuffer(CSample* pSample)
{
	m_pSample = pSample;
	m_iSlot = 0;
	m_fVolume = 1.0f;
	m_fPitch = 1.0f;
	m_fPan = 0.0f;
	m_bPause = false;
	m_bLooping = false;
	m_bFreezed = false;
	m_iUniqueHandle = g_iUniqueHandle++;
	m_iLogVolume = -10000;
	m_CheckSumm = 0x534f554e; // SOUN
	m_ticked = 0;
	m_elapsed = 0.0f;
}

CSoundBuffer::~CSoundBuffer()
{
	m_CheckSumm = 0;
}




bool CSoundBuffer::IsPending() { return false; }

float CSoundBuffer::GetLength()
{
	return m_pSample->GetLength();
}








float CSoundBuffer::GetMasterVolume()
{
	float volume;

	if (m_iSlot == 32)
		volume = TSoundManager::g_fVoiceVolume;
	else if (m_iSlot == MUSIC_SLOT)
		volume = TSoundManager::g_fMusicVolume;
	else
		volume = TSoundManager::g_fSFXVolume;

	return volume * (TSoundManager::g_fStartLevelVolumeRamp * TSoundManager::g_fMasterVolume) * TSoundManager::g_duckingControl.GetVolume(m_iSlot);
}

TString CSoundBuffer::QueryDebugInfo()
{



	TString name = m_pSample->m_name;
	name.Path_GetName();
	return TString("2D[%8x]: %4.1f(%i) (%4.1f of %4.1f) %s", this, m_fVolume, m_iLogVolume, GetPosition(), GetLength(), *name);
}





CSoundBuffer3D::CSoundBuffer3D(CSample*, const TVector& pos, int posId, float minRad, float maxRad, float obsRange, const TSoundSourceI3D& soundSource) // NONMATCHING: needs TSoundSourceI3D constructor in EGlobalSound.h
{
	m_position = pos;
	m_velocity.Zero();
	m_positionId = posId;
	m_fMinRadius = minRad;
	m_fMaxRadius = maxRad;
	m_fObstructionRadius = obsRange;
	m_bOcclusion.m_iFrequency = 8;
	m_bObstruction.m_iFrequency = 8;
	m_SoundSource = soundSource;
}

CSoundBuffer3D::~CSoundBuffer3D()
{
}






























float CSoundBuffer3D::GetOcclusionFactor() // NONMATCHING: needs TCollisionInterface slot 11 and inline vector math in the shared headers
{
	if (!TSoundManager::g_pCollisionTree)
		return 1.0f;

	if (!TSoundManager::g_bCameraValid)
		return 1.0f;

	if (!m_SoundSource.OcclusionHF)
		return 1.0f;

	bool bCollide = true;

	if (!m_bOcclusion.Get(bCollide))
	{

		TVector startPoint = m_position;


		if (m_fObstructionRadius)
		{
			TVector direction = TSoundManager::g_camera.rl - m_position;
			float DestCollide = MSqrt(direction.LengthSquared());
			direction.Normalize();


			if (DestCollide < m_fObstructionRadius)
				return 1.0f;


			startPoint = startPoint + direction * m_fObstructionRadius;
		}



		TCollision dest;
		bCollide = m_bOcclusion.m_bValue = TraceSoundOcclusion(TSoundManager::g_pCollisionTree, dest, TSoundManager::g_camera.rl, startPoint);
	}



	return bCollide ? m_SoundSource.OcclusionHF / 100.0f : 1.0f;


}






























































void CSoundBuffer3D::Commit() // NONMATCHING: needs inline vector math in ps2StdMathVector.h and envelope inlining
{
	if (TSoundManager::g_PositionUpdater)
		TSoundManager::g_PositionUpdater(m_positionId, m_position, m_velocity);

	m_fObstruction.Set(1.0f);
	m_fOcclusion.Set(GetOcclusionFactor());

	m_fAttenuation = TSoundManager::g_bCameraValid ? GetAttenuation(m_position - TSoundManager::g_camera.rl, m_fMinRadius, m_fMaxRadius) : 0.0f;

	m_fAttenuation *= m_fAttenuation * m_fAttenuation;
}



bool CSoundBuffer3D::GetStatus() // NONMATCHING: needs inline TVector subtraction and LengthSquared in ps2StdMathVector.h
{
	if (TSoundManager::g_bCameraValid && MSqrt((m_position - TSoundManager::g_camera.rl).LengthSquared()) > 2.0f * m_fMaxRadius)
		return false;
	return true;
}







bool PlaySound_Start(CSoundBuffer* pSoundBuffer, const TSoundParams& params, int slot) // NONMATCHING: needs the PS2 min.s and max.s clamp helper in the shared math header
{
	if (!IsValidSoundBuffer(pSoundBuffer))
	{
		return false;
	}

	if (!CSample::IsValidSample(pSoundBuffer->m_pSample))
	{
		return false;
	}


	pSoundBuffer->m_fFadeOut = params.fadeOutDuration;
	pSoundBuffer->m_fFadeIn = params.fadeInDuration;

	if (pSoundBuffer->m_fFadeIn > 0.01f)
	{
		pSoundBuffer->m_Fader.m_fVolumeFactor = 0.0f;
		pSoundBuffer->m_Fader.m_fVolumeSpeed = 1.0f / pSoundBuffer->m_fFadeIn;
		pSoundBuffer->m_Fader.m_bStopAtZero = false;
	}
	else
	{
		pSoundBuffer->m_Fader.m_fVolumeFactor = 1.0f;
		pSoundBuffer->m_Fader.m_fVolumeSpeed = 0.0f;
		pSoundBuffer->m_Fader.m_bStopAtZero = false;
	}



	pSoundBuffer->m_bDisableDrop = params.disableDrop;
	pSoundBuffer->m_fVolume = Max(0.0f, Min(params.volume, 100.0f));
	pSoundBuffer->m_fPan = params.pan;
	pSoundBuffer->m_fPitch = params.pitch;
	pSoundBuffer->m_bLooping = params.loopCount != 1;
	pSoundBuffer->m_bPause = params.pause;
	pSoundBuffer->m_iSlot = slot;





	if (!pSoundBuffer->CreateSoundBuffer())
	{



		return false;
	}


	pSoundBuffer->Commit();

	return pSoundBuffer->Play();
}






float TSoundManager::GetSampleTotalLength(void* sample)
{
	if (!sample)
		return 0.0f;

	CSample* pSample = (CSample*)sample;


	return CSample::IsValidSample(pSample) ? pSample->GetLength() : 0.0f;


}


bool TSoundManager::FreeSample(void* handle, bool freeResourceMemory)
{
	if (!handle)
		return false;

	CSample* pSample = (CSample*)handle;

	if (!CSample::IsValidSample(pSample))
		return false;

	for (int i = g_dSoundBuffers.Length() - 1; i >= 0; i--)
		if (g_dSoundBuffers[i]->m_pSample == pSample)
			Kill(g_dSoundBuffers[i]->m_iUniqueHandle, "gensound.cpp", __LINE__);


	if (freeResourceMemory)
		DeleteSample(handle);

	return true;
}


bool TSoundManager::DeleteSample(void* handle)
{
	CSample* pSample = (CSample*)handle;
	if (pSample)
	{


		int index = g_dSamples.Idx(pSample);

		g_dSamples.Remove(index);
		delete pSample;
		return true;
	}

	return false;
}


bool TSoundManager::Stop(int handle, float fFadeOutTime)
{
	if (!g_bSoundOn)
		return true;

	CSoundBuffer* pSoundBuffer = FindSoundBuffer(handle);
	if (!pSoundBuffer)
		return true;



	if (fFadeOutTime >= 0.0f)
		pSoundBuffer->m_fFadeOut = fFadeOutTime;

	if (pSoundBuffer->m_fFadeOut > 0.01f)
	{
		if (!pSoundBuffer->m_Fader.IsFadingOut())
		{
			pSoundBuffer->m_Fader.m_fVolumeFactor = 1.0f;
			pSoundBuffer->m_Fader.m_fVolumeSpeed = -1.0f / pSoundBuffer->m_fFadeOut;
			pSoundBuffer->m_Fader.m_bStopAtZero = true;
		}
		return true;
	}





	pSoundBuffer->Stop();
	return true;
}





bool TSoundManager::Kill(int handle, char*, int)
{
	if (!g_bSoundOn)
		return true;

	CSoundBuffer* pSoundBuffer = FindSoundBuffer(handle);
	if (!pSoundBuffer)
		return true;







	int index = g_dSoundBuffers.Idx(pSoundBuffer);

	g_dSoundBuffers.Remove(index);

	pSoundBuffer->ReleaseSoundBuffer();
	delete pSoundBuffer;

	return true;
}


void TSoundManager::StopAll()
{
	for (int i = g_dSoundBuffers.Length() - 1; i >= 0; i--)
		Stop(g_dSoundBuffers[i]->m_iUniqueHandle, -1.0f);
}

void TSoundManager::StopAllSfx()
{
	for (int i = g_dSoundBuffers.Length() - 1; i >= 0; i--)
		if (g_dSoundBuffers[i]->m_iSlot != MUSIC_SLOT)
			Stop(g_dSoundBuffers[i]->m_iUniqueHandle, -1.0f);
}

void TSoundManager::KillAll()
{
	for (int i = g_dSoundBuffers.Length() - 1; i >= 0; i--)
		Kill(g_dSoundBuffers[i]->m_iUniqueHandle, "gensound.cpp", __LINE__);
}




void TSoundManager::SetMasterVolume(float volume) { g_fMasterVolume = volume; }




void TSoundManager::Pause(bool On) { g_bPause = On; }




bool TSoundManager::IsPause() { return g_bPause; }

float TSoundManager::GetSoundTotalLength(int sample)
{
	CSoundBuffer* pBuffer = FindSoundBuffer(sample);
	return pBuffer ? pBuffer->GetLength() : 100000;
}

float TSoundManager::GetSoundPosition(int sample)
{
	CSoundBuffer* pBuffer = FindSoundBuffer(sample);
	return pBuffer ? pBuffer->GetPosition() : 0.0f;
}

bool TSoundManager::IsSoundPending(int handle)
{
	CSoundBuffer* pBuffer = FindSoundBuffer(handle);
	return pBuffer ? pBuffer->IsPending() : 0;
}

bool TSoundManager::IsSoundPlaying(int handle)
{
	return FindSoundBuffer(handle) != 0;
}




bool TSoundManager::IsSoundEnabled() { return g_bSoundOn; }

bool TSoundManager::SetVolume(int sample, float volume)
{
	CSoundBuffer* pBuffer = FindSoundBuffer(sample);
	if (pBuffer)
		pBuffer->m_fVolume = volume;
	return true;
}

bool TSoundManager::GetVolume(int sample, float& volume)
{
	CSoundBuffer* pBuffer = FindSoundBuffer(sample);
	volume = pBuffer ? pBuffer->m_fVolume : 0.0f;
	return true;
}

bool TSoundManager::SetPitch(int sample, float pitch)
{
	if (pitch > 0.0f)
	{
		CSoundBuffer* pBuffer = FindSoundBuffer(sample);
		if (pBuffer)
		{
			pBuffer->m_fPitch = pitch;
			return true;
		}
		return false;
	}







	return false;
}

void TSoundManager::Set3DPosition(int sample, TVector& v)
{
	CSoundBuffer* pBuffer = FindSoundBuffer(sample);
	if (pBuffer)
	{
		pBuffer->Set3DPosition(v);
	}
}

bool TSoundManager::GetPitch(int sample, float& pitch)
{
	CSoundBuffer* pBuffer = FindSoundBuffer(sample);
	pitch = pBuffer ? pBuffer->m_fPitch : 1.0f;
	return true;
}

bool TSoundManager::SamplePause(int sample, bool On)
{
	CSoundBuffer* pBuffer = FindSoundBuffer(sample);
	if (pBuffer)
		pBuffer->m_bPause = On;
	return true;
}

bool TSoundManager::IsSamplePause(int sample)
{
	CSoundBuffer* pBuffer = FindSoundBuffer(sample);
	return pBuffer ? pBuffer->m_bPause || pBuffer->m_bFreezed : 0;
}

void TSoundManager::MakeEmtpySlot(unsigned int slot)
{


	if (g_dSoundBuffers.Length() < g_iMaxSoundBuffers)
		return;



	if (!(slot & 0x80000000))
	{
		if (!g_displayedSlotWarning)
		{

			g_displayedSlotWarning = true;
		}
		return;
	}


	unsigned int lowPriorSlot;
	int i;

	int lowPriorIndex = -1;
	lowPriorSlot = 0x7fffffff;



	for (i = 0; i < g_dSoundBuffers.Length(); i++)
	{
		unsigned int iSlot = g_dSoundBuffers[i]->m_iSlot;
		if (!(iSlot & 0x80000000))
			if (iSlot < lowPriorSlot)
			{
				lowPriorIndex = i;
				lowPriorSlot = iSlot;
			}
	}


	if (lowPriorIndex == -1)
	{
		if (!g_displayedSlotWarning)
		{

			g_displayedSlotWarning = true;
		}
		return;
	}


	Kill(g_dSoundBuffers[lowPriorIndex]->m_iUniqueHandle, "gensound.cpp", __LINE__);

}




bool TSoundManager::CleanUpSample(void* sample, const TSoundParams& params, unsigned int slot) // NONMATCHING: needs inline TVector subtraction and LengthSquared in ps2StdMathVector.h
{






















	if ((slot & 0x80000000) || params.bNoDuplicateLimit)
		return true;


	TVector& cameraPos = g_camera.rl;
	float furthestDistance = -1.0f;
	CSoundBuffer* furthest = 0;
	int count = 0;
	for (int i = 0; i < g_dSoundBuffers.Length(); i++)
	{
		CSoundBuffer* buffer = g_dSoundBuffers[i];
		if (buffer->m_pSample == sample && !buffer->m_Fader.IsFadingOut())
		{
			count++;
			if (buffer->m_ticked < 3 && params.loopCount > 0)
				return false;

			float distance = buffer->GetDistanceSquaredToListener(cameraPos);
			if (distance > furthestDistance)
			{
				furthest = buffer;
				furthestDistance = distance;
			}
		}
	}


	if (count < 3)
		return true;


	float distance = params.is2D ? 0.0f : (params.position - cameraPos).LengthSquared();


	if (distance > 0.7f * furthestDistance)
		return false;



	Stop(furthest->m_iUniqueHandle, 0.2f);

	return true;
}

void* TSoundManager::PrepareSample(void* pMemory, unsigned int size, const TSoundParams& params, unsigned int slot, void* useSample)
{

	CSample* pSample;


	if (!useSample)
	{
		TFileName name("prepared");
		pSample = (CSample*)CookSample(pMemory, size, name, 0, 0);
		g_dSamples.Reset();
	}
	else
	{


		pSample = ((CSoundBuffer*)useSample)->m_pSample;
	}
	CSoundBuffer* pSoundBuffer = CreateSoundBuffer(pSample, params, slot);








	return pSoundBuffer;
}

void TSoundManager::PlayPrepared(void* buffer, const TSoundParams& params)
{

	CSoundBuffer* pBuffer = (CSoundBuffer*)buffer;

	PlaySound_Start(pBuffer, params, pBuffer->m_iSlot);
	SubmitPrepared();
}

void TSoundManager::StopPrepared(void* buffer)
{



	((CSoundBuffer*)buffer)->Stop();
	SubmitPrepared();
}

void TSoundManager::FreePrepared(void* buffer)
{


	CSoundBuffer* pBuffer = (CSoundBuffer*)buffer;
	pBuffer->ReleaseSoundBuffer();
	SubmitPrepared();
	delete pBuffer;
}

int TSoundManager::Play(void* sample, const TSoundParams& params, unsigned int slot)
{
	if (params.loopCount > 1)
	{
		for (int i = 0, num = dLooping.Length(); i < num; i++)
		{
			if (!dLooping[i].loopCount)
			{
				dLooping[i].sample = sample;
				dLooping[i].params = params;
				dLooping[i].slot = slot;
				dLooping[i].loopCount = params.loopCount - 1;
				dLooping[i].params.loopCount = 1;
				dLooping[i].sound = Start(dLooping[i].sample, dLooping[i].params, dLooping[i].slot);
				return dLooping[i].sound;
			}
		}

		TLooping& looping = AddLooping();
		looping.sample = sample;
		looping.params = params;
		looping.slot = slot;
		looping.loopCount = params.loopCount - 1;
		looping.params.loopCount = 1;
		looping.sound = Start(looping.sample, looping.params, looping.slot);
		return looping.sound;

	}

	return Start(sample, params, slot);

}

int TSoundManager::Start(void* sample, const TSoundParams& params, unsigned int slot)
{
	if (!IsSoundEnabled())
		return 0;

	CSample* pSample = (CSample*)sample;

	if (!pSample)
		return 0;

	if (!CSample::IsValidSample(pSample))
		return 0;

	if (g_bLock)
	{

		return 0;
	}

















	if (!CleanUpSample(sample, params, slot))
		return 0;
	MakeEmtpySlot(slot);



	if (g_dSoundBuffers.Length() > g_iMaxSoundBuffers)
		return 0;








	CSoundBuffer* pSoundBuffer = CreateSoundBuffer(sample, params, slot);
	if (pSoundBuffer)
	{

		if (PlaySound_Start(pSoundBuffer, params, slot))
		{
			g_dSoundBuffers.Add(pSoundBuffer);

			return pSoundBuffer->m_iUniqueHandle;
		}
		else
		{

			delete pSoundBuffer;
		}
	}

	return 0;
}

bool TSoundManager::Init()
{
	g_fMasterVolume = 1.0f;
	g_bPause = false;
	g_bCameraValid = false;
	m_updateCount = 0;




	return true;
}




void TSoundManager::SetCompensation(bool bEnable) { g_bCompensation = bEnable; }









void TSoundManager::SetHeadphones(bool) {  }

bool TSoundManager::Shutdown()
{

	for (int i = 0; i < g_dSoundBuffers.Length(); i++)
	{
		CSoundBuffer* pBuffer = g_dSoundBuffers[i];
		g_dSoundBuffers[i] = 0;

		if (IsValidSoundBuffer(pBuffer))
		{
			pBuffer->ReleaseSoundBuffer();
			delete pBuffer;
		}
	}


	if (g_pListener)
	{
		delete g_pListener;
		g_pListener = 0;
	}











	g_dSamples.Clear();
	g_dSamples.Reset();
	g_dSoundBuffers.Reset();

	g_pCollisionTree = 0;

	return true;
}




void TSoundManager::SetCollisionTree(TCollisionInterface* pData) { g_pCollisionTree = pData; }

TSoundManager::TSoundManager(const TString&, bool systemEnabled, const TString*, int, void* pWindow)
{
	m_updateCount = 0;
	g_pMainWindow = pWindow;
	g_bSoundOn = systemEnabled;
	g_fStartLevelVolumeRamp = 0.0f;
	g_fMasterVolume = 1.0f;
	g_fMusicVolume = 1.0f;
	g_fVoiceVolume = 1.0f;
	g_fSFXVolume = 1.0f;
	g_bPause = false;
	g_bCompensation = false;
	g_bLock = true;
	g_PositionUpdater = 0;
	g_displayedSlotWarning = false;
	g_pCollisionTree = 0;
	g_pListener = 0;
	g_bInitialized = false;
}

TSoundManager::~TSoundManager()
{
	Shutdown();
}




void TSoundManager::SetPositionUpdateRoutine(bool (*cbfn)(int, TVector&, TVector&)) { g_PositionUpdater = cbfn; }

void TSoundManager::QuerySystemMemory_Sound(int& bytes, int& count)
{
	bytes = count = 0;

	for (int i = 0; i < g_dSamples.Length(); i++)
		if (!g_dSamples[i]->m_bMusic)
		{
			bytes += g_dSamples[i]->m_iLength;
			count++;
		}
}




void TSoundManager::QuerySystemMemory_Music(int& bytes) { bytes = 0; }

void TSoundManager::Debug_QueryActiveSounds(TArray<TDebugSoundInfo>& dList)
{
	TDebugSoundInfo info;

	info.alpha = 255;

	info.info = TString("%s - master:%.2f sfx:%.2f voice:%.2f music:%.2f", g_bSoundOn ? "enabled" : "disabled", g_fMasterVolume, g_fSFXVolume, g_fVoiceVolume, g_fMusicVolume);
	dList.Add(info);

	info.info = TString("Reverb:%s Volume:%.2f", g_currentReverbParams.GetReverbName(), g_currentReverbParams.m_volume);
	dList.Add(info);

	info.info = TString("%2i of %i buffers used", g_dSoundBuffers.Length(), g_iMaxSoundBuffers);
	dList.Add(info);

	info.info = "";
	dList.Add(info);

	for (int i = 0; i < g_dSoundBuffers.Length(); i++)
	{

		info.info = g_dSoundBuffers[i]->QueryDebugInfo();
		dList.Add(info);
	}
}







bool TSoundManager::UpdateStatus(const TMatrix4* pCamera, float elapsed)
{
	if (!g_bSoundOn)
		return false;


	for (int i = 0, num = dLooping.Length(); i < num; i++)
	{
		if (dLooping[i].loopCount && !IsSoundPlaying(dLooping[i].sound))
		{
			dLooping[i].loopCount--;
			dLooping[i].sound = Start(dLooping[i].sample, dLooping[i].params, dLooping[i].slot);
		}
	}


	if (!m_updateCount)
	{

		m_throttle.Init(0.01f);
	}
	else
	{

		float throttleElapsed = m_throttle.QueryElapsed();
		if (throttleElapsed == 0.0f)
			return false;

		if (elapsed == 0.0f)
			elapsed = throttleElapsed;
	}





	if (m_updateCount > 2)
		g_fStartLevelVolumeRamp = Min(0.1f + g_fStartLevelVolumeRamp, 1.0f);



	CEnvelopTimer::m_time += 20;



	if (pCamera)
	{

		g_camera = *pCamera;
		g_bCameraValid = true;
	}


	g_duckingControl.Update(elapsed);






	int index = g_dSoundBuffers.Length() - 1;
	while (index >= 0)
	{
		CSoundBuffer* buffer = g_dSoundBuffers[index];

		if (IsValidSoundBuffer(buffer))
		{
			buffer->m_ticked++;
			buffer->m_elapsed += elapsed;


			buffer->m_Fader.Update(elapsed);
			if (buffer->m_Fader.m_bStopAtZero)
				if (buffer->m_Fader.m_fVolumeFactor <= 0.001f)
				{
					Kill(buffer->m_iUniqueHandle, "gensound.cpp", __LINE__);
					index--;
					continue;
				}


			if (CSample::IsValidSample(buffer->m_pSample))
				buffer->Commit();


			if (!buffer->GetStatus())
			{
				Kill(buffer->m_iUniqueHandle, "gensound.cpp", __LINE__);
			}
		}
		index--;
	}


	g_pListener->Commit();


	m_updateCount++;
	if (!m_updateCount)
		m_updateCount++;



	return true;
}

void TSoundManager::SetMusicVolume(float m_fVolume)
{
	if (m_fVolume < 0.0f)
		m_fVolume = 0.0f;
	if (m_fVolume > 1.0f)
		m_fVolume = 1.0f;
	g_fMusicVolume = m_fVolume;

}

void TSoundManager::SetSFXVolume(float m_fVolume)
{
	if (m_fVolume < 0.0f)
		m_fVolume = 0.0f;
	if (m_fVolume > 1.0f)
		m_fVolume = 1.0f;
	g_fSFXVolume = m_fVolume;

}

void TSoundManager::SetVoiceVolume(float m_fVolume)
{
	if (m_fVolume < 0.0f)
		m_fVolume = 0.0f;
	if (m_fVolume > 1.0f)
		m_fVolume = 1.0f;
	g_fVoiceVolume = m_fVolume;

}

void TSoundManager::SetDucking(unsigned int mask, float volume, float duration)
{
	g_duckingControl.Set(mask, volume, duration);
}




float TSoundManager::GetMusicVolume() { return g_fMusicVolume; }




float TSoundManager::GetSFXVolume() { return g_fSFXVolume; }




float TSoundManager::GetVoiceVolume() { return g_fVoiceVolume; }




bool TSoundManager::GetLockStatus() { return g_bLock; }

bool TSoundManager::LockSounds(bool bLock)
{
	g_bLock = bLock;
	return true;
}

bool TSoundManager::FreezeSound(int handle, bool bEnable)
{
	CSoundBuffer* pBuffer = FindSoundBuffer(handle);
	if (!pBuffer)
		return false;







	if (pBuffer->GetStatus())
	{
		if (pBuffer->m_bFreezed != bEnable)
		{
			pBuffer->Freeze(bEnable);
			pBuffer->m_bFreezed = bEnable;
		}
	}

	return true;
}

bool TSoundManager::FreezeAll(bool bEnable, bool bFreezeMusic)
{
	for (int i = 0; i < g_dSoundBuffers.Length(); i++)
		if (bFreezeMusic || (g_dSoundBuffers[i]->m_iSlot != MUSIC_SLOT && g_dSoundBuffers[i]->m_iSlot != 0x80000080))
			FreezeSound(g_dSoundBuffers[i]->m_iUniqueHandle, bEnable);
	return true;
}

bool TSoundManager::GetWaveInfo(unsigned int waveId, TWaveInfo& info)
{

	CSample* pBuffer = (CSample*)waveId;

	info.m_duration = pBuffer->GetLength();
	info.m_memorySize = pBuffer->m_iLength;
	info.m_bStreaming = pBuffer->m_pData == 0;
	info.m_numChannels = pBuffer->m_bMusic == true ? 2 : 1;

	info.m_sampleRate = pBuffer->m_rate;




	return true;
}
