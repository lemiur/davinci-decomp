#include "TCinematic.h"
#include "TCine_Events.h"
#include "IObject.h"
#include "GO.h"
#include "StdArchive.h"
#include "StdHash.h"
#include "StdMathTrig.h"
#include "StdMathVector.h"
#include "StdAssert.h"
#include "EGInterface.h"
#include "StdGlobalParams.h"
#include "TGCoreInterface.h"






TCineList::~TCineList()
{
	RemoveAllEvents();
}


void TCineList::InitInLevel()
{}

void TCineList::RemoveAllEvents()
{
	for (iterator i = Begin(); i != End(); ++i)
	{

		TCine_Event* pEvent = *i;
		TCine_Event::RemoveEvent(pEvent);
	}

	Clear();
	m_iLastAccess = iterator();
}

void TCineList::UpdateIDLinks(TIDLinkHash& aIDLinkHash)
{
	for (TEventIterator i = begin(); i != end(); ++i)
	{
		(*i)->UpdateIDLinks(aIDLinkHash);
	}
}

bool TCineList::IsInstanceRef(IInstance* pInstance)
{
	bool bReturn = false;

	for (TEventIterator i = begin(); i != end(); ++i)
	{
		if ((*i)->IsInstanceRef(pInstance))
		{
			bReturn = true;
			break;
		}
	}

	return bReturn;
}

void TCineList::UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew)
{
	for (TEventIterator i = begin(); i != end(); ++i)
	{
		(*i)->UpdateInstanceRef(pInstanceOld, pInstanceNew);
	}
}

void TCineList::AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray)
{
	for (TEventIterator i = begin(); i != end(); ++i)
	{
		(*i)->AccumulateInstanceRef(aInstanceArray);
	}
}

void TCineList::SerializeEvent(TCine_Event* pEvent)
{
	TCine_Event::AddEvent(pEvent);
}

void TCineList::AddEvent(TCine_Event* pEvent)
{
	TCine_Event* pEventPrev = TCine_Event::FindEvent(pEvent->GetID());

	if (pEvent->GetID() <= 0 || (pEventPrev && pEventPrev != pEvent))
	{
		pEvent->NewID();
	}

	m_iLastAccess = GetLastEvent(pEvent->m_fTime);

	if (m_iLastAccess != End())
	{
		++m_iLastAccess;
		m_iLastAccess = Insert(m_iLastAccess, pEvent);
	}
	else
	{
		m_iLastAccess = Insert(GetFirstEvent(pEvent->m_fTime), pEvent);
	}
	TCine_Event::AddEvent(pEvent);
}

void TCineList::ApplyEvent(TCine_Event* pEvent)
{
	RemoveEvent(pEvent, false);
	AddEvent(pEvent);
}

void TCineList::RemoveEvent(TCine_Event* pEvent, bool bDelete)
{
	TCine_Event::RemoveEvent(pEvent);











	m_iLastAccess = Remove(pEvent);






}



float TCineList::GetFirstEventTime() const
{ return !IsEmpty() ? GetFirstItem()->GetBeginTime() : FLT_MAX; }


float TCineList::GetLastEventTime() const
{ return !IsEmpty() ? GetLastItem()->GetEndTime() : 0.0f; }


float TCineList::GetNextEventTime(float fTime)
{
	float fNextTime = FLT_MAX;

	TCine_Event::AdjustTick(fTime, false);

	if (m_iLastAccess == End() || (*m_iLastAccess)->m_fTime > fTime)
	{
		m_iLastAccess = Begin();
	}

	for (; m_iLastAccess != End(); ++m_iLastAccess)
	{
		if ((*m_iLastAccess)->m_fTime > fTime)
		{
			fNextTime = (*m_iLastAccess)->m_fTime;
			break;
		}
	}

	return fNextTime;
}

float TCineList::GetPrevEventTime(float fTime)
{
	float fPrevTime = -FLT_MAX;

	TCine_Event::AdjustTick(fTime, false);

	if (m_iLastAccess == End() || (*m_iLastAccess)->m_fTime < fTime)
	{
		m_iLastAccess = Last();
	}

	for (; m_iLastAccess != End(); --m_iLastAccess)
	{
		if ((*m_iLastAccess)->m_fTime < fTime)
		{
			fPrevTime = (*m_iLastAccess)->m_fTime;
			break;
		}
	}

	return fPrevTime;
}

float TCineList::GetEventTimeFromIndex(unsigned int index)
{
	int i = 0;
	iterator iEvent = Begin();
	TCine_Event* pEvent = 0;

	for (; iEvent != End(); ++iEvent)
	{
		pEvent = *iEvent;
		if (i == index)
		{ break; }
		++i;
	}

	return pEvent ? pEvent->m_fTime : 0.0f;
}

bool TCineList::UpdateEventList(TArray<TCine_Event*>& aEventList, float fTime)
{
	bool bReturn = false;

	TCine_Event::AdjustTick(fTime, false);

	for (iterator iEvent = GetFirstEvent(fTime); iEvent != End(); ++iEvent)
	{
		bReturn = true;

		if (MathIsEqual((*iEvent)->m_fTime, fTime, 0.001f))
		{
			aEventList.Add(*iEvent);
		}
		else
		{
			break;
		}
	}

	return bReturn;
}

TCineList::iterator TCineList::FindEvent(TCine_Event* pEvent)
{
	iterator iReturn = Begin();
	for (; iReturn != End(); ++iReturn)
	{
		if ((*iReturn)->GetID() == pEvent->GetID())
		{
			break;
		}
	}

	return iReturn;
}

TCineList::iterator TCineList::GetFirstEvent(float fTime)
{
	TCine_Event::AdjustTick(fTime, false);
	fTime -= 0.001f;

	if (m_iLastAccess == End() || (*m_iLastAccess)->m_fTime >= fTime)
	{
		m_iLastAccess = Begin();
	}

	for (; m_iLastAccess != End(); ++m_iLastAccess)
	{
		if ((*m_iLastAccess)->m_fTime >= fTime)
		{
			break;
		}
	}

	return m_iLastAccess;
}

TCineList::iterator TCineList::GetLastEvent(float fTime)
{
	TCine_Event::AdjustTick(fTime, false);
	fTime += 0.001f;

	if (m_iLastAccess == End() || (*m_iLastAccess)->m_fTime <= fTime)
	{
		m_iLastAccess = Last();
	}

	for (; m_iLastAccess != End(); --m_iLastAccess)
	{
		if ((*m_iLastAccess)->m_fTime <= fTime)
		{
			break;
		}
	}

	return m_iLastAccess;
}

