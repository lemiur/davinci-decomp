#include "TKeyframe.h"
#include "StdDynArray.hpp"


// TKeyframe::AddToSpline -- Add one key to the position spline with its tension, continuity and bias.
void TKeyframe::AddToSpline(const TKeyData& aKeyData)
{
	TKBParameters aParameters;
	aParameters.tension = aKeyData.GetTension();
	aParameters.continuity = aKeyData.GetContinuity();
	aParameters.bias = aKeyData.GetBias();
	m_aPosSpline.InsertKeyframe(aKeyData.m_fTime, aKeyData.m_vPosition, &aParameters, false, 0);
}





TKeyframe::TKeyframe()
{
	m_nInterpolationType = typeLinear;
	m_bLoop = false;
	m_fTotalTime = 0.0f;
	m_vPivot.Zero();
	m_timeScale = 1.0f;
	m_isPlaying = true;
	m_refKeyFrom = m_refKeyTo = -1;

	m_initialMatrix.Identity();

	m_aPosSpline.Loop(m_bLoop);

	InitKeyframeAnimation();
}

void TKeyframe::InitKeyframeAnimation()
{
	SetKeyframeTime(0.0f);
	m_nLastKeyIndex = -1;
}

void TKeyframe::SetInterpolationType(unsigned int nInterpolationType)
{
	if (m_nInterpolationType != nInterpolationType)
	{
		m_nInterpolationType = nInterpolationType;

		for (int ii = 0, nTotal = m_aKeyDataList.Length(); ii < nTotal; ++ii)
		{
			m_aKeyDataList[ii].m_nData = 0;
		}

		ResetData();
	}
}

void TKeyframe::SetLoop(bool bLoop)
{
	if (m_bLoop != bLoop)
	{
		m_bLoop = bLoop;
		ResetData();
	}
}

void TKeyframe::ResetData()
{
	m_aPosSpline.RemoveAll();
	m_aPosSpline.Loop(m_bLoop);

	if (m_nInterpolationType == typeSpline)
	{
		for (int ii = 0, nTotal = m_aKeyDataList.Length(); ii < nTotal; ++ii)
		{
			AddToSpline(m_aKeyDataList[ii]);
		}
	}
}

void TKeyframe::InsertKey(const TKeyData& aKeyData) // NONMATCHING: retail clamps nKeyIndex in 64 bits (sign-extends around the max, as a long MMax would)
{
	int nLength = m_aKeyDataList.Length();

	if (nLength && aKeyData.m_fTime <= m_aKeyDataList[nLength - 1].m_fTime)
	{
		int nKeyIndex = MMax(0, GetCurrentKeyIndex(aKeyData.m_fTime));



		if (aKeyData.m_fTime == m_aKeyDataList[nKeyIndex].m_fTime)
		{
			m_aKeyDataList[nKeyIndex] = aKeyData;
		}
		else if (aKeyData.m_fTime > m_aKeyDataList[nKeyIndex].m_fTime)
		{
			++nKeyIndex;
			m_aKeyDataList.InsertAtIndex(nKeyIndex, aKeyData);
		}
		else
		{
			m_aKeyDataList.InsertAtIndex(nKeyIndex, aKeyData);
		}

		if (m_nInterpolationType == typeSpline)
		{
			AddToSpline(aKeyData);
		}
	}
	else
	{
		m_aKeyDataList.Add(aKeyData);
	}
}

// TKeyframe::ApplyTranslation -- Move the matrix by a point.
void TKeyframe::ApplyTranslation(TMatrix4& aMatrix, const TVector& vPoint)
{
	TMatrix4 aMatrixTranslation(true);
	aMatrixTranslation.rl = vPoint;
	aMatrix *= aMatrixTranslation;
}




void TKeyframe::RemoveKey(float fTime)
{
	m_aPosSpline.RemoveKeyframe(fTime);

	for (int nIndex = 0, nKeyCount = m_aKeyDataList.Length(); nIndex < nKeyCount; ++nIndex)
	{
		if (m_aKeyDataList[nIndex].m_fTime == fTime)
		{
			m_aKeyDataList.Remove(nIndex);
			break;
		}
	}
}

// TKeyframe::GetDeltas -- The position and angle change from a key to the next one, if there is one.
bool TKeyframe::GetDeltas(int nIndex, TVector& vDeltaPosition, TVector& vDeltaAngle)
{
	bool bResult = false;

	if (nIndex >= 0 && nIndex + 1 < m_aKeyDataList.Length())
	{
		const TKeyData& aCurrent = m_aKeyDataList[nIndex];
		const TKeyData& aNext = m_aKeyDataList[nIndex + 1];
		vDeltaAngle = aNext.m_vAngle - aCurrent.m_vAngle;
		vDeltaPosition = aNext.m_vPosition - aCurrent.m_vPosition;
		bResult = true;
	}

	return bResult;
}


