#include "TCinematics.h"
#include "TCinematic.h"
#include "IObject.h"
#include "TCine_Events.h"
#include "StdMathHomogeneousMatrix.h"
#include "TKeyframe.h"
#include "SequenceUsageTracker.h"
#include "GO.h"











TCinematics::~TCinematics()
{
	ClearAndDelete(m_aCinematicList);
}

void TCinematics::Init(IObject* pObject)
{
	if (m_aCineEventData.m_pObject != pObject)
	{
		m_aCineEventData.m_pObject = pObject;
		Mtx_SetInitial(pObject->Mtx_GetWorld());
	}




}

void TCinematics::InitInLevel()
{
	for (int i = 0, len = m_aCinematicList.Length(); i < len; ++i)
	{
		m_aCinematicList[i]->InitInLevel();
	}

	TCine_Event::ReleaseEventMap();
}

void TCinematics::SetInitialParentPosition(const TVector& vPosition)
{
	m_aCineEventData.m_fLastParentTime = -FLT_MAX;
	m_aCineEventData.m_tmLastParent.Identity();
}

void TCinematics::GatherSequences(TSequenceUsageTracker* pSequences)
{
	TCinematicList& list = m_aCinematicList;
	for (int i = 0; i < list.Length(); ++i)
	{
		TCinematic* pCinematic = list[i];

		for (TCinematic::iterator i = pCinematic->begin(); i != pCinematic->end(); ++i)
		{
			for (int j = 0; j < i.Length(); ++j)
			{
				TCine_AnimationTrigger* pTrig = rtti_cast<TCine_AnimationTrigger>(i[j]);
				if (pTrig)
				{
					TString str = pTrig->m_strAnimationName;
					int idx = str.InStr(" ");
					if (idx != -1)
						str.SetLength(idx);

					pSequences->Mesh_InsertSequence(*str);
				}
			}
		}
	}
}

void TCinematics::SetCurrentCinematic(int nIndex)
{
	m_nCurrentCinematic = nIndex;
}

TCinematicList& TCinematics::GetCinematicList()
{
	return m_aCinematicList;
}

bool TCinematics::IsLocalIdentity() const
{
	return m_aCinematicList[m_nCurrentCinematic]->IsLocalIdentity();
}






const TMatrix4& TCinematics::Mtx_GetInitial() const
{
	return m_aCineEventData.m_tmInitial;
}

TMatrix4 TCinematics::Mtx_GetLocal(float fTime)
{
	return m_aCinematicList[m_nCurrentCinematic]->Mtx_GetLocal(fTime);
}

TMatrix4 TCinematics::Mtx_GetKeyframeRelative(float fTime)
{
	return m_aCinematicList[m_nCurrentCinematic]->Mtx_GetKeyframeRelative(fTime);
}






















int TCinematics::NewCinematic(const char* pszName)
{
	TCinematic* pCinematic = new TCinematic;

	pCinematic->m_pCineEventData = &m_aCineEventData;
	pCinematic->m_strName = pszName;

	TCine_Position aCinePosition;

	aCinePosition.m_fTime = 0.0f;
	aCinePosition.m_vPosition.Set(0.0f, 0.0f, 0.0f);
	pCinematic->AddEvent(aCinePosition.Duplicate(), true, false);

	TCine_Rotation aCineRotation;

	aCineRotation.m_fTime = 0.0f;
	aCineRotation.m_vRotation.Set(0.0f, 0.0f, 0.0f);
	pCinematic->AddEvent(aCineRotation.Duplicate(), true, false);

	TCine_LocalRotation aCineLocalRotation;

	aCineLocalRotation.m_fTime = 0.0f;
	aCineLocalRotation.m_vRotation.Set(0.0f, 0.0f, 0.0f);
	pCinematic->AddEvent(aCineLocalRotation.Duplicate(), true, false);

	pCinematic->UpdateLargestSingleEventCount();

	return m_aCinematicList.Add(pCinematic);
}

