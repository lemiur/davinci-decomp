#include "Types_Instance.h"
#include "InstanceManager.h"
#include "GameExec.h"
#include "EGInterface.h"
#include "GameAPIScene.h"
#include "GO.h"
#include "StdSimple.h"
#include "EngineMain.h"
#include "stdMemory.h"
#include "IObject.h"


















void TRotationVelocity::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddFlt("Rotation Velocity - X axis", m_rotVel.x, 0, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("Rotation Velocity - Y axis", m_rotVel.y, 0, -1e38f, 1e38f);
	pScriptDef->Prop_AddFlt("Rotation Velocity - Z axis", m_rotVel.z, 0, -1e38f, 1e38f);
}















































































































// void TDropItemInfo::Prop_Serialize(TScriptDef* pDef) // NONMATCHING: needs IPickup::GetRTTI in GObjects/IPickup.h
// {
// 	pDef->Prop_AddFlt("Chance", m_percentageChance, 0, 0, 1);
// 	pDef->Prop_AddBool("Hold", m_bHold, 0);
// 	pDef->Prop_AddInt("Number", m_count, 0, 1, 256);
// 	pDef->Prop_AddBool("Drop", m_bDrop, 0);
// 	pDef->Prop_AddBool("Always Load", m_bAlwaysLoad, 0);


// 	pDef->Prop_AddClass("Class", m_pickupID, 0, IPickup::GetRTTI());

// 	if (TGCoreInterface::GetGCoreInterface()->GetEntityIDPickupNames().Length() > 0)
// 	{
// 		pDef->Prop_AddDrp("Entity ID", m_optionalEntityID, 0, TGCoreInterface::GetGCoreInterface()->GetEntityIDPickupNames());
// 	}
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














inline void TSoundItem::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddSnd("Sound file", "", "Environment", name, 0);
	pScriptDef->Prop_AddFlt("Volume, db", volume, 0, 0, 100)->nSlayEdPropType = 1;
	pScriptDef->Prop_AddFlt("Pitch", pitch, 0, 0.01f, 100)->nSlayEdPropType = 1;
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




		if (StrLen(fullName.GetFile(REMOVE_EXT)))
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
























void TSoundItem::Play(TSoundSourceI3D* soundSource, int loopCount, unsigned int slot, float range, float minRange, float obstructionRange, bool zoneBinded, float fVolumeMul, float fPitchMul, bool bCentered, bool b2D, const TVector* position) // NONMATCHING: needs inline TSoundParams constructor in EGlobalSound.h
{
	if (IsPlaying() && !loopCount)
		return;

	if (sample)
	{
		IObject* pObject;

		IObject* pSpeaker = 0;

		if (bCentered)
		{
			pSpeaker = TGO::GetObject(m_objectId);
			pObject = TGO::GetCamera();
			if (pObject)
				m_objectId = pObject->GetID();
		}
		else
			pObject = TGO::GetObject(m_objectId);

		int sector = zoneBinded && g_pGInterface->pCollision && pObject ? g_pGInterface->pCollision->QuerySector(pObject->Mtx_GetWorld().rl) : -1;

		TSoundParams aSoundParams;

		aSoundParams.volume = volume * fVolumeMul / 100.0f;
		aSoundParams.loopCount = loopCount;
		aSoundParams.pitch = pitch * fPitchMul;
		aSoundParams.range = range;
		aSoundParams.minRange = minRange;
		aSoundParams.obstructionRange = obstructionRange;
		if (position)
			aSoundParams.position = *position;
		else
			aSoundParams.position = pObject ? pObject->Mtx_GetWorld().rl : TVector(0, 0, 0);
		aSoundParams.objectID = m_objectId;
		aSoundParams.is2D = b2D || m_objectId == 0;






		aSoundParams.sectorBinded = sector;
		aSoundParams.I3DSource = *soundSource;

		aSoundParams.disableDrop = m_bDisableDrop;
		aSoundParams.bNoDuplicateLimit = m_bNoDuplicateLimit;

		aSoundParams.fadeInDuration = m_fFadeInDuration;
		aSoundParams.fadeOutDuration = m_fFadeOutDuration;


		if (pSpeaker)
			pObject = pSpeaker;





		sound = TGO::PlaySound(sample, aSoundParams, slot, pObject);
	}
}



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