TCineList::iterator TCineList::GetFirstEventOfType(float fTime, int nType)
{
	iterator iEvent = GetLastEvent(fTime);

	for (; iEvent != End(); ++iEvent)
	{
		if (nType == (*iEvent)->GetEventType())
		{
			break;
		}
	}

	return iEvent;
}

TCineList::iterator TCineList::GetLastEventOfType(float fTime, int nType)
{
	iterator iEvent = GetLastEvent(fTime);

	for (; iEvent != End(); --iEvent)
	{
		if (nType == (*iEvent)->GetEventType())
		{
			break;
		}
	}

	return iEvent;
}





// UNWRITTEN: bool TCineInstantEventList::Elapse(TCineElapse& aCineElapse)
// {
// 	bool bReturn = false;
// 	if (aCineElapse.m_aElapseZone.m_fBeginTime <= aCineElapse.m_aElapseZone.m_fEndTime)
// 	{
// 		if (aCineElapse.m_aElapseZone.m_fBeginTime <= GetLastEventTime())
// 		{
// 			for (iterator iEvent = Begin(); iEvent != End(); ++iEvent)
// 			{
// 				float fBeginTime = (*iEvent)->GetBeginTime();
// 				float fEndTime = (*iEvent)->GetEndTime();
// 				if (IStandard->base.pIF->pStaticParams)
// 					fEndTime = fBeginTime;
// 				if (aCineElapse.m_aElapseZone.m_fBeginTime <= fEndTime &&
// 					(aCineElapse.m_aElapseZone.m_fEndTime > fBeginTime ||
// 					(aCineElapse.m_aElapseZone.m_fEndTime == fBeginTime && aCineElapse.m_aElapseZone.m_fEndTime >= GetLastEventTime())))
// 				{
// 					if (!aCineElapse.m_bJog || (*iEvent)->IsJoggable())
// 					{
// 						static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->_LogEvent(*iEvent, &aCineElapse);
// 						if ((*iEvent)->DoEvent(aCineElapse.m_pEventData->m_pObject, aCineElapse.m_aElapseZone.m_fBeginTime, aCineElapse.m_aElapseZone.m_fEndTime))
// 							bReturn = true;
// 					}
// 				}
// 			}
// 		}
// 	}
// 	else
// 	{
// 		if (aCineElapse.m_aElapseZone.m_fBeginTime >= GetFirstEventTime())
// 		{
// 			for (iterator iEvent = Begin(); iEvent != End(); ++iEvent)
// 			{
// 				float fBeginTime = (*iEvent)->GetBeginTime();
// 				float fEndTime = (*iEvent)->GetEndTime();
// 				if (IStandard->base.pIF->pStaticParams)
// 					fEndTime = fBeginTime;
// 				if (aCineElapse.m_aElapseZone.m_fBeginTime >= fBeginTime &&
// 					(aCineElapse.m_aElapseZone.m_fEndTime < fEndTime ||
// 					(aCineElapse.m_aElapseZone.m_fEndTime == fEndTime && aCineElapse.m_aElapseZone.m_fEndTime <= GetFirstEventTime())))
// 				{
// 					if (!aCineElapse.m_bJog || (*iEvent)->IsJoggable())
// 					{
// 						static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->_LogEvent(*iEvent, &aCineElapse);
// 						if ((*iEvent)->DoEvent(aCineElapse.m_pEventData->m_pObject, aCineElapse.m_aElapseZone.m_fBeginTime, aCineElapse.m_aElapseZone.m_fEndTime))
// 							bReturn = true;
// 					}
// 				}
// 			}
// 		}
// 	}
// 	return bReturn;
// }




































// UNWRITTEN: bool TCineAnimationTriggerList::Elapse(TCineElapse& aCineElapse)
// {
// 	bool bElapsed = TCineInstantEventList::Elapse(aCineElapse);

// 	if (!bElapsed && TGO::RunningEditor())
// 	{
// 		TAnimPreviewData& preview = aCineElapse.m_pEventData->m_pObject->m_pCinematics->GetAnimPreviewData();

// 		preview.m_strAnimPreview.Empty();
// 		preview.m_nAnimPreviewMode = 0;
// 	}

// 	return bElapsed;
// }





void TCineInterpolatedEventList::AddEvent(TCine_Event* pEvent)
{
	if (IsValidType(pEvent->GetEventType()))
	{
		TDList<TCine_Event*>::iterator iEvent = GetFirstEvent(pEvent->m_fTime);

		if (iEvent != End() && MathIsEqual((*iEvent)->m_fTime, pEvent->m_fTime, 0.001f))
		{
			pEvent->SetID((*iEvent)->GetID());
			RemoveEvent(*iEvent, true);
		}

		TCineList::AddEvent(pEvent);
	}
}

bool TCineInterpolatedEventList::GetInterpolation(float fTime, TCineInterpolatedEventList::TEventInterp& aEventInterp)
{
	bool bReturn = false;

	TCine_Event::AdjustTick(fTime, false);

	TDList<TCine_Event*>::iterator iNext = GetFirstEvent(fTime);

	if (iNext == End())
	{
		iNext = Last();
	}

	if (iNext != End())
	{
		TDList<TCine_Event*>::iterator iPrev = iNext;

		if ((*iNext)->m_fTime > fTime)
		{
			--iPrev;

			if (iPrev == End())
			{
				iPrev = iNext;
			}
		}

		aEventInterp.m_pInterpPrev = static_cast<TCine_Interp*>(*iPrev);
		aEventInterp.m_pInterpNext = static_cast<TCine_Interp*>(*iNext);

		if (iNext == iPrev || aEventInterp.m_pInterpPrev->m_bHoldToNextEvent)
		{
			aEventInterp.m_fPercentage = 0.0f;
		}
		else
		{
			float fLinear = (fTime - aEventInterp.m_pInterpPrev->m_fTime) / (aEventInterp.m_pInterpNext->m_fTime - aEventInterp.m_pInterpPrev->m_fTime);
			float fSmooth = (MSin((fLinear * 180.0f - 90.0f) * 0.017453292f) + 1.0f) * 0.5f;
			float fTimeInterp = (fLinear < 0.5f) ? aEventInterp.m_pInterpPrev->m_fTimeInterp : aEventInterp.m_pInterpNext->m_fTimeInterp;

			aEventInterp.m_fPercentage = fSmooth * fTimeInterp + fLinear * (1.0f - fTimeInterp);
		}

		bReturn = true;
	}

	return bReturn;
}