int TCinematics::NewCinematic(TKeyframe* pKeyframe)
{
	int nReturn = NewCinematic(*pKeyframe->m_strName);
	TCinematic* pCinematic = m_aCinematicList[nReturn];

	pCinematic->m_pCineEventData = &m_aCineEventData;
	pCinematic->SetPivot(pKeyframe->m_vPivot);

	if (int iTotal = pKeyframe->GetKeyframeCount())
	{
		for (int ii = 0; ii < iTotal; ++ii)
		{
			TKeyData* pKeyData = pKeyframe->GetRefKeyframeData(ii);
			TCine_Position aCinePosition;

			aCinePosition.m_fTime = pKeyData->m_fTime;
			aCinePosition.m_vPosition = pKeyData->m_vPosition;
			pCinematic->AddEvent(aCinePosition.Duplicate(), true, false);

			TCine_Rotation aCineRotation;

			aCineRotation.m_fTime = pKeyData->m_fTime;
			aCineRotation.m_vRotation = pKeyData->m_vAngle;
			pCinematic->AddEvent(aCineRotation.Duplicate(), true, false);

			TCine_LocalRotation aCineLocalRotation;

			aCineLocalRotation.m_fTime = pKeyData->m_fTime;
			aCineLocalRotation.m_vRotation = pKeyData->m_vAngle;
			pCinematic->AddEvent(aCineLocalRotation.Duplicate(), true, false);
		}
	}
	else
	{
		TCine_Position aCinePosition;

		aCinePosition.m_fTime = 0.0f;
		aCinePosition.m_vPosition.Set(0.0f, 0.0f, 0.0f);
		pCinematic->AddEvent(aCinePosition.Duplicate(), true, false);

		TCine_Rotation aCineRotation;

		aCineRotation.m_fTime = 0.0f;
		aCineRotation.m_vRotation.Set(0.0f, 0.0f, 0.0f);
		pCinematic->AddEvent(aCineRotation.Duplicate(), true, false);

		TCine_LocalRotation aCineLocalRotation;

		aCineLocalRotation.m_fTime = 0.0f;
		aCineLocalRotation.m_vRotation.Set(0.0f, 0.0f, 0.0f);
		pCinematic->AddEvent(aCineLocalRotation.Duplicate(), true, false);
	}

	pCinematic->EnableLooping(pKeyframe->m_bLoop);
	pCinematic->UpdateLargestSingleEventCount();

	return nReturn;
}






























TCinematic* TCinematics::GetCurrentCinematic()
{
	return m_aCinematicList[m_nCurrentCinematic];
}











bool TCinematics::IsCinematicValid(int nIndex) const
{
	return nIndex >= 0 && nIndex < m_aCinematicList.Length();
}

TCinematic* TCinematics::GetCinematic(int nIndex)
{
	return m_aCinematicList[nIndex];
}

int TCinematics::Find(const char* pszItem)
{
	int nReturn = -1;
	const char* pszSearch = pszItem;

	if (!StrLen(pszSearch))
	{
		if (m_aCinematicList.Length() == 1)
		{
			nReturn = 0;
		}
		else
		{
			pszSearch = "Default";
		}
	}

	if (nReturn == -1)
	{
		for (int ii = 0, iTotal = m_aCinematicList.Length(); ii < iTotal; ++ii)
		{
			if (m_aCinematicList[ii]->m_strName == pszSearch)
			{
				nReturn = ii;
				break;
			}
		}
	}

	return nReturn;
}

TVector TCinematics::GetPivot()
{
	return GetCurrentCinematic()->GetPivot();
}




































void TCinematics::EnableLooping(bool bEnable)
{
	GetCurrentCinematic()->EnableLooping(bEnable);
}

bool TCinematics::IsLooping()
{
	return GetCurrentCinematic()->IsLooping();
}

bool TCinematics::IsTransformationApplicable()
{
	return GetCurrentCinematic()->IsTransformationApplicable();
}

void TCinematics::SetTimeScale(float fTimeScale)
{
	m_aCineEventData.m_fTimeScale = fTimeScale;
}

float TCinematics::GetTimeScale() const
{
	return m_aCineEventData.m_fTimeScale;
}

bool TCinematics::Elapse(float fTime)
{
	return GetCurrentCinematic()->Elapse(fTime * m_aCineEventData.m_fTimeScale);
}

void TCinematics::PausedTick()
{
	GetCurrentCinematic()->PausedTick();
}

