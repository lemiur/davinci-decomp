#ifndef PURSUE_H
#define PURSUE_H

#include "Controller.h"



class TAIPursueControllerInfo : public TAIBaseControllerInfo, public TControllerItemInterface<TAIPursueControllerInfo>
{
public:
	TAIPursueControllerInfo();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);

	float m_ignoreRange;
	float m_searchRange;
	float m_searchTime;
	unsigned int m_mode;
	float m_rememberTime;
	float m_maxRangeFromStart;
	float m_searchMovementSpeed;
	float m_approachVictimSpeed;
	bool m_useFullSearchTime;
};

class TAIPursue : public TAIController
{
public:
	TAIPursue(TAI* pAI, TAIBaseControllerInfo* pInfo);

	float m_setCloseEnough;
	bool m_bHunterToPositionMode;
	TVector m_lastKnownEnemyPosition;
	bool m_lastKnownEnemyPositionWalkable;
	bool m_bLastKnownEnemyPositionValid;
	bool m_bArrivedAtLastKnownEnemyPosition;
	bool m_bLadderWalk;
	int m_doLadderWalkOff;
	int m_currentTargetNode;
	float m_searchRange;
	float m_searchTime;
	float m_thisSearchTime;
	float m_trackSearchTime;
	unsigned int m_mode;
	float m_ignoreRange;
	float m_resetAttackZoneTimer;
	float m_rememberTime;
	float m_maxRangeFromStart;
	float m_searchMovementSpeed;
	float m_approachVictimSpeed;
	float m_timeSawEnemy;
	float m_searchPhaseTimer;
	int m_searchPhase;
	float m_scaredToFindEnemyTime;
	bool m_bUseCautiousApproach;
	TVector preferredSearchPath;
	bool m_bUsePreferredSearchPath;
	TVector m_baseOfSearch;
	TArray<IObject*> m_dPotentialHidePoints;
	unsigned int m_enemyLastTick;
	int m_lastSearchHidePoint;
	float m_timeInPursue;
	bool m_bWasAHunter;
	TScrSequence* m_pLastEnemySequence;
	float m_timeSincePathFail;
	float m_delayPursue;
	float m_timeSinceEnemyNoSpecialNav;
	bool m_useFullSearchTime;
};

#endif
