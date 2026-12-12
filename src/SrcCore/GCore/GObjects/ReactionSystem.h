#ifndef REACTIONSYSTEM_H
#define REACTIONSYSTEM_H

#include "StdIDString.h"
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

class TReactionTable
{
public:
	static void Term();
	// Instance members not yet reconstructed.
};

#endif
