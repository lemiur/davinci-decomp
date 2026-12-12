#ifndef ATTACK_H
#define ATTACK_H

#include "Controller.h"



class TAIAttackControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIAttackControllerInfo>
{
public:
	TAIAttackControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
};

class TAIAttack : public TAIController
{
public:
	TAIAttack(TAI* pAI, TAIBaseControllerInfo* pInfo);

	TScrSequence* m_pPlannedAttack;
	TScrSequence* m_pBranchSequence;
	bool m_bSetBranchSequence;
	bool m_bEnemyRunningAway;
	float m_waitThrow;
	float m_tempDisableRange;
	bool m_bCanAttackHelpless;
	float m_bTargetOnMesh;
	float m_targetOnBreakableTimer;
	float m_blockChargedTime;
	bool m_bPlanningBlock;
	float m_blockChargeTime;
	int m_blockedHits;
	float m_killTimer;
	float m_timeOutOfCombat;
	float m_timeInCombat;
	int m_lastEnemyAttackSpeed;
	int m_lastEnemyAttackFlags;
	TScrSequence* m_pLastEnemySequence;
	bool m_bDoQuickCounter;
	bool m_bFailBlock;
	bool m_bAttackIsInRange;
};

#endif
