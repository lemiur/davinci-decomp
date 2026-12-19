#include "TCine_Events.h"
#include "IObject.h"
#include "GO.h"
#include "StdHash.h"
#include "stdMemory.h"
#include "StdMathTrig.h"
#include "StdMathVector.h"
#include "TGCoreInterface.h"
#include "StdAssert.h"
#include "EGInterface.h"
#include "IEnabler.h"
// The event registry: IDs to events, the next free ID and the tick multiplier for snapping times.
struct TCine_EventPersistent
{
	TCine_EventPersistent() : m_aEventIDMap(111) { m_nNextID = 1; m_fMul = 1.0f; }
	int m_nNextID;
	THash<TCine_Event*> m_aEventIDMap;
	float m_fMul;
};

































































TCine_Event* TCine_Event::NewEvent(int nEventType)
{
	TCine_Event* pReturn = 0;

	switch (nEventType)
	{
	// The small and negative numbers are the event types of older files.
	case 1001:
	case 1:
		pReturn = TCine_Position::Alloc();
		break;


	case 1002:
	case 2:
		pReturn = TCine_Rotation::Alloc();
		break;


	case 1009:
	case 9:
		pReturn = TCine_LocalRotation::Alloc();
		break;


	case 1008:
	case 8:
		pReturn = TCine_Scale::Alloc();
		break;


	case 20001:
	case -1:
		pReturn = TCine_Trigger::Alloc();
		break;


	case 20002:
	case -2:
		pReturn = TCine_SequenceTrigger::Alloc();
		break;


	case 10001:
	case -3:
		pReturn = TCine_AnimationTrigger::Alloc();
		break;
















	case 1003:
	case 3:
		pReturn = TCine_FOV::Alloc();
		break;


	case 1006:
	case 6:
		pReturn = TCine_TimeScale::Alloc();
		break;


	case 1007:
	case 7:
		pReturn = TCine_Alpha::Alloc();
		break;


	case 1004:
	case 4:
		pReturn = TCine_Fade::Alloc();
		break;


	case 1005:
	case 5:
		pReturn = TCine_LookAt::Alloc();
		break;


	case 20004:
	case -5:
		pReturn = TCine_CharInterpReset::Alloc();
		break;


	case 20005:
	case -6:
		pReturn = TCine_Dialog::Alloc();
		break;


	case 20007:
	case -8:
		pReturn = TCine_Ghost::Alloc();
		break;


	case 20008:
		pReturn = TCine_SequenceSwitch::Alloc();
		break;
	}







	return pReturn;
}


















void TCine_Event::Init()
{
	TPersistentData<TCine_EventPersistent>::Init_(__FILE__, __LINE__);












}

void TCine_Event::Deinit()
{
	TPersistentData<TCine_EventPersistent>::Deinit_(__FILE__, __LINE__);
}

void TCine_Event::ReleaseEventMap()
{
	TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_aEventIDMap.Clear();
}

void TCine_Event::AddEvent(TCine_Event* pEvent) // NONMATCHING: retail calls THash::Insert out of line here (its copy sits at 0x00693140); GO.cpp inlines it
{
	TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_aEventIDMap.Replace(pEvent->m_nID, pEvent);
}

void TCine_Event::RemoveEvent(TCine_Event* pEvent)
{
	TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_aEventIDMap.Remove(pEvent->m_nID);
}

TCine_Event* TCine_Event::FindEvent(int nID)
{
	return TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_aEventIDMap.Find(nID);
}





// The multiplier that coarsens the editor's tick snapping.
static float GetAdjustTickMul()
{
	return TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_fMul;
}






void TCine_Event::AdjustTick(float& fTime, bool bMul)
{
	if (TGO::RunningEditor())
	{
		static const float s_fTPS = 60.0f;

		int nMul = bMul ? static_cast<int>(0.001f + GetAdjustTickMul()) : 1;

		fTime += fTime >= 0.0f ? 0.001f : -0.001f;
		fTime *= s_fTPS;
		fTime = static_cast<int>(fTime) / nMul * nMul;
		fTime /= s_fTPS;
	}








}

bool TCine_Event::IsValidTime(TCine_Event* pEvent)
{
	return MIsValid(pEvent->m_fTime) && MAbs(pEvent->m_fTime) <= 60000;
}