// UNWRITTEN: void TCinePositionList::InitInLevel()
// {
// 	if (m_aSpline.userFrames.Length() == 1 && m_aSpline.userFrames[0]->time == 0.0 && static_cast<TKBPosKeyframe*>(m_aSpline.userFrames[0])->position.IsZero())
// 		m_aSpline.RemoveAll();
// 	m_canSkip = m_aSpline.IsEmpty();
// }






void TCinePositionList::AddEvent(TCine_Event* pEvent)
{
	TCineInterpolatedEventList::AddEvent(pEvent);
	ResetSpline();
}

void TCinePositionList::ApplyEvent(TCine_Event* pEvent)
{
	TCineList::ApplyEvent(pEvent);
	ResetSpline();
}
















void TCinePositionList::InsertKeyframe(TCine_Position* pPosition, float fTime)
{
	TKBParameters aParameters;

	aParameters.tension = 0.0f;
	aParameters.continuity = pPosition->m_fContinuity - 1.0f;
	aParameters.bias = 0.0f;

	m_aSpline.InsertKeyframe(fTime, pPosition->m_vPosition, &aParameters, false, 0);
}

void TCinePositionList::RemoveEvent(TCine_Event* pEvent, bool bDelete)
{
	TCineList::RemoveEvent(pEvent, bDelete);
	ResetSpline();
}

// UNWRITTEN: void TCinePositionList::Transform(TMatrix4x4& tm)
// {
// 	for (iterator i = Begin(); i != End(); ++i)

// 	{
// 		TCine_Position* pPosition = static_cast<TCine_Position*>(*i);
// 		pPosition->m_vPosition = tm * pPosition->m_vPosition;
// 	}

// 	ResetSpline();
// }



































































































TVector TCinePositionList::GetPosition(float fTime)
{
	TVector vReturn(0.0f, 0.0f, 0.0f);


	int len = Length();
	if (len == 0)
		return vReturn;

	if (m_aSpline.IsEmpty())
		return vReturn;
	TEventInterp aEventInterp;
	if (GetInterpolation(fTime, aEventInterp))
	{










		fTime = static_cast<float>(GetIndex(aEventInterp.m_pInterpPrev)) + aEventInterp.m_fPercentage;

		m_aSpline.Interpolate(fTime, vReturn, true);
	}

	return vReturn;
}


float TCinePositionList::GetDistance(float fPrevTime, float fNextTime, int nSteps)
{
	float fReturn = 0.0f;

	if (fNextTime > fPrevTime)
	{
		float fInc = (fNextTime - fPrevTime) / static_cast<float>(nSteps);

		fNextTime = fPrevTime + fInc;

		for (int ii = 0; ii < nSteps; ++ii)
		{
			fReturn += (GetPosition(fNextTime) - GetPosition(fPrevTime)).Length();

			fPrevTime = fNextTime;
			fNextTime += fInc;
		}
	}

	return fReturn;
}

void TCinePositionList::GetSurroundingEvents(float fTime, TCine_Position*& pPrev, TCine_Position*& pNext)
{
	iterator iEvent = GetLastEvent(fTime);

	pPrev = iEvent != End() ? static_cast<TCine_Position*>(*iEvent) : 0;
	++iEvent;
	pNext = iEvent != End() ? static_cast<TCine_Position*>(*iEvent) : 0;
}



























void TCinePositionList::EnableLooping(bool bEnable)
{
	ResetSpline();
}











TVector TCineOrientationList::GetRotation(float fTime)
{
	TVector vReturn(0.0f, 0.0f, 0.0f);

	int nLength = Length();
	if (nLength == 1)
		return static_cast<TCine_Orientation*>(*Begin())->GetOrientation();
	if (nLength == 0)
		return vReturn;

	TEventInterp aEventInterp;

	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_Orientation* pPrev = static_cast<TCine_Orientation*>(aEventInterp.m_pInterpPrev);
		TCine_Orientation* pNext = static_cast<TCine_Orientation*>(aEventInterp.m_pInterpNext);

		vReturn = pPrev->GetOrientation() + (pNext->GetOrientation() - pPrev->GetOrientation()) * aEventInterp.m_fPercentage;
	}

	return vReturn;
}





TVector TCineLocalRotationList::GetRotation(float fTime)
{
	TVector vReturn(0.0f, 0.0f, 0.0f);
	TEventInterp aEventInterp;

	int nLength = Length();
	if (nLength == 1)
		return static_cast<TCine_LocalRotation*>(*Begin())->GetOrientation();
	if (nLength == 0)
		return vReturn;

	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_LocalRotation* pPrev = static_cast<TCine_LocalRotation*>(aEventInterp.m_pInterpPrev);
		TCine_LocalRotation* pNext = static_cast<TCine_LocalRotation*>(aEventInterp.m_pInterpNext);

		vReturn = pPrev->GetOrientation() + (pNext->GetOrientation() - pPrev->GetOrientation()) * aEventInterp.m_fPercentage;
	}

	return vReturn;
}





TVector TCineScaleList::GetScale(float fTime)
{
	TVector vReturn(1.0f, 1.0f, 1.0f);
	TEventInterp aEventInterp;

	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_Scale* pPrev = static_cast<TCine_Scale*>(aEventInterp.m_pInterpPrev);
		TCine_Scale* pNext = static_cast<TCine_Scale*>(aEventInterp.m_pInterpNext);

		vReturn = pPrev->GetScale() + (pNext->GetScale() - pPrev->GetScale()) * aEventInterp.m_fPercentage;
	}

	return vReturn;
}






// UNWRITTEN: bool TCineFOVList::Elapse(TCineElapse& aCineElapse)
// {
// 	if (Length() > 0)
// 	{
// 		float fFOV = GetFOV(aCineElapse.m_aElapseZone.m_fEndTime);


// 		if (IStandard->base.pIF->pStaticParams)
// 		{
// 			TGO::Interface_MasterCamera()->SetTempFOV(fFOV);
// 		}
// 	}

// 	return false;
// }



float TCineFOVList::GetFOV(float fTime)
{
	float fReturn = TGCoreInterface::GetGCoreInterface()->GetDefaultFOV();
	TEventInterp aEventInterp;

	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_FOV* pFOVPrev = static_cast<TCine_FOV*>(aEventInterp.m_pInterpPrev);
		TCine_FOV* pFOVNext = static_cast<TCine_FOV*>(aEventInterp.m_pInterpNext);

		float fFOVPrev = pFOVPrev->GetFOV();
		float fFOVNext = pFOVNext->GetFOV();

		float fDefault = TGCoreInterface::GetGCoreInterface()->GetDefaultFOV();
		if (IStandard->base.pIF->pStaticParams)
		{
			fDefault = IStandard->base.pIF->pDynamicParams->fov;
		}

		if (0.0f == fFOVPrev)
		{
			fFOVPrev = fDefault;
		}

		if (0.0f == fFOVNext)
		{
			fFOVNext = fDefault;
		}

		fReturn = fFOVPrev + (fFOVNext - fFOVPrev) * aEventInterp.m_fPercentage;
	}

	return fReturn;
}





