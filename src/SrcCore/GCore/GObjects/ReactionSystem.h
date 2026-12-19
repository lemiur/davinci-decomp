#ifndef REACTIONSYSTEM_H
#define REACTIONSYSTEM_H

#include "StdIDString.h"
#include "StdDynArray.h"
#include "StdMathVector.h"

class TGenericTable;

class TReactionDescDetailed
{
public:
	int powerLevel;
	int rankFlags;
	int rankLevel;
	int modifiedPowerLevel;
	int modifiedRankLevel;
	int modifiedRankFlags;
	unsigned char unk18[12]; // moveTypes
	unsigned char unk24[12]; // attackerClassTypes
	unsigned char unk30[12]; // defenderClassTypes
	TGenericTable* powerLevel_table;
	float modifiedDamage;
	float damage;
	int damageTicks;
	TGenericTable* damage_table;
	int damageAttacker;
	TGenericTable* damageAttacker_table;
	short lengthMod;
	TGenericTable* lengthMod_table;
	short lengthModBlock;
	TGenericTable* lengthModBlock_table;
	short minRange;
	short maxRange;
	TGenericTable* range_table;
	TVector modifiedMomentumVector;
	float modifiedMomentumBlockValue;
	TVector momentumVector;
	float momentumBlockValue;
	bool bHitBlockingCharacter;
	TGenericTable* momentum_table;
	int homingTicks;
	TGenericTable* homingTicks_table;
	int homingOffset;
	TGenericTable* homingOffset_table;
	TString reaction;
	TGenericTable* reaction_table;
	TString reactionAttacker;
	TGenericTable* reactionAttacker_table;
	TString sound;
	float soundVolume;
	TGenericTable* sound_table;
	TIDString effect;
	TGenericTable* effect_table;
	TString strCharacterSkinDamageType;
	TGenericTable* characterSkinDamageType_table;
	int tween;
	TGenericTable* tween_table;
	int skip;
	TGenericTable* skip_table;
	int tweenAttacker;
	TGenericTable* tweenAttacker_table;
	int skipAttacker;
	TGenericTable* skipAttacker_table;
};

class IObject;
class ICharacter;
class TRegisterCapsule;
class TScrSequence;
class TAttackInfo;
class TReaction;
class TGReactionConditionChecker;
class TTableLockInfo;
class TReactionGenericTable;
template <int N> class TBitField;

class TAttackCollisionBoneData
{
public:
	TAttackCollisionBoneData() { m_pAttackerCapsule = m_pDefenderCapsule = 0; }
	void Clear() { m_pAttackerCapsule = 0; m_pDefenderCapsule = 0; }
	TRegisterCapsule* m_pAttackerCapsule;
	TRegisterCapsule* m_pDefenderCapsule;
};

class TAttackCollision
{
public:
	TAttackCollision()
	{
		m_pSpecialReactionTable = 0;
		m_attackPowerLevel = 0;
		m_attackRankFlags = 0;
		m_pAttackerCharacter = 0;
		m_pAttacker = 0;
		m_pUseCommonReactionTable = 0;
		m_pUseGrappleTable = 0;
		m_pDefender = 0;
		m_pUseReactionTable = 0;
		m_pAttackSequence = 0;
		m_damageOverride = 0;
		m_haltTargetVelocity = true;
	}

	IObject* m_pAttacker;
	ICharacter* m_pAttackerCharacter;
	ICharacter* m_pDefender;
	TArray<TString> m_dReactionEntryNames;
	TString m_forceReactionName;
	TScrSequence* m_pAttackSequence;
	TReactionGenericTable* m_pSpecialReactionTable;
	TString m_attackerLabel;
	TReactionGenericTable* m_pUseReactionTable;
	TReactionGenericTable* m_pUseCommonReactionTable;
	TReactionGenericTable* m_pUseGrappleTable;
	TVector m_attackerWorldPoint;
	TVector m_attackerWorldVelocity;
	TAttackCollisionBoneData m_boneData;
	int m_attackPowerLevel;
	int m_attackRankFlags;
	unsigned int m_damageType;
	float m_damageOverride;
	bool m_haltTargetVelocity;
};

class TGenericTable
{
public: static bool ReadDamage(TArray<const char*>& dList, short& damage, short& damageTicks, short& damageAttacker, short& damageAttackerTicks, TString& error);
	TTableLockInfo* pLockInfo;
};

class TReactionGenericTable : public TGenericTable
{
public:
	virtual bool Detect(const TAttackCollision& attackData, TReaction& dst, unsigned int& testHitLocation,
		const TBitField<64>& testCategory, TArray<TString>& dAttackerClass, TArray<TString>& dDefenderClass,
		const TAttackInfo* attackInfo, const TGReactionConditionChecker& aCondChecker) const = 0;
};

class TReactionTable : public TReactionGenericTable
{
public:
	virtual bool Detect(const TAttackCollision& attackData, TReaction& dst, unsigned int& testHitLocation,
		const TBitField<64>& testCategory, TArray<TString>& dAttackerClass, TArray<TString>& dDefenderClass,
		const TAttackInfo* attackInfo, const TGReactionConditionChecker& aCondChecker) const;
	static void Term();
	// Instance members from m_TableDataSize onward are not yet reconstructed.
};

#endif
