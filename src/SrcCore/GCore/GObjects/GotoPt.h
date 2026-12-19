#ifndef GOTOPT_H
#define GOTOPT_H

#include "Controller.h"

class TSequenceControllerItem;
class TSequenceController : public TControllerInterface<unsigned int, TSequenceControllerItem>
{
public:
	TString m_stringName;
	TString m_AnimationName;
	TSequenceController() { m_nTrait = 0; }
};





























































































class TAIGotoControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIGotoControllerInfo>
{
public:
	PROPERTY_RTTI(TAIGotoControllerInfo, TAIBaseControllerInfo)
	TAIGotoControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);

	TArray<IObject*> m_dTriggerOnArrival;
	unsigned int m_mode;
	float m_timeBetweenRandomSelections;
	TArray<IObject*> m_dGotoPoints;
	bool m_bGotoPlayer;
	TSequenceController controller;
	float m_closeEnough;
	bool m_bUseStalkOption;
	float m_turnSpeed;
};

class ICharacterGoto;
class TAIGoto : public TAIController
{
public:
	TAIGoto(TAI* pAI, TAIBaseControllerInfo* pInfo);

	TString m_playSequence;
	float m_closeEnough;
	TVector m_finalFacing;
	bool m_bDefault;
	float m_pausedTime;
	float m_pauseTime;
	float m_defaultMovementSpeed;
	TArray<IObject*> m_dTriggerOnArrival;
	IObject* m_pGotoPt;
	ICharacterGoto* m_pCharacterGotoPt;
	TArray<IObject*> m_dGotoPoints;
	unsigned int m_mode;
	int m_randomSelection;
	int m_randomDoNotPick;
	float m_timeUntilNextRandomSelection;
	float m_timeBetweenRandomSelections;
	bool m_bExecuteCompletion;
	bool m_bGotoPlayer;
	float m_failureTime;
	float m_turnSpeed;
	float m_defaultTurnSpeed;
	bool m_bUseStalkOption;
	bool m_bUseStealthOption;
	bool m_bPauseWhenBumped;
	bool m_bStalkTo;
	bool m_bLoggedRandomGotoError;
	float m_forceUpdateTimer;
	bool m_bIsGuardPoint;
	float m_ignoreDirectionTimer;
	IObject* m_pBumpStallTarget;
	float m_bumpPauseTimer;
};

#endif