void TCine_Event::SetID(int nID)
{
	m_nID = nID;
	TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_nNextID = MMax(TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_nNextID, m_nID + 1);
}

void TCine_Event::NewID() // NONMATCHING: retail calls AddEvent out of line, ours inlines it (see AddEvent)
{
	SetID(TPersistentData<TCine_EventPersistent>::Get_(__FILE__, __LINE__).m_nNextID);
	AddEvent(this);
}

void TCine_Event::Serialize(TArchive& aArchive) // NONMATCHING: retail calls NewID out of line, ours inlines it (see AddEvent)
{
	aArchive << m_fTime;

	AdjustTick(m_fTime, false);

	if (aArchive.version > 0x41000)
	{
		aArchive << m_nID;

		if (aArchive.IsReading())
		{
			SetID(m_nID);
		}
	}
	else
	{
		NewID();
	}
}

TArchive& operator<<(TArchive& aArchive, TCine_Event*& pEvent)
{
	int nEventType;

	if (aArchive.IsReading())
	{
		aArchive << nEventType;
		pEvent = TCine_Event::NewEvent(nEventType);
	}
	else
	{
		nEventType = pEvent->GetEventType();
		aArchive << nEventType;
	}

	if (pEvent)
	{
		pEvent->Serialize(aArchive);
	}

	return aArchive;
}













void TCine_Interp::Serialize(TArchive& aArchive)
{
	TCine_Event::Serialize(aArchive);


	if (aArchive.version >= 0x41005)
		aArchive << m_fTimeInterp;
	if (aArchive.version >= 0x52001)
		aArchive << m_bHoldToNextEvent;
}













bool TCine_Interp::IsEventDataEqual(TCine_Event* pEvent)
{
	return true;
}












































void TCine_Position::Serialize(TArchive& aArchive)
{
	TCine_Interp::Serialize(aArchive);

	aArchive << m_vPosition;








	if (aArchive.version <= 0x42007)
	{
		if (aArchive.version > 0x41002)
		{
			bool bSpline = false;
			aArchive << bSpline;
			m_fContinuity = bSpline ? 0.0f : -1.0f;
		}
	}
	else
	{
		aArchive << m_fContinuity;
		if (aArchive.version > 0x52003)
		{
			aArchive << m_nUpdateMode;
		}
	}
	if (aArchive.IsReading() && aArchive.version < 0x90034)
		m_fContinuity += 1.0;
}


TString TCine_Position::GetValue()
{
	return TString("%s(%0.2f, %0.2f, %0.2f)%s %s", m_fContinuity != 0.0f ? "Spline" : "Linear", m_vPosition.x, m_vPosition.y, m_vPosition.z, m_bHoldToNextEvent ? " [Hold]" : "", GetModeDesc(static_cast<CINE_UPDATEMODE>(m_nUpdateMode)));
}

bool TCine_Position::IsEventDataEqual(TCine_Event* pEvent)
{
	bool bEqual = false;



	if (TCine_Interp::IsEventDataEqual(pEvent))
	{
		TCine_Position* pOther = rtti_cast<TCine_Position>(pEvent);
		if (pOther)
		{
			bEqual = pOther->m_vPosition == m_vPosition && pOther->m_bHoldToNextEvent == m_bHoldToNextEvent;
		}
	}
	return bEqual;
}



























TString TCine_Rotation::GetValue()
{
	return TString("(%0.2f, %0.2f, %0.2f)%s %s", m_vRotation.x, m_vRotation.y, m_vRotation.z, m_bHoldToNextEvent ? " [Hold]" : "", GetModeDesc(static_cast<CINE_UPDATEMODE>(m_nUpdateMode)));
}

bool TCine_Rotation::IsEventDataEqual(TCine_Event* pEvent)
{




	TCine_Rotation* pOther = rtti_cast<TCine_Rotation>(pEvent);




	return pOther ? pOther->m_vRotation == m_vRotation : 0;
}

void TCine_Rotation::Serialize(TArchive& aArchive)
{

	TCine_Interp::Serialize(aArchive);

	aArchive << m_vRotation;

	if (aArchive.version > 0x52003)
	{
		aArchive << m_nUpdateMode;
	}
}


























