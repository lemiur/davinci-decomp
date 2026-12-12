#include "Types_Instance.h"
#include "InstanceManager.h"
#include "GameExec.h"
#include "EGInterface.h"
#include "GameAPIScene.h"
#include "GO.h"
#include "StdSimple.h"
#include "EngineMain.h"
#include "stdMemory.h"



















void TRotationVelocity::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddFlt("Rotation Velocity - X axis", m_rotVel.x, 0, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("Rotation Velocity - Y axis", m_rotVel.y, 0, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("Rotation Velocity - Z axis", m_rotVel.z, 0, -1e38f, 1e38f);
}















































































































// UNWRITTEN: void TDropItemInfo::Prop_Serialize(TScriptDef* pDef)
// {













// }


















inline void TSoundItem::CopySound(const TSoundItem& aSound)
{
	sample = aSound.sample;
	sound = 0;
	name = aSound.name;
	m_name = aSound.m_name;
	volume = aSound.volume;
	pitch = aSound.pitch;
	m_fromMemory = aSound.m_fromMemory;
	m_objectId = aSound.m_objectId;
	if (sample)
	{
		g_pGInterface->pRes->Relock(sample);
		m_initialized = true;
	}
}












































TSoundItem::~TSoundItem()
{
	if (!m_fromMemory && sample)
	{


		if (g_pGInterface && g_pGInterface->pStaticParams)
		{
			g_pGInterface->pRes->Unlock(sample);
		}
	}
}


























bool TSoundItem::Init(int nID) // NONMATCHING: retail checks pStaticParams twice on both dumpStrings paths, missing accessor
{











	if (IStandard->base.pIF->pStaticParams)
		if (IStandard->base.pIF->pStaticParams->dumpStrings)
			name.Length(); // QUIRK: the dump path keeps the Length call but discards its result.


	m_initialized = true;

	m_objectId = nID;

	if (sample)
	{
		g_pGInterface->pRes->Unlock(sample);
		sample = 0;
	}

	if (!name.IsEmpty() && g_pGInterface->pSound && g_pGInterface->pSound->IsSoundEnabled())
	{

		TFileName fullName;
		char buffer[256];




		if (!StrNICmp("Sfx", *name, StrLen("Sfx")))
		{
			StrCpy(buffer, *name);
		}
		else
		{
			StrCpy(buffer, "Sfx");
			if (name.Length() && (*name)[0] != '\\')
				StrCat(buffer, "\\");
			StrCat(buffer, *name);
		}

		fullName.Set(buffer);




		if (StrLen(fullName.GetFile(FILE_ONLY)))
		{

			sample = g_pGInterface->pRes->Lock(fullName, 7, 0);

			if (!sample)
			{
				TString name("[None]"); // QUIRK: constructed and destroyed unused at sp+0x18c.





			}
		}
	}



	if (IStandard->base.pIF->pStaticParams)
		if (IStandard->base.pIF->pStaticParams->dumpStrings)
			name = "";

	return sample != 0;

}


































void TSoundItem::SetObjectsID(int nID) { m_objectId = nID; }


bool TSoundItem::Stop()
{
	bool status = false;
	if (sound && g_pGInterface->pSound->IsSoundPlaying(sound))
	{
		status = g_pGInterface->pSound->Stop(sound, -1.0f);
		sound = 0;
	}
	return status;
}

void TSoundItem::SetVolume(float fVolumeMul)
{
	if (sound)
		g_pGInterface->pSound->SetVolume(sound, volume * fVolumeMul);
}
























// UNWRITTEN: void TSoundItem::Play(TSoundSourceI3D* soundSource, int loopCount, unsigned int slot, float range, float minRange, float obstructionRange, bool zoneBinded, float fVolumeMul, float fPitchMul, bool bCentered, bool b2D, const TVector* position)
// {
//   IObject* pObject;
//   IObject* pSpeaker;
//   TSoundParams aSoundParams;

























































// }



bool TSoundItem::IsPlaying() const { return g_pGInterface->pSound->IsSoundPlaying(sound); }






TSound::TSound()
{

	range = 1000;
	minRange = 0;
	obstructionRange = 0;
	zoneBinded = false;
}






TSound& TSound::operator=(const TSound& aSound)
{
	CopySound(aSound);

	return *this;
}

void TSound::CopySound(const TSound& aSound)
{
	range = aSound.range;
	minRange = aSound.minRange;
	obstructionRange = aSound.obstructionRange;
	zoneBinded = aSound.zoneBinded;
	soundSource = aSound.soundSource;

	TSoundItem::CopySound(aSound);
}

// UNWRITTEN: void TSound::Prop_Serialize(TScriptDef* pScriptDef)
// {


































// }

void TSound::Play(int loopCount, unsigned int slot, float fVolumeMul, float fPitchMul, bool b2D, const TVector* position)
{
	TSoundItem::Play(&soundSource, loopCount, slot, range, minRange, obstructionRange, zoneBinded, fVolumeMul, fPitchMul, false, b2D, position);
}






































































































































TSoundSet::TSoundSet()
{
	m_defVolume = 80;
	m_defPitch = 1;
	m_defRange = 1000;
	m_sequential = false;
	m_backwards = false;
	m_curIdx = 0;
}



































































// UNWRITTEN: unsigned char TSoundSet::Init(int ownerId, int max)
// {
//   unsigned char ret;
//   TFileName pathFileName;
//   TArray dSearch;
//   TString resName;
//   int maxSounds;
//   int i;
//   TSound* pNewSound;




























































// }



int TSoundSet::PlaySound(int idx, int loopCount, unsigned int slot, float volumeMul, float pitchMul, bool b2D, const TVector* position)
{
	if (idx == -1 && m_sounds.Length() <= 0)
		return -1;

	int playIdx = idx;
	if (idx < 0)
	{
		if (m_sequential)
		{
			if (m_backwards)
				playIdx = m_curIdx--;
			else
				playIdx = m_curIdx++;

			if (m_curIdx >= m_sounds.Length()) m_curIdx = 0;
			if (m_curIdx < 0) m_curIdx = m_sounds.Length() - 1;
		}
		else
			playIdx = TGO::RandInt(m_sounds.Length());
	}


	m_sounds[playIdx]->Play(loopCount, slot, volumeMul, pitchMul, b2D, position);

	return playIdx;
}











void TSoundSet::StopAllSounds()
{
	for (int i = 0; i < m_sounds.Length(); ++i)
	{
		if (m_sounds[i]->IsPlaying())
			m_sounds[i]->Stop();
	}
}

















































// UNWRITTEN: void TInteractionDialogHelper::Prop_Serialize(TScriptDef* scriptDef)
// {




// }

// UNWRITTEN: void TInteractionDialogHelper::PlaySuccess(IObject* speaker)
// {


// }

// UNWRITTEN: void TInteractionDialogHelper::PlayFailure(IObject* speaker)
// {

// }