bool TCinematics::SetTime(float fTime)
{
	return GetCurrentCinematic()->SetTime(fTime);
}

float TCinematics::GetTime() const
{
	return m_aCineEventData.m_fTime;
}


bool TCinematics::IsDone()
{
	bool bReturn = false;
	if (IsCurrentCinematicValid())
	{
		TCinematic* pCinematic = GetCurrentCinematic();

		if (!pCinematic->IsLooping())
		{
			if (GetTimeScale() > 0.0f)
			{
				if (GetTime() > pCinematic->GetLastEventTime())
				{
					bReturn = true;
				}
			}
			else
			{
				if (GetTime() < pCinematic->GetFirstEventTime())
				{
					bReturn = true;
				}
			}
		}
	}

	return bReturn;
}






TAnimPreviewData& TCinematics::GetAnimPreviewData()
{
	return m_aAnimPreviewData;
}






















































void TCinematics::UpdateIDLinks(TIDLinkHash& aIDLinkHash)
{
	for (int ii = 0, iTotal = m_aCinematicList.Length(); ii < iTotal; ++ii)
	{
		m_aCinematicList[ii]->UpdateIDLinks(aIDLinkHash);
	}
}

bool TCinematics::IsInstanceRef(IInstance* pInstance)
{
	bool bReturn = false;

	for (int ii = 0, iTotal = m_aCinematicList.Length(); ii < iTotal; ++ii)
	{
		if (m_aCinematicList[ii]->IsInstanceRef(pInstance))
		{
			bReturn = true;
			break;
		}
	}

	return bReturn;
}

void TCinematics::UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew)
{
	for (int ii = 0, iTotal = m_aCinematicList.Length(); ii < iTotal; ++ii)
	{
		m_aCinematicList[ii]->UpdateInstanceRef(pInstanceOld, pInstanceNew);
	}
}

void TCinematics::AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray)
{
	for (int ii = 0, iTotal = m_aCinematicList.Length(); ii < iTotal; ++ii)
	{
		m_aCinematicList[ii]->AccumulateInstanceRef(aInstanceArray);
	}
}

void TCinematics::Serialize(TArchive& aArchive)
{
	if (aArchive.IsReading())
	{
		ClearAndDelete(m_aCinematicList);
	}

	aArchive << m_aCinematicList;

	if (aArchive.IsReading())
	{
		for (int ii = 0, iTotal = m_aCinematicList.Length(); ii < iTotal; ++ii)
		{
			m_aCinematicList[ii]->m_pCineEventData = &m_aCineEventData;
			m_aCinematicList[ii]->OnPropChanged();
		}
	}
}

TArchive& operator<<(TArchive& aArchive, TCinematics*& pCinematics)
{
	bool bValid = pCinematics ? 1 : 0;

	// The flag says whether cinematics follow. Reading starts from nothing, so
	// whatever the pointer held goes first.






	if (aArchive.IsReading())
	{
		delete pCinematics;
		pCinematics = 0;
	}

	aArchive << bValid;

	if (bValid)
	{
		if (aArchive.IsReading() && !pCinematics)
		{
			pCinematics = new TCinematics;
		}

		pCinematics->Serialize(aArchive);
	}

	return aArchive;
}

bool TCinematics::SerializeSaveGame(TArchive& aArchive)
{
	bool bTag = aArchive.Tag("TCinematics");

	if (!bTag)
		return false;
	aArchive << m_cinematicSpeed;
	aArchive << m_bPositionLocked;
	aArchive << m_bOrientationLocked;
	aArchive << m_nCurrentCinematic;

	aArchive << m_aCineEventData.m_fLastParentTime;
	aArchive << m_aCineEventData.m_fTime;
	aArchive << m_aCineEventData.m_fTimeScale;
	m_aCineEventData.m_tmInitial.Serialize(aArchive);
	TVector dummy(0.0f, 0.0f, 0.0f);
	aArchive << dummy;
	int id = 0;
	if (m_aCineEventData.m_pObject)
		id = m_aCineEventData.m_pObject->GetID();
	aArchive << id;
	m_aCineEventData.m_pObject = TGO::GetObject(id);

	return true;
}