TString TCine_LocalRotation::GetValue()
{
	return TString("(%0.2f, %0.2f, %0.2f)%s", m_vRotation.x, m_vRotation.y, m_vRotation.z, m_bHoldToNextEvent ? " [Hold]" : "");
}

bool TCine_LocalRotation::IsEventDataEqual(TCine_Event* pEvent)
{




	TCine_LocalRotation* pOther = rtti_cast<TCine_LocalRotation>(pEvent);




	return pOther ? pOther->m_vRotation == m_vRotation : 0;
}

void TCine_LocalRotation::Serialize(TArchive& aArchive)
{
	TCine_Interp::Serialize(aArchive);
	aArchive << m_vRotation;
}

















void TCine_LookAt::Serialize(TArchive& aArchive)
{
	TCine_Interp::Serialize(aArchive);

	if (aArchive.IsReading())
	{
		int nID;

		aArchive << nID;
		m_pLookAtObject = reinterpret_cast<IObject*>(nID);

		m_bObjectPointerContainsID = true;
	}
	else
	{
		int nID = m_pLookAtObject ? m_pLookAtObject->GetID() : -1;

		aArchive << nID;
	}
}

void TCine_LookAt::UpdateIDLinks(TIDLinkHash& aIDLinkHash)
{


	if (m_bObjectPointerContainsID)
	{
		m_pLookAtObject = rtti_cast<IObject>(aIDLinkHash.Find(reinterpret_cast<unsigned int>(m_pLookAtObject)));
		m_bObjectPointerContainsID = false;
	}

}

bool TCine_LookAt::IsInstanceRef(IInstance* pInstance)
{
	return m_pLookAtObject == pInstance;
}

void TCine_LookAt::UpdateInstanceRef(IInstance* pOldInstance, IInstance* pNewInstance)
{


	if (m_pLookAtObject == pOldInstance)
	{
		m_pLookAtObject = rtti_cast<IObject>(pNewInstance);
	}
}




void TCine_LookAt::AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray) { aInstanceArray.Add(m_pLookAtObject); }


TString TCine_LookAt::GetValue()
{
#ifndef _DEBUG
	Abort(TString("This function not diefined in final build"));
	return TString();
#else
	if (m_pLookAtObject)
		return TString("%s (%d)", m_pLookAtObject->m_instanceName.ToCharPtr(), m_pLookAtObject->GetID());
	return TString("Undefined (-1)");

#endif
}



TVector TCine_LookAt::GetOrientation()
{

	return TVector(0.0f, 0.0f, 0.0f);
}



















void TCine_Scale::Serialize(TArchive& aArchive)
{

	TCine_Interp::Serialize(aArchive);

	aArchive << m_vScale;

	if (aArchive.version <= 0x5200b)
	{
		int nUpdateMode = 0;
		aArchive << nUpdateMode;
	}
}

TString TCine_Scale::GetValue()
{
	return TString("(%0.2f, %0.2f, %0.2f)%s", m_vScale.x, m_vScale.y, m_vScale.z, m_bHoldToNextEvent ? " [Hold]" : "");
}

bool TCine_Scale::IsEventDataEqual(TCine_Event* pEvent)
{
	bool bEqual = false;



	if (TCine_Interp::IsEventDataEqual(pEvent))
	{
		TCine_Scale* pOther = rtti_cast<TCine_Scale>(pEvent);
		if (pOther)
		{
			bEqual = pOther->m_vScale == m_vScale && pOther->m_bHoldToNextEvent == m_bHoldToNextEvent;
		}
	}
	return bEqual;
}















