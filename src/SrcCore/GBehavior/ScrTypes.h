#ifndef SCRTYPES_H
#define SCRTYPES_H
#include "StdBitField.h"
#include "StdDynArray.h"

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
	char* pDesc;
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

class TScrSequenceInstanceData;
class TScrLocals;
class TScrCollision;
class TScrWatch;
class TCharacterMeshPair;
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
