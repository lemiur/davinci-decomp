#include "CharState.h"
#include "CharStateRange.h"
#include "ScrTypes.h"























static TTimerManager* s_pTimerManager;

/* static */ void TCharState::SetTimerManager(TTimerManager* pManager) { s_pTimerManager = pManager; }























































































































































bool TCharState::IsBackwards()
{
	return m_pRangeFirst->beginAt > m_pRangeLast->endOn;


}
















/* static */ void TCharState::ProfileSkipTick() {}





























































/* static */ int TCharState::StateSortFunction(const TInitBase_State** p1, const TInitBase_State** p2)
{
	if ((*p1)->priority < (*p2)->priority)
		return -1;

	return ((*p1)->priority > (*p2)->priority) ? 1 : 0;


}





TBitField<64>& TCharState::Category() const { return const_cast<TBitField<64>&>(m_currentCategory); }







void TCharState::RemoveCategory(TBitField<64> cat)
{ for (unsigned int i = 0; i < sizeof(cat.m_pBits) / sizeof(cat.m_pBits[0]); i++) m_currentCategory.m_pBits[i] &= ~cat.m_pBits[i];
}


void TCharState::AddCategory(unsigned int cat)
{ m_currentCategory.Set(cat);
}


void TCharState::RemoveCategory(unsigned int cat)
{ m_currentCategory.Unset(cat);
}


void TCharState::ResetCategory(const TScrSequence* pSequence)
{ m_currentCategory = pSequence->category;
}













int TCharState::FindSequence(const char* name)
{
	for (int i = 0; i < pInterpreter->nSequence; i++)
	{

		if (!StrICmp(pInterpreter->dSequence[i]->pName, name))
			return i;
	}
	return -1;
}




























int TCharState::Sequence_GetLastFrame() const
{ const TScrRange* pRange = m_pRangeLast;

	return pRange ? pRange->endOn : -1;


}


bool TCharState::HasScript(const char* scrName)
{
	for (int i = 0; i < pInterpreter->nScript; i++)
	{
		if (!StrICmp(pInterpreter->dScript[i].pName, scrName))
			return true;
	}

	return false;
}
TScrSequence* TCharState::NextSequence()
{
	int nRequested = m_dRequestedTransitions.Length(); // name reconstructed
	if (nRequested)
		return m_dRequestedTransitions[nRequested - 1].pSequence;


	return pTransitioningTo ? pTransitioningTo : pCurrentSequence;


}

bool TCharState::ExecuteScript(const char* scrName, float)
{
	if (!scrName)
		return false;

	Activate();

	for (int i = 0; i < pInterpreter->nScript; i++)
	{
		if (!StrICmp(pInterpreter->dScript[i].pName, scrName))
		{
			pInterpreter->dScript[i].execute(pInterpreter->classInfo.pHandle, 0);
			return true;
		}
	}

	return false;
}







void TCharState::ExecuteGlobalScripts()
{
	TScrScript* pData = pInterpreter->dScript;
	int n = pInterpreter->nScript;
	Activate();

	for (int i = 0; i < n; i++)
	{












		if (pData->defaultEnabled)
			pData->execute(pInterpreter->classInfo.pHandle, 0);



		pData++;






	}
	globalScriptTick++;
}

void TCharState::GetAnimTime(TCharStateAnimTime& time) const
{
	TCAnimTime rangeAnimTime;
	m_pRangeState->GetAnimTime(rangeAnimTime);

	if (isTweening)
	{
		if (m_tweenLen)
		{
			time.tickTime0 = -(short)m_tweenLen;
			time.t = (float)m_tweenElapse / (float)m_tweenLen;
			time.tickTime1 = m_pRangeState->m_cur;
		}
		else
		{
			time.tickTime0 = m_pRangeState->m_cur;
			time.t = 0.0f;
			time.tickTime1 = m_pRangeState->m_next;
		}
	}
	else
	{
		time.tickTime0 = rangeAnimTime.tickTime0;
		time.t = rangeAnimTime.t;
		time.tickTime1 = rangeAnimTime.tickTime1;
	}

}


void TCharState::SetRange(TScrRange* pRange)
{
	m_lastTickExecuted = -1024;


	if (m_pRangeState)
		m_lastDirection = m_pRangeState->m_dir;
	else
		m_lastDirection = 1;


	m_pRangeCur = pRange;


	m_pRangeState = m_pRangeHandlers[pRange->type];
	m_pRangeState->Enter(pRange, pCurrentSequence, pLocals, m_lastDirection);
}
