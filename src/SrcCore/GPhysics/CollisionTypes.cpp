#include "CollisionBound.h"
#include "TPCollisionSystem.h"


















void TPBoundBox::Include(const TVector& point)
{
	if (point.x > max.x) max.x = point.x;
	if (point.y > max.y) max.y = point.y;
	if (point.z > max.z) max.z = point.z;

	if (point.x < min.x) min.x = point.x;
	if (point.y < min.y) min.y = point.y;
	if (point.z < min.z) min.z = point.z;
}




























void TPBoundBox::IncludeVelocity(const TVector& delta)
{


	if (delta.x > 0) max.x += delta.x;
	else min.x += delta.x;

	if (delta.y > 0) max.y += delta.y;
	else min.y += delta.y;

	if (delta.z > 0) max.z += delta.z;
	else min.z += delta.z;
}


















TPRep::TPRep(TPCollisionSystem* pSystem, TPPhysicsInterface* pOwner)
{
	m_pSystem = pSystem;
	m_pOwner = pOwner;

	m_uniqueId = pSystem->GenerateId_Rep();

	m_enabled = true;
	m_boundDirty = true;

	m_pBoundEnabled = 0;
	m_pBoundDisabled = 0;

	m_reject = false;

	if (pSystem)
		pSystem->Insert(this);
}
TPRep::~TPRep()
{
	if (m_pSystem)
	{
		m_pSystem->Remove(this);
	}

	while (m_pBoundEnabled)
	{
		TPBoundInterface* pTemp = m_pBoundDisabled; // QUIRK: takes the disabled list's head while walking the enabled list
		m_pBoundEnabled = m_pBoundEnabled->m_pNext;
		delete pTemp;
	}
	while (m_pBoundDisabled)
	{
		TPBoundInterface* pTemp = m_pBoundDisabled;
		m_pBoundDisabled = m_pBoundDisabled->m_pNext;
		delete pTemp;
	}
}
void TPRep::SetEnabled(bool status)
{
	m_enabled = status != 0;
	for (TPBoundInterface* pScan = m_pBoundEnabled; pScan; pScan = pScan->m_pNext)
	{

		m_pSystem->SpaceBound_MarkAsDirty(pScan);
	}
}

void TPRep::Insert(TPBoundInterface* pBound)
{
	if (pBound->m_enabled)
	{
		pBound->m_pNext = m_pBoundEnabled;
		m_pBoundEnabled = pBound;
	}
	else
	{
		pBound->m_pNext = m_pBoundDisabled;
		m_pBoundDisabled = pBound;
	}
}
void TPRep::Remove(TPBoundInterface* pBound)
{
	if (m_pSystem)
	{
		m_pSystem->Remove(pBound);
	}

	if (pBound->m_enabled)
	{
		TPBoundInterface* pPrev = 0;
		TPBoundInterface* pCur = m_pBoundEnabled;
		while (pCur)
		{
			if (pCur == pBound)
			{
				if (pPrev)
					pPrev->m_pNext = pCur->m_pNext;
				else
					m_pBoundEnabled = pCur->m_pNext;
			}
			pPrev = pCur;
			pCur = pCur->m_pNext;
		}
	}
	else
	{
		TPBoundInterface* pPrev = 0;
		TPBoundInterface* pCur = m_pBoundDisabled;
		while (pCur)
		{
			if (pCur == pBound)
			{
				if (pPrev)
					pPrev->m_pNext = pCur->m_pNext;
				else
					m_pBoundDisabled = pCur->m_pNext;
			}
			pPrev = pCur;
			pCur = pCur->m_pNext;
		}
	}
}





void TPRep::UpdateEnabledStatus(TPBoundInterface* pBound) // NONMATCHING: retail reads pBound->m_enabled once at entry (row 199) for both loops and swaps pCur/pPrev registers in the first; ours reads it in each loop
{

	TPBoundInterface* pPrev = 0;
	TPBoundInterface* pCur = m_pBoundEnabled;
	while (pCur)
	{
		if (pCur == pBound)
		{
			if (pBound->m_enabled)
				return;

			if (pPrev)
				pPrev->m_pNext = pBound->m_pNext;
			else
				m_pBoundEnabled = pBound->m_pNext;

			pCur->m_pNext = m_pBoundDisabled;
			m_pBoundDisabled = pCur;
			return;
		}

		pPrev = pCur;
		pCur = pCur->m_pNext;
	}

	pPrev = 0;
	pCur = m_pBoundDisabled;
	while (pCur)
	{
		if (pCur == pBound)
		{
			if (!pBound->m_enabled)
				return;

			if (pPrev)
				pPrev->m_pNext = pBound->m_pNext;
			else
				m_pBoundDisabled = pBound->m_pNext;

			pCur->m_pNext = m_pBoundEnabled;
			m_pBoundEnabled = pCur;
			return;
		}

		pPrev = pCur;
		pCur = pCur->m_pNext;
	}


}
