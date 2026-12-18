#ifndef NEWAUDIO_H
#define NEWAUDIO_H

#include "StdDynArray.h"
#include "StdMathVector.h"
#include "GOTypes.h"

class TScriptDef;

enum EAudioTriggerType
{
	ATT_BOUND_TRIGGERED,
	ATT_ZONE_TRIGGERED,
	ATT_EVENT_TRIGGERED,
	ATT_RANDOM_TRIGGERED
};

enum EFadeState
{
	FADING_OFF,
	FADING_IN,
	FADING_OUT
};

enum EAudioPlayMode
{
	playNone,
	playSelected,
	playAll
};

class TAudioPlayParams
{
public:
	float m_minVolume;
	float m_maxVolume;
	float m_minPitch;
	float m_maxPitch;
	float m_minAttenRadius;
	float m_maxAttenRadius;
	unsigned char m_bLooping;
	unsigned char m_b3D;
	unsigned int m_slot;
	void SetVolume(float volume) { m_minVolume = volume; m_maxVolume = volume; }
};

class TAudioItem
{
public:
	char* m_name;
	unsigned char m_bPaused;
	unsigned char m_bDynamicSoundTag;
	int m_lastError;
	TArray<void*> m_dSoundRes; // element type unknown
	int m_soundHandle;
	float m_playingVolume;
	float m_playingPitch;
	void* m_currentSoundRes;
	bool IsPlaying();
	float GetPosition();
	float GetDuration();
	void SetVolume(float volume);
	void Play(TAudioPlayParams& params, int objectId);
	void Stop();
	bool InitDialogue(int, const char* name, bool);
	bool Init(const char* name, int objectId, bool bStreaming);
	void DeInit();
	~TAudioItem();
	TAudioItem();
};

class TAudioItemManaged : public TAudioItem
{
public:
	enum EAudioLayerType
	{
		ALT_SFX,
		ALT_MUSIC,
		ALT_AMBIENCE,
		ALT_CINEMATIC,
		ALT_CINEMATIC_X
	};

	EAudioTriggerType m_triggerType;
	EAudioLayerType m_layerType;
	EFadeState m_fadeState;
	float m_fadeInTime;
	float m_fadeOutTime;
	float m_minTriggerTime;
	float m_maxTriggerTime;
	TAudioPlayParams m_params;
	int m_objectId;
	int m_zone;
	TCollisionBound m_bound;
	float m_volumeFade;
	float m_timeUntilTrigger;
	unsigned char m_bDisabled;
	unsigned char m_bLastTriggerState;
	unsigned char m_bSuspended;
	float m_retryTimer;
	unsigned int m_retryCount;
	TAudioItemManaged* m_pPrev;
	TAudioItemManaged* m_pNext;
	void SetVolume(float volume);
	void SetDisabled(bool bDisable);
	void Play();
	void Stop();
	void Kill();
	void Tick(float elapsed, TVector& listenerPos, int listenerZone, EAudioPlayMode playMode);
	bool IsPlaying();
	bool Init(const char* name, int objectId);
	void Prop_Serialize(TScriptDef* pScriptDef, bool bStandAlone);
	~TAudioItemManaged();
	TAudioItemManaged();
};
































































































































































































#include "IEntity.h"

class IAudioManager : public IEntity
{
public:
	PROPERTY_RTTI(IAudioManager, IEntity) virtual bool IsEditorType() const { return false; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IAudioManager();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void PreFirstFrame();
	IAudioManager();
	static IInstance* GetSingleton();
	void DoTick(float elapsed);
	bool StopType(int type, int maxToStop);
	bool IsTypePlaying(TAudioItemManaged::EAudioLayerType type);
	void StoppedPlaying(TAudioItemManaged* item);
	void StartedPlaying(TAudioItemManaged* item);
	bool m_bSubmitReverbChanged;
	bool m_bStarted;
	bool m_bCinematicMode;
	TVector m_lastGoodListenerPos;
	TAudioItemManaged* m_pHead;
	EAudioPlayMode m_playMode;
	TArray<void*> m_dSuspends; // element type unknown
	TArray<void*> m_dReverbs; // element type unknown
	TArray<void*> m_dActiveReverbs; // element type unknown
};

#endif // NEWAUDIO_H