bool TCineTimeScaleList::Elapse(TCineElapse& aCineElapse)
{
	if (Length() > 0)
	{
		float fScale = GetTimeScale(aCineElapse.m_aElapseZone.m_fEndTime);


		if (IStandard->base.pIF->pStaticParams && !TGO::Cine_IsCutsceneSkipping() && fScale != 1.0f)
		{
			TGO::TimeScaleSetOneTick(fScale);
		}
	}

	return false;
}

float TCineTimeScaleList::GetTimeScale(float fTime)
{
	float fReturn = 1.0f;
	TEventInterp aEventInterp;

	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_TimeScale* pTimeScalePrev = static_cast<TCine_TimeScale*>(aEventInterp.m_pInterpPrev);
		TCine_TimeScale* pTimeScaleNext = static_cast<TCine_TimeScale*>(aEventInterp.m_pInterpNext);

		float fTimeScalePrev = pTimeScalePrev->GetTimeScale();
		float fTimeScaleNext = pTimeScaleNext->GetTimeScale();

		fReturn = fTimeScalePrev + (fTimeScaleNext - fTimeScalePrev) * aEventInterp.m_fPercentage;
	}

	return fReturn;
}





float TCineAlphaList::GetAlpha(float fTime)
{
	float fReturn = 1.0f;
	TEventInterp aEventInterp;

	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_Alpha* pAlphaPrev = static_cast<TCine_Alpha*>(aEventInterp.m_pInterpPrev);
		TCine_Alpha* pAlphaNext = static_cast<TCine_Alpha*>(aEventInterp.m_pInterpNext);

		float fAlphaPrev = pAlphaPrev->GetAlpha();
		float fAlphaNext = pAlphaNext->GetAlpha();

		fReturn = fAlphaPrev + (fAlphaNext - fAlphaPrev) * aEventInterp.m_fPercentage;
	}

	return fReturn;
}





// UNWRITTEN: bool TCineFadeList::Elapse(TCineElapse& aCineElapse)
// {
// 	if (Length() > 0)
// 	{
// 		TRGBA rgbaFade = GetFade(aCineElapse.m_aElapseZone.m_fEndTime);
// 		if (IStandard->base.pIF->pStaticParams && !static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetFader().IsFading() && !aCineElapse.m_bJog)
// 			TRnd2DPrim::FullScreenRectangle(rgbaFade, true, 0.0f, true, TRndScene::GetDefaultUI2DListID());
// 	}
// 	return false;
// }




















void TCineFadeList::PausedTick()
{
}

TRGBA TCineFadeList::GetFade(float fTime)
{
	TRGBA aReturn(0.0f, 0.0f, 0.0f, 0.0f);
	TEventInterp aEventInterp;

	if (GetInterpolation(fTime, aEventInterp))
	{
		TCine_Fade* pFadePrev = static_cast<TCine_Fade*>(aEventInterp.m_pInterpPrev);
		TCine_Fade* pFadeNext = static_cast<TCine_Fade*>(aEventInterp.m_pInterpNext);




		if (!pFadePrev->IsEventDataEqual(pFadeNext))
			aReturn = pFadePrev->GetFade() + (pFadeNext->GetFade() - pFadePrev->GetFade()) * aEventInterp.m_fPercentage;
	}

	return aReturn;
}





TCinematic::TCinematic()
	: m_isLocalIdentity(false), m_noScalePresent(false), m_firstEventTime(FLT_MAX), m_lastEventTime(0.0f)
{
	m_pCineEventData = 0;

	m_nSingleEventCount = 0;
	m_vPivot.Set(0.0f, 0.0f, 0.0f);
	m_bLoop = false;
	m_bInvertRotations = false;

	m_aCineListList.Add(&m_aCinePositionList);
	m_aCineListList.Add(&m_aCineOrientationList);
	m_aCineListList.Add(&m_aCineLocalRotationList);
	m_aCineListList.Add(&m_aCineScaleList);
	m_aCineListList.Add(&m_aCineFOVList);
	m_aCineListList.Add(&m_aCineFadeList);
	m_aCineListList.Add(&m_aCineTimeScaleList);
	m_aCineListList.Add(&m_aCineAlphaList);
	m_aCineListList.Add(&m_aCineAnimationTriggerList);
	m_aCineListList.Add(&m_aCineEventList);
}















void TCinematic::CacheFirstLastEventTimes()
{
	m_firstEventTime = FindFirstEventTime();
	m_lastEventTime = FindLastEventTime();
}

TCinematic& TCinematic::operator=(const TCinematic& aCinematic)
{
	m_isLocalIdentity = false;
	m_noScalePresent = false;
	m_firstEventTime = aCinematic.m_firstEventTime;
	m_lastEventTime = aCinematic.m_lastEventTime;
	m_nSingleEventCount = aCinematic.m_nSingleEventCount;
	m_strName = aCinematic.m_strName;
	m_vPivot = aCinematic.m_vPivot;
	m_bLoop = aCinematic.m_bLoop;
	m_bInvertRotations = aCinematic.m_bInvertRotations;

	m_aCinePositionList = aCinematic.m_aCinePositionList;
	m_aCineOrientationList = aCinematic.m_aCineOrientationList;
	m_aCineLocalRotationList = aCinematic.m_aCineLocalRotationList;
	m_aCineScaleList = aCinematic.m_aCineScaleList;
	m_aCineFOVList = aCinematic.m_aCineFOVList;
	m_aCineFadeList = aCinematic.m_aCineFadeList;
	m_aCineTimeScaleList = aCinematic.m_aCineTimeScaleList;
	m_aCineAlphaList = aCinematic.m_aCineAlphaList;
	m_aCineAnimationTriggerList = aCinematic.m_aCineAnimationTriggerList;
	m_aCineEventList = aCinematic.m_aCineEventList;

	return *this;
}

