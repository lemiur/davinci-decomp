#ifndef SCRTYPES_H
#define SCRTYPES_H
#include "StdBitField.h"
#include "StdDynArray.h"
#include "StdIDString.h"
#include "StdFileName.h"

// The compiled character-script data. The debug info records these types (in BasicCharacter.cpp and others)
// but names no header for them, so they live here with their recorded layout.

class TReturnInfo
{
public:
	int indexSequence;
	short tween;
	short skip;
};

class TNegativeFrameRange
{
public:
	short minTick;
	short maxTick;
	short codeCase;
};

// TScrRange -- One range of a sequence's ticks and how it plays (step, tween, repeat).
class TScrRange
{
public:
	int iCode;
	unsigned char type;
	unsigned char pad_1;
	short data0;
	short data1;
	short data2;
	short direction;
	short beginAt;
	short endOn;
	short next;
};

class TScrCategory
{
public:
	const char* pDesc;
	char* pMeshName;
	int health;
	float healthRegen;
};

// TScrSequence -- A compiled script sequence: its animation, its ranges and the code it runs.
class TScrSequence
{
public:
	bool valid;
	bool unused;
	bool hasAutomatedSublayer;
	short animTickLength;
	short seqTickLength;
	float playbackScale;
	char* pName;
	char* pAnim;
	char* pStateName;
	char* pCustomLayerString;
	void (*function)(...);
	short* dExecute;
	int nExecute;
	short codeLoopAnim;
	short codeEnter;
	short codeExit;
	short codeAlways;
	TBitField<64> category;
	TBitField<64> frameMatchCategory;
	int nRanges;
	TScrRange* ranges;
	TNegativeFrameRange* dNegativeRange;
	int nNegativeRange;
	TReturnInfo returnInfo;
	unsigned int ulIndex;

	TScrSequence();
	TScrSequence(const TScrSequence&);
};

// TInitBase_State -- A registered game character state, sorted by priority.
class TInitBase_State
{
public:
	TInitBase_State* pNext;
	char* pName;
	int index;
	int priority;
	int gameCharState;

	TInitBase_State();
	virtual void Setup();
};

// TScrScript -- A named script of a character class and the compiled function that runs it.
class TScrScript
{
public:
	char* pName;
	unsigned int category;
	bool defaultEnabled;
	void (*execute)(...);
};

class TScriptCharacterInfo
{
public:
	void* pHandle;
	char* szBodyTable;
	char* szSoundTable;
	char* szReactionTable;
	char* szReactionTableCommon;
	char* szAttackTableCommon;
	char* szAttackTable;
	char* pSubLayerString;
	char* pSubLayerDirectory;
	int subLayerBoneGroup;
	bool bDoSubLayerDebugOutput;
	char* szGrappleTable;
	char* szSoundDir1;
	char* szSoundDir2;
	char* category1;
	char* category2;
	char* animation;
	char* animationMesh;
	char* event_table;
	float bindOffset;
	int nCategory;
	TScrCategory dCategory[48];
};

enum EDefenseSkill
{
	NOVICE_DEFENDER,
	ADEPT_DEFENDER,
	EXPERT_DEFENDER,
	MASTER_DEFENDER,
	UNDEFINED_DEFENSE_SKILL
};

enum EDismembermentEventType
{
	NO_EVENT,
	PART_BROKEN,
	PART_HIT
};

class TDismembermentEvent
{
public:
	TIDString m_eventPartName;
	TIDString m_eventBoneHit;
	EDismembermentEventType m_eventType;

	TDismembermentEvent();
};

// TScrDeclareLocals -- The variables every character script declares; each script class's locals derive from it.
class TScrDeclareLocals
{
public:
	TScrDeclareLocals();
	virtual int hack();
	void Setup();