void TCine_Trigger::Serialize(TArchive& aArchive)
{
	TCine_Event::Serialize(aArchive);

	if (aArchive.IsReading())
	{
		if (aArchive.version >= 0x42001)
		{
			int nObjectCount;
			aArchive << nObjectCount;
			m_dTriggerObjects.SetLength(nObjectCount, 0);

			for (int i = 0; i < nObjectCount; ++i)
			{
				int nID;
				aArchive << nID;

				m_dTriggerObjects[i] = reinterpret_cast<IObject*>(nID);
			}
		}
		else
		{
			// Older files hold a single object.
			int nID;
			aArchive << nID;

			m_dTriggerObjects.Add(reinterpret_cast<IObject*>(nID));
		}

		m_bObjectArrayContainsIDs = true;
	}
	else
	{
		int nObjectCount = m_dTriggerObjects.Length();
		aArchive << nObjectCount;

		for (int i = 0; i < m_dTriggerObjects.Length(); ++i)
		{
			int nID = m_dTriggerObjects[i]->GetID();
			aArchive << nID;
		}
	}

	if (aArchive.version > 0x41006)
	{
		aArchive << m_bUntrigger;
	}

	if (aArchive.version > 0x51003)
	{
		aArchive << m_bDontTriggerWhenSkipping;
		aArchive << m_bUntriggerAtEndOfCutscene;
	}
}























bool TCine_Trigger::IsInstanceRef(IInstance* pInstance)
{
	unsigned char bReturn = false; // a byte flag: retail tests it for bool on return

	for (int i = 0, nCount = m_dTriggerObjects.Length(); i < nCount; ++i)
	{
		if (m_dTriggerObjects[i] == pInstance)
		{
			bReturn = true;
			break;
		}
	}

	return bReturn;
}

void TCine_Trigger::UpdateInstanceRef(IInstance* pOldInstance, IInstance* pNewInstance)
{


	for (int i = 0, nCount = m_dTriggerObjects.Length(); i < nCount; ++i)
	{
		if (m_dTriggerObjects[i] == pOldInstance)
		{
			m_dTriggerObjects[i] = rtti_cast<IObject>(pNewInstance);

			if (!m_dTriggerObjects[i])
			{
				m_dTriggerObjects.Remove(i);
			}

			break;
		}
	}
}

void TCine_Trigger::AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray)
{


	for (int i = 0, nCount = m_dTriggerObjects.Length(); i < nCount; ++i)
	{
		aInstanceArray.Add(m_dTriggerObjects[i]);
	}
}

TString TCine_Trigger::GetValue()
{
#ifndef _DEBUG
	Abort(TString("This function not diefined in final build"));
	return TString();








#endif
}

// UNWRITTEN: bool TCine_Trigger::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime)
// {
// 	if (m_dTriggerObjects.Length())
// 	{
// 		for (int i = 0; i < m_dTriggerObjects.Length(); ++i)
// 		{
// 			IObject* pTriggerObject = m_dTriggerObjects.At(i);
// 			if (!pTriggerObject)
// 				continue;

// 			if (IStandard->base.pIF->pStaticParams)
// 			{
// 				if (!m_bDontTriggerWhenSkipping || !TGO::Cine_IsCutsceneSkipping())
// 					IObject::GlobalSendTrigger(pTriggerObject, m_bUntrigger, pOwner, false, 0, false);
// 			}
// 			else if (TGO::RunningEditor() && !m_bUntrigger)
// 			{
// 				pTriggerObject->SlayEd_Trigger();
// 			}
// 		}

// 		if (IStandard->base.pIF->pStaticParams && m_bUntriggerAtEndOfCutscene)
// 			static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->AddCutsceneUntriggerItems(m_dTriggerObjects);
// 	}

// 	return false;
// }








bool TCine_Trigger::IsEventDataEqual(TCine_Event* pEvent)
{
	TCine_Trigger* pTrigger = rtti_cast<TCine_Trigger>(pEvent);

	return pTrigger ? pTrigger->m_bObjectArrayContainsIDs == m_bObjectArrayContainsIDs && m_dTriggerObjects == pTrigger->m_dTriggerObjects && pTrigger->m_bUntrigger == m_bUntrigger && pTrigger->m_bDontTriggerWhenSkipping == m_bDontTriggerWhenSkipping && (pTrigger->m_bUntriggerAtEndOfCutscene && m_bUntriggerAtEndOfCutscene) : 0; // both end-of-cutscene flags must be set, as in SHH
}


