void TCinematic::Copy(const TCinematic& aCinematic)
{
	m_isLocalIdentity = false;
	m_noScalePresent = false;
	m_firstEventTime = aCinematic.m_firstEventTime;
	m_lastEventTime = aCinematic.m_lastEventTime;
	m_nSingleEventCount = aCinematic.m_nSingleEventCount;
	m_strName = aCinematic.m_strName;
	m_vPivot = aCinematic.m_vPivot;
	m_bLoop = aCinematic.m_bLoop;
	m_bInvertRotations = aCinematic.m_bInvertRotations;

	for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
	{
		m_aCineListList[i]->RemoveAllEvents();
	}

	for (int i = 0, nCount = aCinematic.m_aCineListList.Length(); i < nCount; ++i)
	{
		TCineList* pList = aCinematic.m_aCineListList[i];

		for (TCineList::TEventIterator iEvent = pList->Begin(); iEvent != pList->End(); ++iEvent)
		{
			AddEvent((*iEvent)->Duplicate(), true, false);
		}
	}

	UpdateLargestSingleEventCount();
}

void TCinematic::InitInLevel()
{
	m_aCinePositionList.InitInLevel();
}

// UNWRITTEN: void TCinematic::Serialize(TArchive& aArchive)
// {
// 	aArchive << m_strName;
// 	aArchive << m_vPivot;
// 	aArchive << m_bLoop;

// 	if (m_strName.Length() == 0)
// 	{
// 		m_strName = TString("Default", this);
// 		Warning(WARNING_LevelDesign, TString("ERROR: Cinematic sequence has no name: naming it %s.", m_strName.GetBufPtr()));
// 	}

// 	if (aArchive.version < 0x5200e)
// 	{
// 		if (aArchive.IsReading())
// 		{
// 			TDList<TCine_Event*> aAllList;
// 			int nCount = 0;

// 			aArchive << nCount;

// 			for (int ii = 0; ii < nCount; ++ii)
// 			{
// 				TString strName;

// 				aArchive << strName;

// 				TDList<TCine_Event*> aList;

// 				aList.Serialize(aArchive);



// 				aAllList.Insert(aAllList.End(), aList);

// 			}

// 			for (TCineList::TEventIterator iEvent = aAllList.Begin(); iEvent != aAllList.End(); ++iEvent)

// 				AddEvent(*iEvent, true, false);


// 			EnableLooping(m_bLoop);
// 		}
// 		else
// 		{
// 			ASSERT(false);
// 		}
// 	}
// 	else
// 	{
// 		if (aArchive.IsReading())
// 		{
// 			m_aCinePositionList.EnableSplineReset(false);

// 			int nCount = 0;

// 			aArchive << nCount;

// 			for (int ii = 0; ii < nCount; ++ii)
// 			{
// 				TCine_Event* pEvent = 0;

// 				aArchive << pEvent;
// 				AddEvent(pEvent, true, false);
// 			}

// 			m_aCinePositionList.EnableSplineReset(true);
// 			EnableLooping(m_bLoop);

// 		}

// 		else
// 		{
// 			int nCount = GetEventCount();

// 			aArchive << nCount;

// 			for (TCinematic::iterator iEvent = begin(); iEvent != end(); ++iEvent)
// 			{
// 				for (int ii = 0, iTotal = iEvent.Length(); ii < iTotal; ++ii)
// 					aArchive << iEvent.At(ii);
// 			}
// 		}
// 	}

// 	UpdateLargestSingleEventCount();
// }

void TCinematic::UpdateIDLinks(TIDLinkHash& aIDLinkHash)
{
	for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
	{
		m_aCineListList[i]->UpdateIDLinks(aIDLinkHash);
	}
}

bool TCinematic::IsInstanceRef(IInstance* pInstance)
{
	bool bReturn = false;

	for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
	{
		if (m_aCineListList[i]->IsInstanceRef(pInstance))
		{
			bReturn = true;
			break;
		}
	}

	return bReturn;
}

void TCinematic::UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew)
{
	for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
	{
		m_aCineListList[i]->UpdateInstanceRef(pInstanceOld, pInstanceNew);
	}
}

void TCinematic::AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray)
{
	for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
	{
		m_aCineListList[i]->AccumulateInstanceRef(aInstanceArray);
	}
}

int TCinematic::GetEventCount()
{
	int nEventCount = 0;

	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		nEventCount += m_aCineListList[i]->GetEventCount();
	}

	return nEventCount;
}

bool TCinematic::AddEvent(TCine_Event* pEvent)
{
	return AddEvent(pEvent, false, true);
}

// UNWRITTEN: bool TCinematic::AddEvent(TCine_Event* pEvent, bool bMinTick, bool bUpdateLargest)
// {
// 	bool bReturn = false;
// 	if (pEvent)
// 	{
// 		if (!m_pCineEventData || GetOwner()->Cine_IsEventTypeSupported(pEvent->GetEventType()))
// 		{
// 			if (TCine_Event::IsValidTime(pEvent))
// 			{
// 				TCine_Event::AdjustTick(pEvent->m_fTime, !bMinTick);
// 				for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
// 				{
// 					if (m_aCineListList[i]->IsValidType(pEvent->GetEventType()))
// 					{
// 						m_aCineListList[i]->AddEvent(pEvent);
// 						break;
// 					}
// 				}
// 				if (bUpdateLargest)
// 					UpdateLargestSingleEventCount();
// 				pEvent->OnPropChanged(this);
// 				bReturn = true;
// 			}
// 		}
// 	}
// 	CacheFirstLastEventTimes();
// 	return bReturn;
// }













// UNWRITTEN: void TCinematic::ApplyEvent(TCine_Event* pEvent)
// {
// 	TCine_Event::AdjustTick(pEvent->m_fTime, true);

// 	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
// 	{
// 		if (m_aCineListList[i]->IsValidType(pEvent->GetEventType()))
// 		{
// 			m_aCineListList[i]->ApplyEvent(pEvent);
// 			break;
// 		}
// 	}

// 	pEvent->OnPropChanged(this);


// 	UpdateLargestSingleEventCount();
// 	CacheFirstLastEventTimes();
// }

void TCinematic::RemoveEvent(TCine_Event* pEvent)
{
	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		if (m_aCineListList[i]->IsValidType(pEvent->GetEventType()))
		{
			m_aCineListList[i]->RemoveEvent(pEvent, true);
			break;
		}
	}

	UpdateLargestSingleEventCount();
	CacheFirstLastEventTimes();
}