	int size;
	int __currentSequence;
	const char* __subcategory;
	int internal_state;
	int tweenVar;
	unsigned char ctrlCameraRelative;
	int combatTimerMax;
	int combatTimer;
	int idle_state_timer;
	int targetHealth;
	float fallHeight;
	float hitGroundForce;
	int turnInPlaceTimer;
	unsigned char allowTurnInPlace;
	unsigned char disableTurnInPlace;
	float walk_StickMin;
	float walk_StickMax;
	float walk_TurnspeedMin;
	float walk_TurnspeedMax;
	float walk_AnimSpeedMax;
	float walk_AnimSpeedMin;
	float walk_AnimDecelSpeedMin;
	float walk_DecelTime;
	float run_StickMin;
	float run_StickMax;
	float run_TurnspeedMin;
	float run_TurnspeedMax;
	float run_AnimSpeedMax;
	float run_AnimSpeedMin;
	float run_AnimDecelSpeedMin;
	float run_DecelTime;
	float stealth_StickMin;
	float stealth_StickMax;
	float stealth_TurnspeedMin;
	float stealth_TurnspeedMax;
	float stealth_AnimSpeedMax;
	float stealth_AnimSpeedMin;
	float stealth_AnimDecelSpeedMin;
	float stealth_DecelTime;
	float walkTurnSpeed;
	float runTurnSpeed;
	float turnSpeed;
	float turnPercent;
	float animControlSpeed;
	float relative_animation_speed;
	unsigned char allowRegen;
	int iRunExitTimer;
	int runPivotTimer;
	int iSpeedBurstTimer;
	int iCoolDownTimer;
	int iBlockStickTimer;
	int iBlockButtonsTimer;
	int iBlockActionTimer;
	unsigned char bBlockStick;
	unsigned char bBlockButtons;
	unsigned char bBlockAction;
	unsigned char turnBoost;
	float walkDecelTimer;
	float runDecelTimer;
	float turnMinimumTimer;
	float jumpLaunchSpeed;
	unsigned char wasJumping;
	unsigned char wasLedgeHangJumping;
	float damageReceived;
	float landingDamageBonus;
	float impactSpeed;
	unsigned char bSynchronizeNavigation;
	unsigned char bOnSolidGround;
	unsigned char bOnSlopingGround;
	int iGroundMaterial;
	int iTargGroundMaterial;
	unsigned char Teleported;
	unsigned int hitLocation;
	float stunThreshold;
	float stunMeter;
	unsigned char isStunned;
	unsigned char isDead;
	unsigned char isCritical;
	unsigned char bForceBlock;
	int comboMeter;
	int groundComboMeter;
	unsigned char groundBlowout;
	unsigned char lastGroundBlowout;
	unsigned char groundTargetingCapsules;
	int standingStunComboMeter;
	unsigned char stunBlowout;
	unsigned char lastStunBlowout;
	float damageScale;
	EDefenseSkill defenseSkill;
	float stalkMin;
	float stalkMax;
	int stalkTarget;
	float stalkApproach;
	int stalkSpeed;
	int stalking_walkstop;
	int stalktimer;
	unsigned char guiOpen;
	unsigned char bPlayerInHideBound;
	unsigned char automaticLayeredAnims;
	float fallMinDamageSpeed;
	float fallMaxDamageSpeed;
	int fallingMode;
	unsigned char bCharacterTarget;
	float IK_timeInAimLayer;
	int soundId1;
	int soundId2;
	int soundId3;
	int soundId4;
	int soundId5;
	unsigned char dpad;
	unsigned char lc;
	unsigned char rc;
	unsigned char uc;
	unsigned char dc;
	float ctrlX;
	float ctrlZ;
	float ctrlCameraX;
	float ctrlCameraY;
	float ctrlSpeed;
	float ctrlAveSpeed;
	float ctrlAngle;
	float ctrlCameraSpeed;
	float ctrlCameraAngle;
	int doubleTapTicks;
	float ctrlX_delayed;
	float ctrlZ_delayed;
	float ctrlSpeed_delayed;
	float ctrlAveSpeed_delayed;
	float ctrlAngle_delayed;
	int heartFrontState;
	int heartBackState;
	int iAnimTick;
	int iSkipTicks;
	float IK_armWeaponTimer;
	float IK_postReloadDelay;
	unsigned char IK_bAllowIK;
	unsigned char IK_bAllowIKFire;
	char* IK_reloadAnim;
	int IK_reloadEventDelayTicks;
	float IK_panFOV;
	float IK_tiltFOV;
	unsigned char IK_bBlockIK;
	TDismembermentEvent dismemberment_Event;
	unsigned char callbackDataLocked;
	void* callbackData;

private:
	void LockCallbackData(void* data);
};

class TScrWatch;

// TScrLocals -- A character's script locals; each compiled character class supplies its own.
class TScrLocals : public TScrDeclareLocals
{
public:
	TScrLocals();
	virtual void QueryWatch(TArray<TScrWatch>&);
	virtual TScrLocals* Clone() = 0; // name reconstructed: the debug info leaves this slot unnamed
};

class TScrSequenceInstanceData;
class TScrCollision;
class TScrWatch;
// TCharacterMeshPair -- A mesh a character class has loaded, in the class's lock list.
class TCharacterMeshPair
{
public:
	int lockCount;
	TFileName meshName;
	unsigned char* dUsedAnimation;
	TCharacterMeshPair* pNext;
};

class TAttackTable;
class TInitBase_Character;

// TScriptCharacter -- A compiled character class: its sequences, scripts, animations and attack tables.
class TScriptCharacter
{
public:
	TScrSequenceInstanceData* dSequenceInst;
	bool fx_precached;
	int nSequence;
	TScrSequence** dSequence;
	int nInheritedSequence;
	int m_SequenceStartIndex;
	int m_SequenceEndIndex;
	TScriptCharacter* m_pParent;
	void* pHandle;
	TScriptCharacterInfo classInfo;
	char* pName;
	TScrLocals* pLocals;
	int nCollision;
	TScrCollision* dCollision;
	int nScript;
	TScrScript* dScript;
	int nRefAnimation;
	void** dRefAnimation;
	int nRefAnimationName;
	char** dRefAnimationName;
	int nForcedAnimation;
	int nAnimDir;
	char** dAnimDir;
	char* pSubLayerAnimationNames;
	int nSubLayerAnimationNames;
	int nWatch;
	TScrWatch* dWatch;
	int nRemappedAnims;
	short* dRemappedAnims;
	TCharacterMeshPair* pLockList;
	TAttackTable* pAttackTable;
	TAttackTable* pAttackTableCommon;
	bool valid;
	void (*PushCase)(...);
	void (*PopCase)(...);
	bool (*fnMoveCondition)(...);
	bool (*fnMoveRequirement)(...);

	TScriptCharacter();
	bool LoadAnimations(TInitBase_Character* pCharacter, TArray<const char*>& dAnimPackages, TArray<const char*>& dAnimNames, TArray<bool>& dUsed, bool abortOnFail);
};

#endif // SCRTYPES_H
