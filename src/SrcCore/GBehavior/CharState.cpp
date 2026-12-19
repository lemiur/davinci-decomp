#include "CharState.h"
#include "CharStateRange.h"
#include "ScrTypes.h"
#include "GMCharMesh.h"
#include "CharAnimState.h"





















static TTimerManager* s_pTimerManager;

/* static */ void TCharState::SetTimerManager(TTimerManager* pManager) { s_pTimerManager = pManager; }








TCharState::TCharState(const TScriptCharacter* _pInterpreter, TGMCharMesh* pMesh, const TFileName& filename, const TScrCategory* pCategory, bool bDelayedInit)
{


	m_bSkipTick = false;
	m_bFirstTick = true;

	m_pMesh = pMesh;

	m_bInTransition = false;

	executedLoopanim = false;

	m_bCallEnterCode = false;

	m_bAllowTransitions = false;

	m_pRangeFirst = 0;
	m_pRangeLast = 0;
	m_pRangeCur = 0;

	m_iSeqTick = 0;
	m_lastTickExecuted = -1024;
	m_transitionCount = 0;

	scriptSpeed = 1.0f;
	scaleSpeed = 1.0f;

	m_bCachedInit = false;
	m_bCachedInitSound = false;

	m_iForceTweenTime = m_iForceSkipTime = -1;

	m_isLeavingSequence = false;

	pInterpreter = const_cast<TScriptCharacter*>(_pInterpreter);

	if (!bDelayedInit)
		LinkMeshPair(filename);

	m_canExecuteLoopAnim = true;
	pCurrentSequence = 0;
	pTransitioningTo = 0;
	pOldSequence = 0;

	executedInitScript = false;

	m_pCategory = new TScrCategory;

	if (pCategory)
		MemCpy(m_pCategory, pCategory, sizeof(TScrCategory));
	else
	{

		MemCpy(m_pCategory, &pInterpreter->classInfo.dCategory[0], sizeof(TScrCategory));
	}

	pLocals = pInterpreter->pLocals->Clone();
	pLocals->__subcategory = m_pCategory->pDesc;

	haltTicks = 0;

	m_pRangeState = 0;

	isTweening = false;
	m_tweenLen = 0;
	m_tweenInvLen = 0.0f;
	m_tweenElapse = 0;

	globalScriptTick = 0;

	dClassification.Add(TString(pInterpreter->classInfo.category1 ? pInterpreter->classInfo.category1 : "<Unassigned>"));
	dClassification.Add(TString(pInterpreter->classInfo.category2 ? pInterpreter->classInfo.category2 : "<Unassigned>"));
	if (!m_pCategory->pDesc)
	{

		dClassification.Add(TString("<Unassigned>"));
	}
	else
		dClassification.Add(TString(m_pCategory->pDesc));

	m_pRangeHandlers[0] = new TGCSRangeState;
	m_pRangeHandlers[1] = new TGCSRangeStateRepeat;
	m_pRangeHandlers[2] = new TGCSRangeStateStep;
	m_pRangeHandlers[3] = new TGCSRangeStateTween;


	if (!bDelayedInit)
	{
		m_rglpSequenceTable = new TScrSequence*[pInterpreter->nSequence];



		MemSet(m_rglpSequenceTable, 0, pInterpreter->nSequence * sizeof(TScrSequence*));
	}
	else
		m_rglpSequenceTable = 0;
}













void TCharState::DelayedInit(const TFileName& filename)
{
	LinkMeshPair(filename);

	m_rglpSequenceTable = new TScrSequence*[pInterpreter->nSequence];



	MemSet(m_rglpSequenceTable, 0, pInterpreter->nSequence * sizeof(TScrSequence*));

	Init(false);
}

TCharState::~TCharState()
{
	for (int i = 0; i < 4; i++)
		delete m_pRangeHandlers[i];





	delete m_pCategory;
	delete m_pMesh->m_pAnimState;

	delete pLocals;
	delete[] m_rglpSequenceTable;

	ClearAndDelete(m_dStateList);
}


bool TCharState::IsBackwards()
{
	return m_pRangeFirst->beginAt > m_pRangeLast->endOn;


}
















/* static */ void TCharState::ProfileSkipTick() {}

void TCharState::Init(bool bDelayedInit)
{
	if (bDelayedInit)
	{


		for (int i = 0; i < pInterpreter->nScript; i++)
		{
			if (!StrCmp(pInterpreter->dScript[i].pName, "Cache_Init"))
			{
				m_bCachedInit = true;
				ExecuteInitScript(i);
			}
			else if (!StrCmp(pInterpreter->dScript[i].pName, "Cache_InitSound"))
			{
				m_bCachedInitSound = true;
				ExecuteInitScript(i);
			}
		}
	}

	if (!executedInitScript)
	{
		for (int i = 0; i < pInterpreter->nScript; i++)
		{
			if (!StrCmp(pInterpreter->dScript[i].pName, "Init"))
			{
				if (!bDelayedInit || !m_bCachedInit)
				{
					ExecuteInitScript(i);
					InitStateList();
				}
			}
			else if (!StrCmp(pInterpreter->dScript[i].pName, "InitSound"))
			{
				if (!bDelayedInit || !m_bCachedInitSound)
					ExecuteInitScript(i);
			}
		}

		if (!bDelayedInit)
			executedInitScript = true;
	}
}
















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

void TCharState::InitFX()
{
	for (int i = 0; i < pInterpreter->nScript; i++)
	{
		if (!StrCmp(pInterpreter->dScript[i].pName, "InitFX"))
		{
			ExecuteInitScript(i);
			return;
		}
	}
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