void TKeyframe::GetKeyframeData(TKeyData& aKeyData, float fTime)
{
	int nKeyIndex = GetCurrentKeyIndex(fTime);

	m_refKeyFrom = m_refKeyTo;
	m_refKeyTo = nKeyIndex;

	if (nKeyIndex >= 0)
	{
		aKeyData = m_aKeyDataList[nKeyIndex];
	}
	else
	{
		aKeyData.Init();
	}

	if (aKeyData.m_fTime != m_fTime)
	{
		aKeyData.m_nTriggerID = -1;
	}

	if (aKeyData.m_fTime != fTime)
	{
		int nNextKeyIndex = nKeyIndex + 1;

		if (nNextKeyIndex < m_aKeyDataList.Length())
		{
			TVector vDeltaPosition;
			TVector vDeltaAngle;

			if (GetDeltas(nKeyIndex, vDeltaPosition, vDeltaAngle))
			{
				float fTimeRatio = (fTime - aKeyData.m_fTime) / (m_aKeyDataList[nNextKeyIndex].m_fTime - aKeyData.m_fTime);

				aKeyData.m_vPosition += vDeltaPosition * fTimeRatio;
				aKeyData.m_vAngle += vDeltaAngle * fTimeRatio;
			}

			if (m_nInterpolationType == typeSpline)
			{
				m_aPosSpline.Interpolate(fTime, aKeyData.m_vPosition, false);
			}
		}

		aKeyData.m_fTime = fTime;
	}
}

void TKeyframe::GetKeyframeAnimation(TMatrix4& aMatrix, float fTimeDelta)
{
	if (m_isPlaying && fTimeDelta && m_timeScale)
	{
		fTimeDelta *= m_timeScale;
		m_fTime += fTimeDelta;

		if (fTimeDelta > 0.0f)
		{
			if (m_fTime >= m_fTotalTime)
			{
				if (m_bLoop)
				{
					if (!m_fTotalTime)
						m_fTime = 0.0f;
					else
					{
						while (m_fTime > m_fTotalTime)
							m_fTime -= m_fTotalTime;
					}
				}
				else
					m_fTime = m_fTotalTime - 0.00025f;
			}
		}
		else if (fTimeDelta < 0.0f)
		{
			if (m_fTime < 0.0f)
			{
				if (m_bLoop)
				{
					while (m_fTime < 0.0f)
						m_fTime += m_fTotalTime;
					if (m_fTime == m_fTotalTime)
						m_fTime -= 0.00025f;
				}
				else
					m_fTime = 0.0f;
			}
		}
	}

	TKeyData aKeyData;

	GetKeyframeData(aKeyData, m_fTime);
	GetKeyframeAnimation(aMatrix, aKeyData);
}

void TKeyframe::GetKeyframeAnimation(TMatrix4& aMatrix, TKeyData& aKeyData)
{
	ApplyTranslation(aMatrix, -m_vPivot);
	ApplyRotation(aMatrix, aKeyData.m_vAngle);
	ApplyTranslation(aMatrix, m_vPivot + aKeyData.m_vPosition);
}


void TKeyframe::Serialize(TArchive& aArchive)
{
	aArchive << m_fTotalTime;
	aArchive << m_bLoop;

	if (aArchive.version > 0x2003a)
	{
		aArchive << m_nInterpolationType;
	}

	if (aArchive.version > 0x20029)
	{
		aArchive << m_vPivot;
	}

	aArchive << m_aKeyDataList;

	if (aArchive.IsReading())
	{
		ResetData();
	}
}









void TKeyframe::ApplyRotation(TMatrix4& aMatrix, const TVector& vAngle)
{
	ApplyRotation(aMatrix, TVector(1.0f, 0.0f, 0.0f), vAngle.x);
	ApplyRotation(aMatrix, TVector(0.0f, 1.0f, 0.0f), vAngle.y);
	ApplyRotation(aMatrix, TVector(0.0f, 0.0f, 1.0f), vAngle.z);
}

void TKeyframe::ApplyRotation(TMatrix4& aMatrix, const TVector& vAxis, float fDegrees)
{
	float fRadians = fDegrees * 3.14159265358979323846f / 180.0f;

	float fSin = MSin(fRadians);
	float fCos = MCos(fRadians);

	TMatrix4 aMatrixRotation(true);

	aMatrixRotation.rx.x = fCos + (1.0f - fCos) * (vAxis.x * vAxis.x);
	aMatrixRotation.rx.y = (1.0f - fCos) * (vAxis.x * vAxis.y) - vAxis.z * fSin;
	aMatrixRotation.rx.z = (1.0f - fCos) * (vAxis.x * vAxis.z) + vAxis.y * fSin;

	aMatrixRotation.ry.x = (1.0f - fCos) * (vAxis.x * vAxis.y) + vAxis.z * fSin;
	aMatrixRotation.ry.y = fCos + (1.0f - fCos) * (vAxis.y * vAxis.y);
	aMatrixRotation.ry.z = (1.0f - fCos) * (vAxis.y * vAxis.z) - vAxis.x * fSin;

	aMatrixRotation.rz.x = (1.0f - fCos) * (vAxis.x * vAxis.z) - vAxis.y * fSin;
	aMatrixRotation.rz.y = (1.0f - fCos) * (vAxis.y * vAxis.z) + vAxis.x * fSin;
	aMatrixRotation.rz.z = fCos + (1.0f - fCos) * (vAxis.z * vAxis.z);

	aMatrix *= aMatrixRotation;
}