void TCinematic::ApplyPosition(TCine_Position& aCinePosition)
{
	bool shouldAdd = true;
	TCine_Position* pPos = static_cast<TCine_Position*>(GetSimilarEvent(&aCinePosition, eventCurrent));

	if (pPos)
	{
		if (MathIsEqual(pPos->m_fTime, aCinePosition.m_fTime, 0.001f))
		{
			shouldAdd = false;
		}
		else if (pPos->m_fTime > aCinePosition.m_fTime)
		{
			pPos = static_cast<TCine_Position*>(GetSimilarEvent(&aCinePosition, eventPrev));
		}
	}
	else
	{
		pPos = static_cast<TCine_Position*>(GetSimilarEvent(&aCinePosition, eventPrev));
	}

	if (shouldAdd)
	{
		if (pPos)
		{
			aCinePosition.m_fContinuity = pPos->m_fContinuity;
		}

		AddEvent(aCinePosition.Duplicate());
	}
	else
	{
		pPos->m_vPosition = aCinePosition.m_vPosition;
		ApplyEvent(pPos);
	}
}

TCine_Event* TCinematic::GetSimilarEvent(TCine_Event* pEvent, TCinematic::EEventOrder eOrder)
{
	TCine_Event* pReturn = 0;

	if (!pEvent->IsInstantEvent())
	{
		for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
		{
			TCineList* pList = m_aCineListList[i];

			if (!pList->IsEmpty() && pList->IsValidType(pEvent->GetEventType()))
			{
				TCineList::TEventIterator iEvent = pList->GetFirstEvent(pEvent->m_fTime);

				if (eOrder == eventPrev)
				{
					if (iEvent != pList->Begin() && iEvent != pList->End())
					{
						--iEvent;
						pReturn = *iEvent;
					}
				}
				else
				{
					if (iEvent != pList->End())
					{
						if (iEvent != pList->Begin() && (*iEvent)->m_fTime > pEvent->m_fTime)
						{
							--iEvent;
						}

						if (eOrder == eventNext)
						{
							while (iEvent != pList->End() && (*iEvent)->m_fTime <= pEvent->m_fTime)
							{
								++iEvent;
							}
						}
					}

					if (iEvent == pList->End())
					{
						iEvent = pList->Last();
					}

					pReturn = *iEvent;
				}

				break;
			}
		}
	}

	return pReturn;
}

void TCinematic::EnableLooping(bool bEnable)
{
	m_bLoop = bEnable;

	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		m_aCineListList[i]->EnableLooping(m_bLoop);
	}
}

void TCinematic::UpdateLargestSingleEventCount()
{
	m_nSingleEventCount = 0;

	if (m_aCinePositionList.Length())
	{
		m_nSingleEventCount++;
	}

	if (m_aCineOrientationList.Length())
	{
		m_nSingleEventCount++;
	}

	if (m_aCineLocalRotationList.Length())
	{
		m_nSingleEventCount++;
	}

	if (m_aCineScaleList.Length())
	{
		m_nSingleEventCount++;
	}

	if (m_aCineFOVList.Length())
	{
		m_nSingleEventCount++;
	}

	if (m_aCineTimeScaleList.Length())
	{
		m_nSingleEventCount++;
	}

	if (m_aCineFadeList.Length())
	{
		m_nSingleEventCount++;
	}

	if (m_aCineAlphaList.Length())
	{
		m_nSingleEventCount++;
	}

	if (m_aCineAnimationTriggerList.Length())
	{
		m_nSingleEventCount++;
	}

	float fPrevTime = -FLT_MAX;
	int nEventCount = 0;
	int nTempCount = 0;

	for (TCineList::TEventIterator iEvent = m_aCineEventList.Begin(); iEvent != m_aCineEventList.End(); ++iEvent)
	{
		if (MathIsEqual((*iEvent)->m_fTime, fPrevTime, 0.001f))


			nTempCount++;
		else
		{
			fPrevTime = (*iEvent)->m_fTime;
			nTempCount = 1;
		}

		nEventCount = MMax(nEventCount, nTempCount);
	}

	m_nSingleEventCount += nEventCount;
}

int TCinematic::GetSingleEventCount()
{
	return m_nSingleEventCount;
}

int TCinematic::GetEventLevel(TCine_Event* pEvent)
{
	int nLevel = 0;

	for (int i = 0, nCount = m_aCineListList.Length() - 1; i < nCount; ++i)
	{
		TCineList* pList = m_aCineListList[i];

		if (pList->IsValidType(pEvent->GetEventType()))
		{
			break;
		}
		else if (pList->GetEventCount() != 0)
		{
			++nLevel;
		}
	}

	if (pEvent->IsInstantEvent())
	{
		TArray<TCine_Event*> aEventList;

		m_aCineEventList.UpdateEventList(aEventList, pEvent->m_fTime);

		for (int i = 0, nCount = aEventList.Length(); i < nCount; ++i)
		{
			if (aEventList[i] == pEvent)
			{
				break;
			}

			++nLevel;
		}
	}

	return nLevel;
}

float TCinematic::GetEventBeginTime(TCine_Event* pEvent)
{
	return pEvent->GetBeginTime();
}

float TCinematic::GetEventEndTime(TCine_Event* pEvent)
{
	float fEndTime = pEvent->GetEndTime();

	if (pEvent->IsInterpolatedEvent())
	{
		if (TCine_Event* pNextEvent = GetSimilarEvent(pEvent, eventNext))
		{
			TCine_Interp* pPrevious = static_cast<TCine_Interp*>(pEvent);

			if (!pPrevious->m_bHoldToNextEvent && !pEvent->IsEventDataEqual(pNextEvent))
			{
				fEndTime = pNextEvent->GetBeginTime();
			}
		}
	}

	return fEndTime;
}







float TCinematic::FindFirstEventTime() const
{
	float fFirstTime = FLT_MAX;

	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		fFirstTime = MMin(fFirstTime, m_aCineListList[i]->GetFirstEventTime());
	}

	return fFirstTime;
}

float TCinematic::FindLastEventTime() const
{
	float fLastTime = m_aCineListList.Length() ? -FLT_MAX : 0.0f;

	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		fLastTime = MMax(fLastTime, m_aCineListList[i]->GetLastEventTime());
	}

	return fLastTime;
}

float TCinematic::GetNextEventTime(float fTime)
{
	float fNextTime = FLT_MAX;

	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		fNextTime = MMin(fNextTime, m_aCineListList[i]->GetNextEventTime(fTime));
	}

	return fNextTime;
}

float TCinematic::GetPrevEventTime(float fTime)
{
	float fPrevTime = m_aCineListList.Length() ? -FLT_MAX : 0.0f;

	for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
	{
		fPrevTime = MMax(fPrevTime, m_aCineListList[i]->GetPrevEventTime(fTime));
	}

	return fPrevTime;
}