void TCine_SequenceTrigger::Serialize(TArchive& aArchive)
{
	TCine_Event::Serialize(aArchive);

	if (aArchive.IsReading())
	{
		int nID;
		aArchive << nID;
		m_pTriggerObject = reinterpret_cast<IObject*>(nID);

		if (aArchive.version < 0x42001)
		{
			bool bUntrigger;
			aArchive << bUntrigger;
		}

		m_bObjectPointerContainsID = true;
	}
	else
	{
		int nID = m_pTriggerObject ? m_pTriggerObject->GetID() : -1;
		aArchive << nID;
	}

	aArchive << m_strSequenceName;

	if (aArchive.version > 0x4100a)
	{
		aArchive << m_bRelative;
	}
}


void TCine_SequenceTrigger::UpdateIDLinks(TIDLinkHash& aIDLinkHash)
{


	if (m_bObjectPointerContainsID)
	{
		m_pTriggerObject = rtti_cast<IObject>(aIDLinkHash.Find(reinterpret_cast<unsigned int>(m_pTriggerObject)));

		m_bObjectPointerContainsID = false;
	}
}

bool TCine_SequenceTrigger::IsInstanceRef(IInstance* pInstance)
{
	return m_pTriggerObject == pInstance;
}

void TCine_SequenceTrigger::UpdateInstanceRef(IInstance* pOldInstance, IInstance* pNewInstance)
{


	if (m_pTriggerObject == pOldInstance)
	{
		m_pTriggerObject = rtti_cast<IObject>(pNewInstance);
	}
}




void TCine_SequenceTrigger::AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray) { aInstanceArray.Add(m_pTriggerObject); }


TString TCine_SequenceTrigger::GetValue()
{
#ifndef _DEBUG
	Abort(TString("This function not diefined in final build"));
	return TString();





#endif
}

bool TCine_SequenceTrigger::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime)
{
	if (m_pTriggerObject)
	{
		if (IStandard->base.pIF->pStaticParams)
		{
			IObject::GlobalSendTrigger(m_pTriggerObject, false, m_pTriggerObject, true, &m_strSequenceName, m_bRelative);
		}
	}

	return false;
}

bool TCine_SequenceTrigger::IsEventDataEqual(TCine_Event* pEvent)
{
	TCine_SequenceTrigger* pTrigger = rtti_cast<TCine_SequenceTrigger>(pEvent);

	return pTrigger ? pTrigger->m_pTriggerObject == m_pTriggerObject && !StrICmp(*pTrigger->m_strSequenceName, *m_strSequenceName) && pTrigger->m_bRelative == m_bRelative : 0;
}

















void TCine_AnimationTrigger::Serialize(TArchive& aArchive)
{
	TCine_Event::Serialize(aArchive);

	aArchive << m_strAnimationName;
	aArchive << m_fTweenSecs;


	aArchive << m_nSkipFrames;

	if (aArchive.version <= 0x51008)
	{
		m_nSkipFrames = -1;
	}
	if (aArchive.version > 0x42012)
	{
		aArchive << m_fScriptSpeedScale;
	}
	if (aArchive.version > 0x52007)
	{
		aArchive << m_bDisableAutomaticPlaybackSpeedAdjustment;
	}
}
TString TCine_AnimationTrigger::GetValue()
{
	TString strValue;
	strValue.Set("%s (%.2f) %.2fx ", *m_strAnimationName, m_fTweenSecs, m_fScriptSpeedScale);

	return strValue;
}

// UNWRITTEN: bool TCine_AnimationTrigger::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime)
// {
// 	bool bReturn = false;

// 	IEntity* pEntity = rtti_cast<IEntity>(pOwner);
// 	if (pEntity)
// 	{
// 		if (IStandard->base.pIF->pStaticParams)
// 		{
// 			TAnimPreview* pAnimPreview = pEntity->GetAnimPreview();
// 			if (pAnimPreview)
// 			{
// 				pAnimPreview->m_nAnimPreviewFrame = 0;
// 				pAnimPreview->m_fAnimPreviewElapsed = 0.0f;
// 			}

// 			ICharacter* pChar = rtti_cast<ICharacter>(pEntity);
// 			if (!pChar)
// 			{
// 				ICinematicsPlayer* pCinePlayer = rtti_cast<ICinematicsPlayer>(pEntity);
// 				if (pCinePlayer)
// 				{
// 					pChar = rtti_cast<ICharacter>(TGO::GetPlayer());
// 				}
// 			}

