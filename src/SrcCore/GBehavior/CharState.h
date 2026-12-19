#ifndef CHARSTATE_H
#define CHARSTATE_H
#include "StdString.h"
#include "StdDynArray.h"
#include "StdBitField.h"
#include "StdFileName.h"
#include "ScrTypes.h" // TScriptCharacter, TCharacterMeshPair

class TScriptCharacter;
class TCharacterMeshPair;
class TScrCategory;
class TScrLocals;
class TScrSequence;
class TScrRange;
class TGMCharMesh;
class TGCSRangeState;
class TInitBase_State;
class TTimerManager;

// TCharStateAnimTime -- Where a character state's animation is: the ticks it lies between and the fraction.
class TCharStateAnimTime
{
public:
	short tickTime0;
	short tickTime1;
	float t;
};

// TCharStateTransition -- A transition requested while the state could not take it yet.
class TCharStateTransition
{
public:
	TScrSequence* pSequence;
	int tween;
	int skip;
	float speedScale;
	bool bTransitionAfterTick;
};

// TCharState -- A character's script-driven state machine: its sequences, ranges and the code they run.
class TCharState
{
public:
	TScriptCharacter* pInterpreter; // +0x0
	TCharacterMeshPair* pMeshPair; // +0x4
	TScrCategory* m_pCategory; // +0x8
	TArray<TString> dClassification; // +0xc (the constructor adds TStrings)
	TScrLocals* pLocals; // +0x18
	TArray<TInitBase_State*> m_dStateList; // +0x1c
	int globalScriptTick; // +0x28
	TScrSequence* pCurrentSequence; // +0x2c
	TScrSequence* pTransitioningTo; // +0x30
	TScrSequence* pOldSequence; // +0x34
	int m_iForceTweenTime; // +0x38
	int m_iForceSkipTime; // +0x3c
	TString m_label; // +0x40
	TScrSequence** m_rglpSequenceTable; // +0x44
	bool isTweening; // +0x48
	bool executedLoopanim; // +0x49
	bool didTick; // +0x4a
	float scriptSpeed; // +0x4c
	float scaleSpeed; // +0x50
	bool m_bCallEnterCode; // +0x54
	int m_cycles; // +0x58
	TGMCharMesh* m_pMesh; // +0x5c
	bool m_bSkipTickHack; // +0x60








































































	virtual void GetAnimTime(TCharStateAnimTime& time) const;
	virtual TScrSequence* NextSequence();

	virtual void UpdateTarget() {}

	virtual void Activate() {}
	virtual bool Active() { return false; }

	virtual bool SpecialReturnSequence() { return false; }

	virtual TScrSequence* DefaultSequence();
	virtual bool Transition(bool& bStream, TScrSequence* pToState, int tweenTicks, int skipTicks, bool bDelayTransition, float speedScale, bool bForce);
	virtual void Tick(bool& bStream);
	virtual void TickScript(bool& bStream);
	virtual void Interpolate(float ticksElapsed);


	virtual void Event_ExecutedAlwaysTick(int) {}



	virtual ~TCharState();
	virtual void TransitionInitial();
	virtual void Init(bool bDelayedInit);
	virtual void InitFX();




























	virtual void AllowTransitions(bool bAllow) { m_bAllowTransitions = bAllow; }

	virtual void GetLocalSequence(TScrSequence** lplpSequence);






	virtual void BeginProfiler(const char*) {}
	virtual void EndProfiler(const char*) {}


	virtual void SkipTick() { m_bSkipTick = true; }
















































	virtual TScrSequence* OverrideFirstSequence() { return 0; }




	virtual int MinTween(const TScrSequence*) { return 0; }

	virtual void LeaveCurrentSequence();
	virtual void EnterNewSequence(bool& bStream, const TScrSequence* pToState, int tweenTicks, int skipTicks);
	virtual void EnteredNewSequence(const TScrSequence*);
	virtual void LoopedSequence();
	virtual bool ExecuteTransition(bool& bStream, TScrSequence* pToState, int tweenTicks, int skipTicks, float speedScale);