bool TCinematic::UpdateEventList(TArray<TCine_Event*>& aEventList, float fTime)
{
	bool bReturn = false;

	aEventList.SetLength(0, 0);

	if (fTime > -FLT_MAX && fTime < FLT_MAX)
	{
		for (int i = 0, count = m_aCineListList.Length(); i < count; ++i)
		{
			if (m_aCineListList[i]->UpdateEventList(aEventList, fTime))
			{
				bReturn = true;
			}
		}
	}

	return bReturn;
}

bool TCinematic::IsInterruptable(TCinematic* pCinematic, float& fTime)
{
	bool bReturn = false;

	if (pCinematic->IsPlaying(fTime))
	{
		if (!IsPlaying(fTime))
		{
			fTime = GetLastEventTime();
			bReturn = true;
		}
		else if (GetFirstEventTime() < pCinematic->GetFirstEventTime())
		{
			fTime = pCinematic->GetFirstEventTime();
			bReturn = true;
		}
	}

	return bReturn;
}

bool TCinematic::Elapse(float fTime)
{
	return Elapse(m_pCineEventData->m_fTime + fTime, false);
}

void TCinematic::PausedTick()
{
	for (int iList = 0, nLists = m_aCineListList.Length(); iList < nLists; ++iList)
		m_aCineListList[iList]->PausedTick();
}

bool TCinematic::SetTime(float fTime)
{
	return Elapse(fTime, true);
}

// UNWRITTEN: bool TCinematic::Elapse(float fTime, bool bJog)
// {
// 	bool bReturn = false;
// 	if ((!bJog && fTime == 0.0 && m_pCineEventData->m_fTime == 0.0) || m_pCineEventData->m_fTime != fTime)
// 	{
// 		TElapseZone aElapseZoneList[2];
// 		int count = GetElapseZones(m_pCineEventData->m_fTime, fTime, aElapseZoneList);
// 		float fElapsed = 0.0f;
// 		for (int i = 0; i < count; ++i)
// 			fElapsed += aElapseZoneList[i].m_fEndTime - aElapseZoneList[i].m_fBeginTime;
// 		m_pCineEventData->m_pObject->m_pCinematics->GetAnimPreviewData().Tick(fElapsed);
// 		TCineElapse aCineElapse;
// 		aCineElapse.m_pEventData = m_pCineEventData;
// 		aCineElapse.m_bJog = bJog;
// 		m_pCineEventData->m_fTime = fTime;
// 		for (int i = 0, nCount = m_aCineListList.Length(); i < nCount; ++i)
// 		{
// 			for (int j = 0; j < count; ++j)
// 			{
// 				aCineElapse.m_aElapseZone = aElapseZoneList[j];
// 				if (m_aCineListList[i]->Elapse(aCineElapse))
// 					bReturn = true;
// 			}
// 		}
// 	}
// 	return bReturn;
// }



















































// UNWRITTEN: int TCinematic::GetElapseZones(float fPrevTime, float fNextTime, TElapseZone aElapseZoneList[2])
// {
// 	int nReturn = 0;
// 	if (TGO::RunningEditor() && MAbs(fPrevTime - fNextTime) > MathMax(MathMax(fPrevTime, fNextTime), GetLastEventTime()) * 0.75f)
// 	{
// 		float fTemp = fPrevTime;
// 		fPrevTime = fNextTime;
// 		fNextTime = fTemp;
// 	}
// 	float fBeginTime = GetElapseTime(fPrevTime);
// 	float fEndTime = GetElapseTime(fNextTime);
// 	if (fPrevTime <= fNextTime)
// 	{
// 		if (fBeginTime <= fEndTime)
// 		{
// 			aElapseZoneList[nReturn].m_fBeginTime = fBeginTime;
// 			aElapseZoneList[nReturn].m_fEndTime = fEndTime;
// 			++nReturn;
// 		}
// 		else
// 		{
// 			aElapseZoneList[nReturn].m_fBeginTime = fBeginTime;
// 			aElapseZoneList[nReturn].m_fEndTime = GetLastEventTime();
// 			++nReturn;
// 			aElapseZoneList[nReturn].m_fBeginTime = GetFirstEventTime();
// 			aElapseZoneList[nReturn].m_fEndTime = fEndTime;
// 			++nReturn;
// 		}
// 	}
// 	else
// 	{
// 		if (fBeginTime >= fEndTime)
// 		{
// 			aElapseZoneList[nReturn].m_fBeginTime = fBeginTime;
// 			aElapseZoneList[nReturn].m_fEndTime = fEndTime;
// 			++nReturn;
// 		}
// 		else
// 		{
// 			aElapseZoneList[nReturn].m_fBeginTime = fBeginTime;
// 			aElapseZoneList[nReturn].m_fEndTime = GetFirstEventTime();
// 			++nReturn;
// 			aElapseZoneList[nReturn].m_fBeginTime = GetLastEventTime();
// 			aElapseZoneList[nReturn].m_fEndTime = fEndTime;
// 			++nReturn;
// 		}
// 	}
// 	return nReturn;
// }












































// UNWRITTEN: void TCinematic::Transform(TMatrix4x4& tm)
// {
// 	m_vPivot = tm * m_vPivot;
// 	m_aCinePositionList.Transform(tm);
// }
























TVector TCinematic::GetPosition(float fTime)
{
	if (IStandard->base.pIF->pStaticParams && fTime <= GetLastEventTime() && fTime >= GetFirstEventTime())
	{
		return m_aCinePositionList.GetPosition(fTime);
	}
	else
	{
		return m_aCinePositionList.GetPosition(GetElapseTime(fTime));
	}
}

TVector TCinematic::GetRotation(float fTime)
{
	if (m_aCineOrientationList.Length() == 1)
		return static_cast<TCine_Orientation*>(*m_aCineOrientationList.Begin())->GetOrientation();

	TVector vReturn = m_aCineOrientationList.GetRotation(GetElapseTime(fTime));

	if (IStandard->base.pIF->pStaticParams && m_bInvertRotations)
	{
		vReturn = -vReturn;
	}

	return vReturn;
}

TVector TCinematic::GetLocalRotation(float fTime)
{
	if (m_aCineLocalRotationList.Length() == 1)
		return static_cast<TCine_Orientation*>(*m_aCineLocalRotationList.Begin())->GetOrientation();

	TVector vReturn = m_aCineLocalRotationList.GetRotation(GetElapseTime(fTime));

	return vReturn;
}



