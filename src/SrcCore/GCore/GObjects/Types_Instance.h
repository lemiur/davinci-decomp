#ifndef TYPES_INSTANCE_H
#define TYPES_INSTANCE_H
#include "TProperty.h"
#include "StdMathVector.h"
#include "EGlobalSound.h"
class TScriptDef;

class TRotationVelocity : public TVector, public TControllerItemInterface<TRotationVelocity>
{
public:
	TRotationVelocity() : m_rotVel(0, 0, 0) {}
	~TRotationVelocity() {} // Both SetTrait and the controller destructor guard delete on null.
	void Prop_Serialize(TScriptDef* pScriptDef);
	TVector m_rotVel;
};

class TDropItemInfo
{
public:
	TTypeInfoPrim m_pickupID;
	unsigned int m_optionalEntityID;
	float m_percentageChance;
	bool m_bHold;
	bool m_bDrop;
	int m_count;
	bool m_bAlwaysLoad;
	void Prop_Serialize(TScriptDef* pDef);






	TDropItemInfo() { m_optionalEntityID = 0; m_bAlwaysLoad = false; m_percentageChance = 1.0f; m_bHold = false; m_count = 1; m_bDrop = true; }

};
class TSoundItem
{
public:
	void* sample;
	int sound;
	TString name;
	TString m_name;
	float volume;
	float pitch;
	bool m_initialized;
	bool m_fromMemory;
	int m_objectId;
	float m_fFadeInDuration;
	float m_fFadeOutDuration;
	bool m_bDisableDrop;
	bool m_bNoDuplicateLimit;
	bool m_countTicksForAmbientLoop;

	TSoundItem()
	{
		sample = 0;
		sound = 0;
		volume = 80.0f;
		pitch = 1.0f;
		m_objectId = -1;
		m_initialized = false;
		m_fromMemory = false;
		m_bDisableDrop = false;
		m_fFadeInDuration = 0;
		m_fFadeOutDuration = 0;
		m_bNoDuplicateLimit = false;
	}
	~TSoundItem();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void CopySound(const TSoundItem& aSound);
	bool Init(int nID);
	void SetObjectsID(int nID);
	bool Stop();
	void SetVolume(float fVolumeMul);
	void Play(TSoundSourceI3D* soundSource, int loopCount, unsigned int slot, float range, float minRange, float obstructionRange, bool zoneBinded, float fVolumeMul, float fPitchMul, bool bCentered, bool b2D, const TVector* position);
	bool IsPlaying() const;
};

class TSound : public TSoundItem
{
public:
	TSound();
	TSound& operator=(const TSound& aSound);
	void CopySound(const TSound& aSound);
	void Prop_Serialize(TScriptDef* pScriptDef);
	void Play(int loopCount, unsigned int slot, float fVolumeMul, float fPitchMul, bool b2D, const TVector* position);
	float range;
	float minRange;
	float obstructionRange;
	bool zoneBinded;
	TSoundSourceI3D soundSource;
};

class TSoundSet
{
public:
	TSoundSet();
	bool Init(int ownerId, int max);
	int PlaySound(int idx, int loopCount, unsigned int slot, float volumeMul, float pitchMul, bool b2D, const TVector* position);
	void StopAllSounds();
	bool m_sequential;
	bool m_backwards;
	float m_defVolume;
	float m_defRange;
	float m_defPitch;
	TString m_baseFilename;
	TArray<TSound*> m_sounds;
	int m_curIdx;
};

class IObject;
class TInteractionDialogHelper
{
public:
	TInteractionDialogHelper() : m_successTagType("SUC"), m_failureTagType("FAL"), m_successPlayed(false) {}
	void Prop_Serialize(TScriptDef* scriptDef);
	void PlaySuccess(IObject* speaker);
	void PlayFailure(IObject* speaker);
	TString m_successTagType;
	TString m_successTagLine;
	TString m_failureTagType;
	TString m_failureTagLine;
	bool m_successPlayed;
};

#endif