int TKeyframe::GetNextKeyIndex(float fTime)
{
	int nIndex = -1;

	if (m_aKeyDataList.Length())
	{
		nIndex = GetCurrentKeyIndex(fTime);

		if (nIndex == -1 || m_aKeyDataList[nIndex].m_fTime <= fTime)
		{
			++nIndex;
		}
	}

	return MMin(nIndex, m_aKeyDataList.Length() - 1);
}

int TKeyframe::GetCurrentKeyIndex(float fTime)
{
	if (m_aKeyDataList.Length())
	{
		int nIndex = m_nLastKeyIndex;
		int nKeyCount = m_aKeyDataList.Length();

		if (nIndex >= nKeyCount || (nIndex >= 0 && m_aKeyDataList[nIndex].m_fTime > fTime))
		{
			nIndex = -1;
		}

		for (++nIndex; nIndex < nKeyCount; ++nIndex)
		{
			if (m_aKeyDataList[nIndex].m_fTime > fTime)
			{
				break;
			}
		}

		m_nLastKeyIndex = nIndex - 1;
	}
	else
	{
		m_nLastKeyIndex = -1;
	}

	return m_nLastKeyIndex;
}

int TKeyframe::GetPrevKeyIndex(float fTime)
{
	int nIndex = -1;

	if (m_aKeyDataList.Length())
	{
		nIndex = GetCurrentKeyIndex(fTime);

		if (nIndex != -1 && m_aKeyDataList[nIndex].m_fTime >= fTime)
		{
			--nIndex;
		}
	}

	return nIndex;
}

void TKeyframe::SetTotalTime(float fTime, bool bCrop)
{
	if (bCrop)
	{
		for (int ii = m_aKeyDataList.Length() - 1; ii >= 0; --ii)
		{
			if (m_aKeyDataList[ii].m_fTime > fTime)
			{
				m_aKeyDataList.Remove(ii);
			}
		}

		m_fTime = MMin(m_fTime, fTime);
	}
	else
	{
		float fScale = fTime / m_fTotalTime;

		for (int ii = 0, nTotal = m_aKeyDataList.Length(); ii < nTotal; ++ii)
		{
			m_aKeyDataList[ii].m_fTime *= fScale;
		}

		m_fTime *= fScale;
	}

	m_fTotalTime = fTime;
}

void TKeyframe::Normalize()
{
	if (int nTotal = m_aKeyDataList.Length())
	{
		float fTotalDistance = 0.0f;
		TVector vPrev = m_aKeyDataList[0].m_vPosition;

		for (int ii = 1; ii < nTotal; ++ii)
		{
			fTotalDistance += (m_aKeyDataList[ii].m_vPosition - vPrev).Length();
			vPrev = m_aKeyDataList[ii].m_vPosition;
		}

		float fMul = m_fTotalTime / fTotalDistance;
		float fDistance = 0.0f;

		vPrev = m_aKeyDataList[0].m_vPosition;

		for (int ii = 0; ii < nTotal; ++ii)
		{
			fDistance += (m_aKeyDataList[ii].m_vPosition - vPrev).Length();
			m_aKeyDataList[ii].m_fTime = fDistance * fMul;
			vPrev = m_aKeyDataList[ii].m_vPosition;
		}
	}

	ResetData();
}

bool TKeyframe::IsDonePlaying()
{
	if (!m_isPlaying)
		return true;
	if (m_bLoop)
		return false;

	return m_timeScale > 0.0f ? m_fTime >= m_fTotalTime - 0.0005f : 0.0f == m_fTime;

}

void TKeyframe::ResetToBeginning()
{
	m_fTime = 0.0f;
	m_refKeyFrom = m_refKeyTo = 0;
}

void TKeyframe::AdjustKey(float fTime, float fTimeAdjust, bool bAdjustFollowingKeys)
{
	if (bAdjustFollowingKeys)
	{
		for (int ii = GetCurrentKeyIndex(fTime), nTotal = GetKeyframeCount(); ii < nTotal; ++ii)
		{
			m_aKeyDataList[ii].m_fTime += fTimeAdjust;
		}

		m_fTotalTime += fTimeAdjust;
	}
	else
	{
		TKeyData aKeyData;

		GetKeyframeData(aKeyData, fTime);

		RemoveKey(fTime);
		aKeyData.m_fTime += fTimeAdjust;
		InsertKey(aKeyData);
	}

	m_fTime = fTime + fTimeAdjust;
	m_nLastKeyIndex = -1;
	ResetData();
}