#ifndef CHARSCRIPTIMPLEMENT_H
#define CHARSCRIPTIMPLEMENT_H

#include "StdMathMatrix.h"

class ICharacter;
class ICharacterCapsules;
class TCharState_Game;
class TGCharScript_TargetFinder;
class TGCharInteraction;
class TCharScript_Render;
class TCharScript_LocalHealth;
class TGCharScript_HitTracker;
class TGrappleManager;

class TCharScriptData
{
public:
	unsigned int flags;
	float hitWallAngle;
	TVector hitWallNormal;
	TVector lastHitWallLocation;
	TVector lastHitWallFacing;
	TVector slipDirNormal;
	unsigned short lastHitWallSurfaceFlags;
	TMatrix4* pMatrix;
	ICharacter* pCharacter;
	ICharacterCapsules* pCapsules;
	TCharState_Game* pState;
	unsigned char unk64[12]; // m_dAIBranches
	int lCommandLockCount;
	bool m_bForceStateSwitch;
	unsigned char unk75[0x1e8 - 0x75]; // physical, sequences, nav, interact
	TGCharScript_TargetFinder* m_pTargetFinder;
	TGCharInteraction* m_pInteractRecord;
	TCharScript_Render* m_pGroupMeshRender;
	TCharScript_LocalHealth* m_pLocalHealthManager;
	TGCharScript_HitTracker* m_pHitTracker;
	TGrappleManager* m_grappleManager;
	// Members from omniMatrix through pNext are not declared yet.
	// The character's health as a percentage of its maximum; defined in ScriptFunc_Health.cpp.
	float Health_GetPercentage() const;
};
extern TCharScriptData* g_pCharData;
#endif