// 			if (pChar)
// 			{
// 				TString str(m_strAnimationName);
// 				int idx = str.InStr(" ");
// 				if (idx != -1)
// 					str.SetLength(idx);

// 				if (!pChar->TriggerToSequence(0, *str, m_fTweenSecs, m_nSkipFrames, false, m_fScriptSpeedScale, false))
// 					TGO::UIMessage(TString("Character of type '%s', id %d attempted to trigger to sequence '%s', but was unsuccessful", pChar->GetScriptName(), pChar->id, *str), true, 0.0f, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), false);

// 				pChar->m_bCinematicApplySpeedScale = !m_bDisableAutomaticPlaybackSpeedAdjustment;
// 			}
// 			else
// 			{
// 				Warning(WARNING_LevelDesign, TString("TCine_AnimationTrigger::DoEvent : Animation Sequence '%s' not found in character '%s'", *m_strAnimationName, pChar->m_instanceName.ToCharPtr()));
// 			}
// 		}
// 		else
// 		{
// 			if (UpdatePreview(pEntity, fBeginTime, fEndTime))
// 				bReturn = true;
// 		}
// 	}
// 	return bReturn;
// }

































































bool TCine_AnimationTrigger::IsEventDataEqual(TCine_Event* pEvent)
{
	TCine_AnimationTrigger* pTrigger = rtti_cast<TCine_AnimationTrigger>(pEvent);

	return pTrigger ? !StrICmp(*pTrigger->m_strAnimationName, *m_strAnimationName) && pTrigger->m_fTweenSecs == m_fTweenSecs && pTrigger->m_nSkipFrames == m_nSkipFrames && pTrigger->m_fScriptSpeedScale == m_fScriptSpeedScale : 0;
}

// UNWRITTEN: float TCine_AnimationTrigger::GetAnimationTime() const
// {
// 	float length = 3.0f;
// 	if (TGO::RunningEditor())
// 	{
// 		char buffer[256];
// 		char lock[256];
// 		int nBuffer = 0;
// 		bool bInParen = false;
// 		for (int i = 0; i < m_strAnimationName.Length(); i++)
// 		{
// 			if ((*m_strAnimationName)[i] == '(')
// 				bInParen = true;
// 			else if ((*m_strAnimationName)[i] == ')')
// 				break;
// 			else if (bInParen)
// 			{
// 				buffer[nBuffer] = (*m_strAnimationName)[i];
// 				nBuffer++;
// 			}
// 		}
// 		buffer[nBuffer] = '\0';
// 		sprintf(lock, "AnimationNew\\%s", buffer);
// 		Abort("REsource manager: NYI");
// 		if (length == 0.0f)
// 		{
// 			sprintf(lock, "Animation\\%s", buffer);
// 			Abort(TString("REsource manager: NYI"));
// 		}
// 	}
// 	float scriptScale = 1.0f;
// 	int idx = m_strAnimationName.InStr("[");
// 	if (idx != -1)
// 	{
// 		TString temp(&(*m_strAnimationName)[idx + 1]);
// 		idx = temp.InStr("]");
// 		if (idx != -1)
// 			temp.SetLength(idx);
// 		scriptScale = temp.ToFloat();
// 	}
// 	return length / (m_fScriptSpeedScale * scriptScale);
// }

























































































































































































































































































































































































































TCine_FOV::TCine_FOV()
{
	m_fFOV = TGCoreInterface::GetGCoreInterface()->GetDefaultFOV();
}

bool TCine_FOV::IsEventDataEqual(TCine_Event* pEvent)
{
	TCine_FOV* pCineFOV = rtti_cast<TCine_FOV>(pEvent);

	return pCineFOV ? pCineFOV->m_fFOV == m_fFOV : 0;
}

void TCine_FOV::Serialize(TArchive& aArchive)
{
	if (aArchive.IsReading() && aArchive.version < 0x52006)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);
	aArchive << m_fFOV;
}




















bool TCine_TimeScale::IsEventDataEqual(TCine_Event* pEvent)
{
	TCine_TimeScale* pCineTimeScale = rtti_cast<TCine_TimeScale>(pEvent);

	return pCineTimeScale ? pCineTimeScale->m_fTimeScale == m_fTimeScale : 0;
}

