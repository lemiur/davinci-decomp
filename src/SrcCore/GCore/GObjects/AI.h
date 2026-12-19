#ifndef AI_H
#define AI_H

#include "StdDynArray.h"
#include "StdMathVector.h"
#include "StdString.h"

class ICharacter;
class TAIController;
class IPickup;
class TScrSequence;
class TAINavigation;
class TAIAwarenessManager;
class TAIAttack;
class TPathNode;
class TPathNodeConnection;
class TJumpNodeInfo;
class TPath;
class TPathFind;
class IObject;
class ICharacterGoto;
class IPoint;
class TBuddyMoveInfo;

class TNoise
{
public:
	TVector m_Position;
	int m_SourceId;
	float m_Volume;
	int m_Severity;
};

class TAI
{
public:
	enum ELadderState {};
	enum ELadderPipeForceState {};

	struct TDisableNavigation
	{
		unsigned int m_navFlags;
		float m_time;
	};

	TAI(ICharacter* pChar);
	~TAI();
	IPickup* GetGiveItem(bool bRemove);
	static void PathNodeNetworkChanged();

	ICharacter* m_pCharacter;
	TArray<TAIController*> m_dControllers;
	TAIController* m_pCurrentController;
	float m_elapsed;
	bool m_bDisabled;
	bool m_bSkipTick;
	int m_cycles;
	bool m_bDisableControllers;
	TScrSequence* m_pLastSequence;
	TAINavigation* m_pAINavigation;
	virtual bool IsVisible(const TVector& target, bool bCheckFOV, bool bCheckAwarenessTicks);
	virtual float AngleToEnemy();
	virtual bool Targets(const ICharacter* pTarget, bool bIgnoreState, bool bIgnoreUnconscious) const;
	virtual void TickWeapons(float deltaTime);
	virtual void UpdateTargetObject();
	float m_awarenessTicks;
	TAIAwarenessManager* m_pAwarenessManager;
	int m_optimizeTicks;
	float m_optimizePathsForTime;
	float m_optimizedWalkableChecksAllowedForTime;
	TAIAttack* m_pAttackController;
	unsigned int m_playerID;
	float m_waitDetermineBestController;
	unsigned int m_pathCoolDownFlag;
	unsigned int m_pathFlags;
	unsigned int m_basePathFlags;
	TPathNode* m_pNodes;
	TPathNodeConnection* m_pConnections;
	TJumpNodeInfo* m_pJumpInfo;
	int m_nodeCount;
	int m_connectionCount;
	bool m_bEnemyInAStateRequiringPathReset;
	bool m_bResetPathing;
	TPath* m_pPath;
	float m_requestedCylinderRadius;
	float m_requestedCylinderHeight;
	int m_sourceNode;
	int m_destinationNode;
	TPathFind* m_pPathFinder;
	unsigned char unk8C[12]; // m_dOwnHelpNodes
	int m_ownHelpFlag;
	float m_allowEnemyRecoverTime;
	bool m_bEnemyRecovered;
	float m_disableRetreatAttacks;
	bool m_bBlocking;
	unsigned char unkAC[12]; // overrideSequences
	float m_attackZoneShift;
	float m_noZoneSelectionTime;
	bool m_bDeniedZone;
	int m_attackZone;
	bool m_bAttackZoneValid;
	TVector m_segmentDestination;
	float m_turnFastForTime;
	TVector m_slideToPoint;
	TVector m_slideOldPosition;
	float m_slideSpeed;
	int m_slideToPointTicks;
	TArray<TDisableNavigation> m_dDisabledNavigations;
	float m_timeAttemptSlipperySlope;
	int m_bGetOnLedgeGrab;
	ELadderState m_ladderState;
	unsigned int m_usingLadderID;
	int m_countNonMovingTicks;
	bool m_onJumpPath;
	float m_forceStateForTime;
	ELadderPipeForceState m_forceState;
	float m_attemptZipLineForTime;
	bool m_bZipJumpOff;
	TVector m_zipJumpOffPoint;
	float m_attemptFenceHoleForTime;
	float m_attemptBreakThroughForTime;
	float m_attemptVaultForTime;
	float m_attemptCrouchForTime;
	float m_attemptBalanceBeamForTime;
	float m_grabWallHugForTime;
	TVector m_grabWallHugDirection;
	float m_attemptVineClimbForTime;
	bool m_bDoingRopeSwing;
	float m_timeAttemptingRopeSwing;
	bool m_bMovingUpDownRope;
	TVector m_ropeJumpPosition;
	TVector m_ropeSwivelSource;
	float m_trackClimbTimer;
	TVector m_trackClimbPos;
	bool m_bRopeWillLand;
	float m_swingBeforeReleaseTime;
	bool m_bDoingWhipSwing;
	float m_whipSwingAttemptTimer;
	bool m_bJumping;
	bool m_bJumpTriggered;
	float m_jumpSpeed;
	TVector m_jumpTarget;
	bool m_bTargetMoving;
	int m_jumpNode;
	TVector* m_pTargetNodeVelocity;
	IObject* m_pJumpTargetOwner;
	bool m_bJumpGroundTarget;
	int m_jumpTicks;
	TVector m_originalJumpVelocity;
	bool m_bJumpFace;
	float m_noJumpToEnemyTime;
	float m_noAttemptLedgeLeapTime;
	float m_walkToVerifyTimer;
	unsigned int m_delayedJumpNavigation;
	float m_attemptWallClimbForTime;
	TVector m_wallClimbDirection;
	float m_pathAroundDoorTime;
	TVector m_bypasssDoorPosition;
	float m_checkDoorsDelay;
	bool m_bAllianceChangeRequiresDirectHit;
	bool m_ignoreHostilityChecks;
	bool m_bThinkPlayerIsFriendly;
	bool m_bInThreat;
	bool m_bEnemyInThreat;
	float m_LockCurrentTarget;
	float m_threatUpdateTimer;
	float m_noAvoidThreatTime;
	ICharacterGoto* m_pStartingPoint;
	TVector m_startPosition;
	bool m_bGotoAllowsCombat;
	IObject* m_pGotoPt;
	int m_gotoLocked;
	int m_gotoWeight;
	float m_blockAllowCombatTime;
	bool m_bReturningToGuardPoint;
	bool m_bHaveStalking;
	int m_stalkZone;
	float m_minDesiredRange;
	float m_maxDesiredRange;
	IPoint* m_pStalkPoint;
	float m_stalkPhaseTime;
	int m_stalkPhase;
	float m_blockStalkingForTime;
	bool m_bDoingHelplessAttack;
	unsigned char unk2F8[12]; // m_dCounterRule
	int m_counterCharacterID;
	TString m_counterKey;
	TScrSequence* m_pCounterSequence;
	TArray<int> m_dCounterRuleIndex;
	int m_coolDownTicks;
	bool m_bPlanningCounter;
	bool m_bCurrentlyCountering;
	float m_aggressionInternalTimer;
	bool m_bIsCautious;
	float m_timeSinceChangeWeapon;
	float m_delayUpdateWeapons;
	float m_delayWeaponFire;
	float m_weaponFireTime;
	bool m_bFireTriggered;
	float m_fireTargetAccuracy;
	IObject* m_pFireTarget;
	bool m_waitForWeaponReady;
	float m_fireTargetTime;
	float m_allowEnemyRecoverTimeBeforeFire;
	float m_noTauntTime;
	bool m_bDidTauntThisKnockDown;
	float m_delayBattleCry;
	bool m_bWaitingForDeadTaunt;
	float m_controlX;
	float m_controlZ;
	unsigned char m_buttonState[70];
	float m_floaterRange;
	TNoise m_LastNoiseHeard;
	unsigned char unk3E0[12]; // dDebugCylinders
	bool m_bRenderDebugInfoLastTick;
	bool m_bIsF8Window;
	float m_guardInvestigateRadius;
	bool m_bGuarding;
	float m_guardRange;
	float m_timeToAttackIfHitWhileGuarding;
	bool m_bKneelWhileGuarding;
	float m_timeToIgnoreGuard;
	int m_forceFollowID;
	float m_updateTargetPoints;
	unsigned char unk410[12]; // m_dTargetPoints
	int m_individualAIDifficulty;
	int m_targetObjectID;
	IObject* m_pTargetObject;
	bool m_bTargetVectorValid;
	bool m_bTargetVectorWalkable;
	bool m_bTargetObjectVisible;
	bool m_bTargetObjectLineOfSight;
	bool m_bTargetObjectWalkable;
	TVector m_targetVector;
	float m_updateTargetTimer;
	TVector m_lastTargetWalkableVector;
	TVector m_lastObjectWalkableVector;
	TVector m_lastSourceWalkableVector;
	bool m_bLastIsTargetWalkable;
	bool m_bLastIsObjectWalkable;
	float m_isTargetWalkableCooldown;
	float m_isObjectWalkableCooldown;
	float m_agitatedTime;
	int m_agitatedObject;
	TVector m_agitatedPosition;
	float m_setTimerForFHEDialog;
	ICharacter* m_pEnemy;
	ICharacter* m_pLastEnemy;
	int m_lastEnemyID;
	float m_noEnemyTime;
	float m_haveEnemyTime;
	float m_enemyRange;
	float m_waitUpdateEnemy;
	bool m_bLostEnemyWhileEnemyIsMoving;
	float m_clearBumpTick;
	float m_hitWorldCount;
	int m_contactObstacleID;
	TVector m_lastEnemyTrajectory;
	IObject* m_pSpecialLaunchTarget;
	float m_timeSinceTookDamage;
	bool m_bTrackIsInFight;
	float m_randomAttackTime;
	float m_randomRunAroundTime;
	bool m_bGoingToContainToRegion;
	TBuddyMoveInfo* m_pBuddyMoveInfo;
	unsigned int m_lastBuddyPositionFlag;
};

#endif