	TCharState(const TScriptCharacter* _pInterpreter, TGMCharMesh* pMesh, const TFileName& filename, const TScrCategory* pCategory, bool bDelayedInit);
	void DelayedInit(const TFileName& filename);
	void SetRange(TScrRange* pRange);
	void ExecuteGlobalScripts();
	bool ExecuteScript(const char* scrName, float);
	bool HasScript(const char* scrName);
	int Sequence_GetLastFrame() const;
	int FindSequence(const char* name);
	void ResetCategory(const TScrSequence* pSequence);
	void RemoveCategory(unsigned int cat);
	void AddCategory(unsigned int cat);
	void RemoveCategory(TBitField<64> cat);
	TBitField<64>& Category() const;
	static int StateSortFunction(const TInitBase_State** p1, const TInitBase_State** p2);
	static void ProfileSkipTick();
	bool IsBackwards();
	static void SetTimerManager(TTimerManager* pManager);
	bool ExecuteAllTickCode(bool& bStream, TArray<int>& dCodeToExecute, TArray<int>& dTicksToExecute);
	bool Tween();
	void InitToSequence(TScrSequence* pSequence);
	void CallExitCode();
	void CallEnterCode();
	void SkipTicks(int skipTicks);

	bool m_bTicking; // +0x68
	bool executedInitScript; // +0x69
	bool executedInitCode; // +0x6a
	int m_iSeqTick; // +0x6c
	bool m_canExecuteLoopAnim; // +0x70
	int m_lastTickExecuted; // +0x74
	int m_lastDirection; // +0x78
	int m_transitionCount; // +0x7c
	bool m_isLeavingSequence; // +0x80
	int m_tweenElapse; // +0x84
	int m_tweenLen; // +0x88
	float m_tweenInvLen; // +0x8c
	bool m_bCachedInit; // +0x90
	bool m_bCachedInitSound; // +0x91
	int haltTicks; // +0x94
	TArray<int> m_dCodeToExecute; // +0x98
	TArray<int> m_dTicksToExecute; // +0xa4
	TScrRange* m_pRangeFirst; // +0xb0
	TScrRange* m_pRangeCur; // +0xb4
	TScrRange* m_pRangeLast; // +0xb8
	TGCSRangeState* m_pRangeState; // +0xbc
	TGCSRangeState* m_pRangeHandlers[4]; // +0xc0
	TArray<TCharStateTransition> m_dRequestedTransitions; // +0xd0 (TCharStateTransition is its 20-byte element)
	bool m_bAllowTransitions; // +0xdc
	bool m_bInTransition; // +0xdd
	bool m_bSkipTick; // +0xde
	bool m_bFirstTick; // +0xdf
	TBitField<64> m_currentCategory; // +0xe0

	void LinkMeshPair(const TFileName& filename);
	void InitStateList();

protected:
	void ExecuteInitScript(int i);
};

// ExecuteInitScript -- Runs the character class's script i with this state active.
inline void TCharState::ExecuteInitScript(int i)
{
	Activate();
	pInterpreter->dScript[i].execute(pInterpreter->classInfo.pHandle, 0);
}

// InitStateList -- Sorts the registered game states by priority, chains them and numbers them in that order.
inline void TCharState::InitStateList()
{
	qsort(m_dStateList.Data(), m_dStateList.Length(), sizeof(TInitBase_State*), (int (*)(const void*, const void*))StateSortFunction);
	for (int i = m_dStateList.Length() - 1; i > 0; i--)
		m_dStateList[i - 1]->pNext = m_dStateList[i];
	for (int j = m_dStateList.Length() - 1; j >= 0; j--)
		m_dStateList[j]->index = j;
}

// LinkMeshPair -- Finds the character class's loaded mesh this state's file belongs to.
inline void TCharState::LinkMeshPair(const TFileName& filename)
{
	for (pMeshPair = pInterpreter->pLockList; pMeshPair; pMeshPair = pMeshPair->pNext)
	{
		pMeshPair->meshName.GetFilePath(); // retail calls it and drops the path
		if (pMeshPair->meshName.Compare(filename, 15))
			break;
	}
}

#endif // CHARSTATE_H