void TCine_TimeScale::Serialize(TArchive& aArchive)
{
	if (aArchive.IsReading() && aArchive.version < 0x52006)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);
	aArchive << m_fTimeScale;
}




















bool TCine_Alpha::IsEventDataEqual(TCine_Event* pEvent)
{
	TCine_Alpha* pCineAlpha = rtti_cast<TCine_Alpha>(pEvent);

	return pCineAlpha ? pCineAlpha->m_fAlpha == m_fAlpha : 0;
}

void TCine_Alpha::Serialize(TArchive& aArchive)
{
	if (aArchive.IsReading() && aArchive.version < 0x52006)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);
	aArchive << m_fAlpha;
}




















bool TCine_Fade::IsEventDataEqual(TCine_Event* pEvent)
{
	TCine_Fade* pCineFade = rtti_cast<TCine_Fade>(pEvent);

	return pCineFade ? pCineFade->m_rgbaColor == m_rgbaColor : 0;
}

void TCine_Fade::Serialize(TArchive& aArchive)
{
	if (aArchive.IsReading() && aArchive.version < 0x52006)
		TCine_Event::Serialize(aArchive);
	else
		TCine_Interp::Serialize(aArchive);
	aArchive << m_rgbaColor;
}





















// UNWRITTEN: bool TCine_CharInterpReset::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime)
// {
// 	if (IStandard->base.pIF->pStaticParams)
// 	{
// 		ICharacter* pCharacter = rtti_cast<ICharacter>(pOwner);
// 		if (!pCharacter)
// 		{
// 			ICinematicsPlayer* pCinematicsPlayer = rtti_cast<ICinematicsPlayer>(pOwner);
// 			if (pCinematicsPlayer)
// 			{
// 				pCharacter = rtti_cast<ICharacter>(TGO::GetPlayer());
// 			}
// 		}
// 		if (pCharacter)
// 		{
// 			pCharacter->Mtx_SnapInterpolation();
// 		}
// 	}




// 	return false;
// }














// UNWRITTEN: void TCine_Dialog::Serialize(TArchive& aArchive)
// {
// 	TCine_Event::Serialize(aArchive);






// 	if (aArchive.version > 0x42011)
// 	{
// 		aArchive << m_strType;
// 		aArchive << m_strSpeakerTag;
// 		aArchive << m_strListenerTag;
// 		aArchive << m_strLineTag;
// 	}
// 	if (aArchive.version >= 0x50100 && (aArchive.version > 0x50101 || b_dummy_world_load))
// 	{
// 		aArchive << m_bFreezeCinematic;
// 		aArchive << m_bUseDialogueEngineCamera;
// 	}
// }
// UNWRITTEN: bool TCine_Dialog::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime)
// {
// 	if (IStandard->base.pIF->pStaticParams && !TGO::Cine_IsCutsceneSkipping())
// 	{
// 		if (m_nPlayingThread && !TGO::Interface_DialogueEngine()->IsThreadPlaying(m_nPlayingThread))
// 			m_nPlayingThread = 0;

// 		if (!m_nPlayingThread)
// 		{
// 			TString temp;

// 			m_nPlayingThread = TGO::Interface_DialogueEngine()->PlayDialog(0, m_strType, m_strLineTag, m_strListenerTag, m_strSpeakerTag, temp);




// 			if (m_nPlayingThread)
// 			{
// 				enum { THREAD_FREEZE_CINEMATIC = 0x01000000, THREAD_CGC = 0x02000000 }; // Names inferred from the cinematic fields and IsCGCPlaying.
// 				int nFlags = 0;
// 				if (m_bFreezeCinematic)
// 					nFlags |= THREAD_FREEZE_CINEMATIC;
// 				if (m_bUseDialogueEngineCamera)
// 					nFlags |= THREAD_CGC;
// 				TGO::Interface_DialogueEngine()->SetThreadFlags(m_nPlayingThread, nFlags);
// 			}
// 		}
// 	}






// 	return false;
// }
bool TCine_Dialog::IsEventDataEqual(TCine_Event* pEvent) // NONMATCHING: one instruction short of retail in the string comparisons
{
	TCine_Dialog* pCineDialog = rtti_cast<TCine_Dialog>(pEvent);

	return pCineDialog ? m_strType == pCineDialog->m_strType && m_strSpeakerTag == pCineDialog->m_strSpeakerTag && m_strListenerTag == pCineDialog->m_strListenerTag && m_strLineTag == pCineDialog->m_strLineTag : 0;
}