void TSound::Prop_Serialize(TScriptDef* pScriptDef)
{
	TSoundItem::Prop_Serialize(pScriptDef);

	pScriptDef->Prop_AddFlt("Range", range, 0, 0, 100000)->nSlayEdPropType = 3;
	pScriptDef->Prop_AddFlt("No-attenuation range", minRange, 0, 0, 100000)->nSlayEdPropType = 3;
	pScriptDef->Prop_AddFlt("Obstruction range", obstructionRange, 0, 0, 100000)->SetHelpText("Range for sound obstruction.")->nSlayEdPropType = 3; // Help text inferred, stripped in release.

	pScriptDef->Prop_AddBool("Zone binded", zoneBinded, 0)->nSlayEdPropType = 3;

	pScriptDef->Prop_AddFlt("Direct", soundSource.Direct, 0, 0, 100)->nSlayEdPropType = 1;


	pScriptDef->Prop_AddFlt("Direct HF", soundSource.DirectHF, 0, 0, 100)->nSlayEdPropType = 1;


	pScriptDef->Prop_AddFlt("Room", soundSource.Room, 0, 0, 100)->nSlayEdPropType = 1;


	pScriptDef->Prop_AddFlt("Room HF", soundSource.RoomHF, 0, 0, 100)->nSlayEdPropType = 1;


	pScriptDef->Prop_AddFlt("Room Rolloff Factor", soundSource.RoomRolloffFactor, 0, 0, 10)->nSlayEdPropType = 1;


	pScriptDef->Prop_AddFlt("Obstruction HF", soundSource.ObstructionHF, 0, 0, 100)->nSlayEdPropType = 1;


	pScriptDef->Prop_AddFlt("Obstruction LF ratio", soundSource.ObstructionLFRatio, 0, 0, 1)->nSlayEdPropType = 1;


	pScriptDef->Prop_AddFlt("Occlusion HF", soundSource.OcclusionHF, 0, 0, 100)->nSlayEdPropType = 1;


	pScriptDef->Prop_AddFlt("Occlusion LF ratio", soundSource.OcclusionLFRatio, 0, 0, 1)->nSlayEdPropType = 1;

}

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



































































bool TSoundSet::Init(int ownerId, int max)
{
	if (m_baseFilename.IsEmpty())





		return false;



	TFileName pathFileName(m_baseFilename);
	TArray<TFileName> dSearch;

	TString resName(m_baseFilename); // QUIRK: DWARF resName at sp+0x10c, copied at 00610bf4 and destroyed unused.
	bool ret = g_pGInterface->pRes->QueryResourceLocations(pathFileName, 7, dSearch);

	if (!ret || dSearch.Length() <= 0)
	{
		if (!IStandard->base.pIF->pRes->IsLoadComplete())
		{
			TGO::GetObject(ownerId); // QUIRK: lookup survives on the failed search path at 00610c58.
		}




		return false;
	}

	int maxSounds = max ? max : 9999;

	for (int i = 0; i < maxSounds && i < dSearch.Length(); i++)
	{
		TSound* pNewSound = new TSound;










		pNewSound->name = pathFileName.GetPath();
		pNewSound->name.Append(dSearch[i].GetFile());


		pNewSound->volume = m_defVolume;
		pNewSound->pitch = m_defPitch;
		pNewSound->range = m_defRange;
		pNewSound->obstructionRange = 0;
		pNewSound->soundSource.OcclusionHF = 0;

		if (pNewSound->Init(ownerId)) // BUG: failed initialization skips Add without deleting pNewSound (00610e2c).
		{
			m_sounds.Add(pNewSound);
		}




	}



	return true;
}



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

















































void TInteractionDialogHelper::Prop_Serialize(TScriptDef* scriptDef)
{
	scriptDef->Prop_AddStr("Success Tag Type", m_successTagType, 0);
	scriptDef->Prop_AddStr("Success Tag Line", m_successTagLine, 0);
	scriptDef->Prop_AddStr("Failure Tag Type", m_failureTagType, 0);
	scriptDef->Prop_AddStr("Failure Tag Line", m_failureTagLine, 0);
}

// void TInteractionDialogHelper::PlaySuccess(IObject* speaker) // NONMATCHING: needs TDialogueEngine::PlayDialog in GObjects/DialogueEngine.h
// {
// 	TGO::Interface_DialogueEngine()->PlayDialog(speaker, m_successTagType, m_successTagLine, "", "", "");
// 	m_successPlayed = true;
// }

// void TInteractionDialogHelper::PlayFailure(IObject* speaker) // NONMATCHING: needs TDialogueEngine::PlayDialog in GObjects/DialogueEngine.h
// {
// 	TGO::Interface_DialogueEngine()->PlayDialog(speaker, m_failureTagType, m_failureTagLine, "", "", "");
// }
