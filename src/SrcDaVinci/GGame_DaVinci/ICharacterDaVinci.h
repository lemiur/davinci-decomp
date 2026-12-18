#ifndef ICHARACTERDAVINCI_H
#define ICHARACTERDAVINCI_H
#include "ICharacter.h"
#include "GO.h"

// Partial declarations reconstructed for the DaVinci trigger units, with the
// recorded RTTI rows on their lines (ICharacterDaVinci 127, IDaVinciCharacterManager
// 510). The complete ICharacterDaVinci (size 0x10f0, defined in ICharacterDaVinci.cpp)
// also has its virtual overrides from slot 164 and the recorded members from +0xae0
// onward (m_szBumpFile, m_EnableBumpBounds, m_AIDataDaVinci, ...); this header also
// records THealthTrigger (107) and ITriggerInvestigate (530).
#include "IWallAmbushPoint.h"
class IBehaviorEnabler; class TDaVinciBumpBoundManager; class TPositioner; class IInvestigationMode; class IEnvironmentalAmbush; class ITriggerActivateInteraction; class IBackupManager; class IAllyManagerDaVinci; class TProjectorLight; class TNewScreenItem; class TTextScreenItem;
enum TAmbushAngleDirection { AMBUSH_ANGLE_Forward, AMBUSH_ANGLE_Backwards, AMBUSH_ANGLE_Right, AMBUSH_ANGLE_Left, AMBUSH_ANGLE_Count };
#include "aidata.h"

// TAIDataDaVinci -- The game's AI data adds the ally ability switches (Prop_Serialize is in ICharacterDaVinci.cpp).
class TAIDataDaVinci : public TAIData
{
public:
	virtual void Prop_Serialize(TScriptDef* scriptDef);
	bool m_bAllowStayAbility; // +0x2d4
	bool m_bAllowFollowAbility; // +0x2d5
	bool m_bAllowCharacterSwitching; // +0x2d6
};


































































































class ICharacterDaVinci : public ICharacter
{
public:
	ENTITY_RTTI(ICharacterDaVinci, ICharacter)
	virtual void Health_Change(float delta, bool overrideGodMode, IObject* pAttacker);
	TString m_szBumpFile; // +0xae0
	unsigned char m_EnableBumpBounds; // +0xae4
	TDaVinciBumpBoundManager* m_pBumpManager; // +0xae8
	TAIDataDaVinci m_AIDataDaVinci; // +0xaec

	int m_PointOfInterest; // +0xdc4
	// m_navResult
	unsigned char unkDC8[0xe20 - 0xdc8];
	float m_fLastWallHeight; // +0xe20
	unsigned char m_bNavEnable; // +0xe24
	// m_DaVinciNavTest, m_meshParts
	unsigned char unkE25[0xe64 - 0xe25];
	unsigned char m_InAmbushBound; // +0xe64
	TAmbushDirection m_ambushDirection; // +0xe68
	unsigned char m_CanObjectAmbush; // +0xe6c
	TAmbushAngleDirection m_envAmbushDir; // +0xe70
	IEnvironmentalAmbush* m_ambushingObject; // +0xe74
	TPositioner* m_positioner; // +0xe78
	float m_processUseDelay; // +0xe7c
	float m_nextAmbushCheck; // +0xe80
	float m_nextDangerCheck; // +0xe84
	unsigned char m_inPIS; // +0xe88
	IInvestigationMode* m_investigationMode; // +0xe8c
	float m_deathFadeTime; // +0xe90
	float m_screenAlpha; // +0xe94
	float m_hideBoundDiffuseScaleCache; // +0xe98
	int m_initialSegment; // +0xe9c
	float m_pushTimer; // +0xea0
	float m_lastPushTimer; // +0xea4
	unsigned char m_isCombatHudActive; // +0xea8
	unsigned char m_canPlayerWallHug; // +0xea9
	unsigned char m_canPlayerBodyDrag; // +0xeaa
	unsigned char m_isPlayerInThrow; // +0xeab
	TTextScreenItem* deathText; // +0xeac
	TTextScreenItem* deathContinue; // +0xeb0
	TNewScreenItem* continueButton; // +0xeb4
	TTextScreenItem* deathEnd; // +0xeb8
	TNewScreenItem* exitButton; // +0xebc
	// m_healthTriggers, m_playableAllies
	unsigned char unkEC0[0xed8 - 0xec0];
	TArray<IBehaviorEnabler*> m_behaviorTriggers; // +0xed8 DWARF: element type not recorded (pointer arrays share TArrayImpl<int>)
	unsigned char m_fadeDown; // +0xee4
	float m_fadeTime; // +0xee8
	// m_behaviorTextList
	unsigned char unkEEC[0xef8 - 0xeec];
	TTextScreenItem* m_behaviorTextItem; // +0xef8
	short m_skullBoneIndex; // +0xefc
	// m_diffuseCache, m_specularCache
	unsigned char unkEFE[0xf18 - 0xefe];
	float m_hideTimer; // +0xf18
	unsigned char m_bAllowAllyTarget; // +0xf1c
	// m_cnt, logInput, logOutput, m_groundAnswer, m_WallInterrogationCollisionInfo
	unsigned char unkF1D[0x1060 - 0xf1d];
	float m_throwDistance; // +0x1060
	float m_throwSpeed; // +0x1064
	float m_throwDirection; // +0x1068
	ITriggerActivateInteraction* m_playerInteraction; // +0x106c
	TMatrix4 m_storedPosition; // +0x1070
	unsigned char m_CanCallForBackup; // +0x10b0
	unsigned char m_CharacterCalledForBackup; // +0x10b1
	IBackupManager* m_pBackupManager; // +0x10b4
	int m_CombatBound; // +0x10b8
	float m_CombatBound_Radius; // +0x10bc
	float m_CombatBound_Height; // +0x10c0
	float m_CombatBound_TargetRadius; // +0x10c4
	float m_CombatBound_TargetHeight; // +0x10c8
	unsigned char m_playerProxy; // +0x10cc
	TProjectorLight* m_testLight; // +0x10d0
	int m_CharacterID; // +0x10d4
	int m_BackupCallerID; // +0x10d8
	unsigned char m_bWaitingForBackup; // +0x10dc
	IAllyManagerDaVinci* m_pAllyManager; // +0x10e0
	unsigned char m_bAllowCharacterPush; // +0x10e4
	unsigned char m_bTrackPlayer; // +0x10e5
	unsigned char m_bIsTrackingPlayer; // +0x10e6
	unsigned char m_playableAlly; // +0x10e7
	unsigned int m_textureVariationIndex; // +0x10e8
};












































































































































































































































































































class IDaVinciCharacterManager : public IEntity
{
public:
	ENTITY_RTTI(IDaVinciCharacterManager, IEntity)
	static IInstance* GetSingleton();
	void SwitchToAllyCharacter();
};

#endif // ICHARACTERDAVINCI_H