TString TCine_Dialog::GetValue()
{
	TString strReturn;

	if (!m_strType.IsEmpty())
	{
		strReturn.Append(TString("[%s] ", *m_strType));
	}

	if (!m_strSpeakerTag.IsEmpty())
	{
		strReturn.Append(TString("Speaker: %s", *m_strSpeakerTag));
	}

	if (!m_strLineTag.IsEmpty())
	{
		if (!strReturn.IsEmpty())
		{
			strReturn.Append(", ");
		}
		strReturn.Append(TString("Line: %s", *m_strLineTag));
	}

	if (!m_strListenerTag.IsEmpty())
	{
		if (!strReturn.IsEmpty())
		{
			strReturn.Append(", ");
		}
		strReturn.Append(TString("Listener: %s", *m_strListenerTag));
	}


	return strReturn;
}





















TString TCine_Ghost::GetValue()
{
	TString strValue;
	if (m_bUnghost)
		strValue.Set("[Unghost]");

	return strValue;
}

bool TCine_Ghost::IsEventDataEqual(TCine_Event* pEvent)
{
	TCine_Ghost* pCineGhost = rtti_cast<TCine_Ghost>(pEvent);

	return pCineGhost ? m_bUnghost == pCineGhost->m_bUnghost : 0;
}

bool TCine_Ghost::DoEvent(IObject* pObject, float fBeginTime, float fEndTime)
{
	if (IStandard->base.pIF->pStaticParams && pObject)
	{
		if (m_bUnghost)
		{
			pObject->UnGhost();
		}
		else
		{
			pObject->Ghost();
		}
	}

	return false;
}














void TCine_SequenceSwitch::Serialize(TArchive& aArchive)
{
	TCine_Event::Serialize(aArchive);

	aArchive << m_strSequence;
	aArchive << m_fProbability;
	aArchive << m_bResetSplineTime;

	if (aArchive.IsReading())
	{
		int nID;
		aArchive << nID;
		m_pEnabler = reinterpret_cast<IEnabler*>(nID);

		m_bObjectPointerContainsID = true;
	}
	else
	{
		int nID = m_pEnabler ? m_pEnabler->GetID() : -1;
		aArchive << nID;
	}
}

void TCine_SequenceSwitch::UpdateIDLinks(TIDLinkHash& aIDLinkHash)
{


	if (m_bObjectPointerContainsID)
	{
		m_pEnabler = rtti_cast<IEnabler>(aIDLinkHash.Find(reinterpret_cast<unsigned int>(m_pEnabler)));

		m_bObjectPointerContainsID = false;
	}
}

TString TCine_SequenceSwitch::GetValue() // NONMATCHING: register choice only; it matched while AdjustTick was SHH's draft, so it depends on functions compiled before it
{
	TString strEnabler;
	if (m_pEnabler)
		strEnabler.Set(" [%d]", m_pEnabler->GetID());

	return TString("%s%s %.2f", *m_strSequence, *strEnabler, m_fProbability);
}

bool TCine_SequenceSwitch::DoEvent(IObject* pOwner, float fBeginTime, float fEndTime)
{


	if (IStandard->base.pIF->pStaticParams)
	{
		bool bTrigger = false;

		if (m_fProbability > TGO::Rand(1.0f) || (m_pEnabler && m_pEnabler->m_enabled))
			bTrigger = true;

		if (bTrigger)
		{
			IObject::GlobalSendTrigger(pOwner, false, pOwner, true, &m_strSequence, false);
		}
	}

	return false;
}

bool TCine_SequenceSwitch::IsEventDataEqual(TCine_Event* pEvent)
{
	TCine_SequenceSwitch* pSwitch = rtti_cast<TCine_SequenceSwitch>(pEvent);
	return pSwitch && StrCmp(*m_strSequence, *pSwitch->m_strSequence) == 0 && m_pEnabler == pSwitch->m_pEnabler && m_fProbability == pSwitch->m_fProbability;
}