// UNWRITTEN: TVector TCinematic::GetScale(float fTime)
// {
// 	if (m_noScalePresent)
// 		return s_unitScale;
// 	int nLength = m_aCineScaleList.Length();
// 	if (nLength == 1)
// 	{
// 		TVector ret = static_cast<TCine_Scale*>(*m_aCineScaleList.Begin())->GetScale();
// 		m_noScalePresent = ret.Compare(s_unitScale, 0.001f);
// 		return ret;
// 	}
// 	else if (nLength == 0)
// 	{
// 		m_noScalePresent = true;
// 		return s_unitScale;
// 	}
// 	return m_aCineScaleList.GetScale(GetElapseTime(fTime));
// }



float TCinematic::GetFOV(float fTime)
{
	return m_aCineFOVList.GetFOV(GetElapseTime(fTime));
}

float TCinematic::GetTimeScale(float fTime)
{
	return m_aCineTimeScaleList.GetTimeScale(GetElapseTime(fTime));
}

TRGBA TCinematic::GetFade(float fTime)
{
	return m_aCineFadeList.GetFade(GetElapseTime(fTime));
}

float TCinematic::GetAlpha(float fTime)
{
	return m_aCineAlphaList.GetAlpha(GetElapseTime(fTime));
}

float TCinematic::GetTimeFromClosestPosition(const TVector& pos) // NONMATCHING: SHH's draft, not yet fitted to retail
{
	return m_aCinePositionList.GetTimeFromClosestPosition(pos);
}






void TCinematic::SetPivot(const TVector& vPivot)
{
	m_vPivot = vPivot;
}

// The parent's keyframe matrix, cached until the parent's clock moves (always refreshed in the editor).
TMatrix4 TCinematic::GetParentMatrix(float fTime)
{
	IObject* pParent = m_pCineEventData->m_pObject->Hier_GetParent();

	if (pParent)
	{
		float fParentTime = pParent->Cine_GetTime();

		if (m_pCineEventData->m_fLastParentTime != fParentTime || TGO::RunningEditor())
		{
			m_pCineEventData->m_tmLastParent = pParent->Mtx_GetKeyframeHierarchyRelative(fParentTime, 0);
			m_pCineEventData->m_fLastParentTime = fParentTime;
		}
	}

	return m_pCineEventData->m_tmLastParent;
}



// UNWRITTEN: TMatrix4 TCinematic::Mtx_GetLocal(float fTime)
// {
// 	if (m_isLocalIdentity)
// 		return TMatrix4::IDENTITY;

// 	TMatrix4 tm(true);
// 	tm.InsertScale(GetScale(fTime));
// 	m_isLocalIdentity = m_noScalePresent;

// 	return tm;
// }



// UNWRITTEN: TMatrix4 TCinematic::Mtx_GetKeyframeRelative(float fTime)
// {
// 	TMatrix4 tmReturn(true);
// 	tmReturn.rl = -(m_vPivot + m_pCineEventData->m_tmInitial.rl);
// 	TVector vRotation = GetLocalRotation(fTime);
// 	if (vRotation.IsNonZero())
// 	{
// 		if (vRotation.x != 0.0)
// 			ApplyRotationToMatrix(tmReturn, m_pCineEventData->m_tmInitial.rx.Normal(), vRotation.x * 0.017453292f);
// 		if (vRotation.y != 0.0)
// 			ApplyRotationToMatrix(tmReturn, m_pCineEventData->m_tmInitial.ry.Normal(), vRotation.y * 0.017453292f);
// 		if (vRotation.z != 0.0)
// 			ApplyRotationToMatrix(tmReturn, m_pCineEventData->m_tmInitial.rz.Normal(), vRotation.z * 0.017453292f);
// 	}
// 	vRotation = GetRotation(fTime);
// 	if (vRotation.IsNonZero())
// 		ApplyRotationAnglesToMatrix(tmReturn, vRotation);
// 	if (m_aCinePositionList.CanSkip())
// 		tmReturn.rl += m_vPivot + m_pCineEventData->m_tmInitial.rl;
// 	else
// 		tmReturn.rl += m_vPivot + m_pCineEventData->m_tmInitial.rl + GetPosition(fTime);
// 	if (GetOwner()->Hier_GetParent())
// 		tmReturn *= GetParentMatrix(fTime);
// 	return tmReturn;
// }








TVector TCinematic::GetAnimationPivot(float fTime)
{
	return GetParentMatrix(fTime) * (m_pCineEventData->m_tmInitial.rl + m_vPivot + GetPosition(fTime));
}

bool TCinematic::IsTransformationApplicable()
{
	return m_pCineEventData->m_pObject->Hier_GetParent() || !(m_aCinePositionList.IsEmpty() && m_aCineOrientationList.IsEmpty() && m_aCineScaleList.IsEmpty());
}

CINE_UPDATEMODE TCinematic::GetTranslationUpdateMode()
{
	CINE_UPDATEMODE mode = CINE_UPDATEMODE_LOCKED;
	if (!TGO::Cine_IsCutsceneSkipping())
	{
		TCineList::TEventIterator it = m_aCinePositionList.GetLastEvent(GetTime());

		if (it != m_aCinePositionList.End())
		{
			if (TCine_Position* pPosition = static_cast<TCine_Position*>(*it))
			{
				mode = static_cast<CINE_UPDATEMODE>(pPosition->m_nUpdateMode);
			}
		}
	}

	return mode;
}

CINE_UPDATEMODE TCinematic::GetOrientationUpdateMode()
{
	CINE_UPDATEMODE mode = CINE_UPDATEMODE_LOCKED;
	TCineList::TEventIterator it = m_aCineOrientationList.GetLastEvent(GetTime());

	if (it != m_aCineOrientationList.End())
	{
		if (TCine_Rotation* pRotation = rtti_cast<TCine_Rotation>(*it))
		{
			mode = static_cast<CINE_UPDATEMODE>(pRotation->m_nUpdateMode);
		}
	}

	return mode;
}


// UNWRITTEN: void TCinematic::OnPropChanged()
// {
// 	for (int ii = 0, iTotal = m_aCineListList.Length(); ii < iTotal; ++ii)
// 	{
// 		TCineList* pCineList = m_aCineListList[ii];
// 		if (pCineList)
// 		{
// 			for (TCineList::TEventIterator iEvent = pCineList->Begin(); iEvent != pCineList->End(); ++iEvent)
// 			{
// 				(*iEvent)->OnPropChanged(this);
// 			}
// 		}
// 	}

// }
// UNWRITTEN: TArchive& operator<<(TArchive& aArchive, TCinematic*& pCinematic)
// {
// 	if (aArchive.IsReading())
// 	{
// 		pCinematic = new TCinematic;
// 	}

// 	pCinematic->Serialize(aArchive);
// 	return aArchive;
// }
