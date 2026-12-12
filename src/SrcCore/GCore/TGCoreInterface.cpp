#include "TGCoreInterface.h"
#include "stdMemory.h"
#include "GO.h"
#include "ICameraControl.h"
#include "ReactionSystem.h"
#include "LinkScript.h"
#include "StdSimple.h"
#include "AI.h"
#include "AwarenessManager.h"
#include "ICharacter.h"
#include "GameMapManager.h"
#include "GameExec.h"
#include "IPoint.h"
TGCoreInterface* TGCoreInterface::sm_pGCoreInterface;

#include "aidata.h"
#include "Pursue.h"
#include "Attack.h"
#include "idle.h"
#include "Patrol.h"
#include "Roam.h"
#include "stalk.h"
#include "Wall.h"
#include "GotoPt.h"
#include "GiveItem.h"
#include "Interaction.h"
#include "Retreat.h"
#include "PickupController.h"
#include "CoverPoint.h"
#include "Follow.h"
#include "RunAway.h"
#include "InstanceManager.h"
// flags: -inline noauto,deferred,bottomup
// Controller destructors stay out of the registration calls, as do the type-info array allocation helpers.
#include "MeshProperties.h"
#include "EGInterface.h"
#include "StdGlobalParams.h"
#include "StdMapSequencer.h"
#include "StdGlobalLocalizedText.hpp"
#include "EngineMain.h"


void TGCoreInterface::SetGCoreInterface(TGCoreInterface* pGCoreInterface) { sm_pGCoreInterface = pGCoreInterface; }


void TGCoreInterface::Init()
{
	InitRankStrings();
	InitPropertyFiles();




	ICameraControlManager::SetCameraControlManager(GetGCoreInterface()->CreateCameraManager());
}

// void TGCoreInterface::InitPropertyFiles() // NONMATCHING: needs TMeshPropertyReader and TWeaponPropertyReader definitions
// {


// 	m_meshPropertyReader = new TMeshPropertyReader;
// 	m_weaponPropertyReader = new TWeaponPropertyReader;

// 	m_meshPropertyReader->Init(IStandard->base.pIF->pRes);
// 	m_weaponPropertyReader->Init(IStandard->base.pIF->pRes);
// }

void TGCoreInterface::DeInitPropertyFiles()
{
	if (m_meshPropertyReader)
	{
		m_meshPropertyReader->Term(g_pGInterface->pRes);
		delete m_meshPropertyReader;
		m_meshPropertyReader = 0;
	}
	if (m_weaponPropertyReader)
	{
		m_weaponPropertyReader->Term(g_pGInterface->pRes);
		delete m_weaponPropertyReader;
		m_weaponPropertyReader = 0;
	}
}



void TGCoreInterface::InstanceInit() { }

void TGCoreInterface::DeInit()
{
	TReactionTable::Term();
	DeInitPropertyFiles();
}

void TGCoreInterface::SlayEd_Init()
{
	InitPropertyFiles();




	ICameraControlManager::SetCameraControlManager(CreateCameraManager());


}

void TGCoreInterface::SlayEd_Deinit()
{
	DeInitPropertyFiles();
}

ICameraControlManager* TGCoreInterface::CreateCameraManager()
{
	return new ICameraControlManager;
}

void TGCoreInterface::ScriptAllocatorInit(TIF_Standard* pStandard, const TString& gameName)
{
	TLinkScript::SetGameName(gameName);
	StdInterfaceAssign(pStandard->base);
}

void TGCoreInterface::ScriptAllocatorDeinit(TIF_Standard* pStandard)
{
	if (TLinkScript::g_pScriptFunction)
	{
		delete TLinkScript::g_pScriptFunction;
		TLinkScript::g_pScriptFunction = 0;
	}

	StdInterfaceAssign(pStandard->base);
}





void TGCoreInterface::DisplayDialogText(int, localization::TText, localization::TText, IObject*, float, const char*) { }




void TGCoreInterface::KillDialogText() { }
// void TGCoreInterface::GetAllBoneGroups(void* model, TArray<TCBoneAnimTarget>& dGroups) // NONMATCHING: needs TCBoneAnimTarget in CBoneAnim.h
// {

// 	if (model)
// 	{
// 		dGroups.SetLength(28);
// 		for (int i = 0; i < 28; ++i)
// 			TGMBoneGroupFactory::GetBoneGroup(model, (TCBoneGroup)i, dGroups[i]);
// 	}
// }

void TGCoreInterface::GetRelaunchParameters(TArray<TString>& dParam, TArray<TString>& dClearParam, const TString& mapname)
{
	IStandard->base.pIF->pStaticParams->sessionName.ReplaceCharacter(' ', '_');

	dParam.Add(TString("controller:%d", IStandard->base.pIF->pStaticParams->idxController));
	dParam.Add(TString("memoryunit:%d", IStandard->base.pIF->pStaticParams->idxMemoryUnit));
	dParam.Add(TString("pack:%d", IStandard->base.pIF->pStaticParams->setPackMode));
	dParam.Add(TString("session:%s", *IStandard->base.pIF->pStaticParams->sessionName));
	dParam.Add(TString("sessionload:%d", IStandard->base.pIF->pStaticParams->sessionLoad));
	dParam.Add(TString("nextmap:%d", IStandard->base.pIF->pStaticParams->nextmap));
	dParam.Add("preservebackbuffer:0");
	dParam.Add("useSelectScreen:0");
	dParam.Add("preservelogfile:1");
	dParam.Add(TString("spawnindex:%d", IStandard->base.pIF->pStaticParams->spawnIndex));
	dParam.Add(TString("map:%s", *mapname));
	dParam.Add("title:0");
	dParam.Add(TString("previousmap:%s", *IStandard->base.pIF->pStaticParams->levelName));
	dParam.Add(TString("cheats:%d", IStandard->base.pIF->pStaticParams->cheatsEnabled));
	dParam.Add(TString("resurrected:%d", IStandard->base.pIF->pStaticParams->resurrected));
	dParam.Add(TString("checkpoint:%d", IStandard->base.pIF->pStaticParams->checkpoint));
	dParam.Add(TString("spawnindex:%d", IStandard->base.pIF->pStaticParams->spawnIndex)); // QUIRK: the same option is added twice (LO16 at 004c17a0 and 004c190c).
	dParam.Add(TString("autosave:%d", IStandard->base.pIF->pStaticParams->autoSave));


	if (!mapname.Length())
	{
		dClearParam.Add("controller");
		dClearParam.Add("memoryunit");
		dClearParam.Add("session");
		dClearParam.Add("sessionload");
	}
}

int TGCoreInterface::ConvertStringToRank(const char* pString)
{
	for (int n = 0; n < m_dRankStrings.Length(); ++n)
	{
		if (!StrICmp(pString, m_dRankStrings[n]))
			return n;
	}

	return -1;
}

const char* TGCoreInterface::ConvertRankToString(int rank)
{
	if (rank >= 0 && rank < m_dRankStrings.Length())
		return m_dRankStrings[rank];
	return 0;
}

void TGCoreInterface::PrecacheCharacters()
{
	if (bCachedCharacters)
		return;

	bCachedCharacters = true;

	TArray<TString> dList;
	TGO::List_GetTypeNames(dList, ICharacter::GetRTTI(), true);

	for (int n = 0; n < dList.Length(); ++n)
	{
		TScriptDef* pDef = TInstanceManager::FindScriptDef(*dList[n]);

		ICharacter* pCharacter = rtti_cast<ICharacter>(pDef->CreateInstance());



		if (pCharacter->pBaseInformation)
		{
			for (int i = 0; pCharacter->pBaseInformation->m_dMeshData[i].m_Description; ++i)
			{
				ICharacter* pObject = static_cast<ICharacter*>(TGO::Object_SpawnBegin(pDef->GetTypeInfo()));

				pObject->m_MeshIdentifier = i;


				if (TGO::Object_SpawnEnd(pObject, 0, TMatrix4(true), true))
					pObject->Ghost();

				if (IStandard->base.pIF->pStaticParams->precacheCharacters == 1)
					break;
			}
		}
	}
}



void TGCoreInterface::UncacheCharacters() { bCachedCharacters = false; }

bool TGCoreInterface::SetSequencerMap(const char* pMap, int spawnIndex)
{
	return g_pGInterface->pMapSequencer->SetCurrentMap(pMap, spawnIndex);
}

void TGCoreInterface::Nextmap()
{
	gGame->m_pManager_Map->Queue_MapChange("", false, true, "", false);
}

void TGCoreInterface::GetGameModeNames(TArray<TString>& dModeNames, TArray<int>& dModeFlags)
{
	dModeNames.Add("Shell");
	dModeFlags.Add(1);
	dModeNames.Add("Action");
	dModeFlags.Add(2);
}

TGPropertyReader* TGCoreInterface::GetPropReader(int readerID)
{
	switch (readerID)
	{
	case 0:

		return m_weaponPropertyReader;

	case 1:

		return m_meshPropertyReader;
	}

	return 0;
}

void TGCoreInterface::QueryMemoryBudgets(float* pDst, bool forcePS2, bool forceXbox)
{
	float* pGet = QueryMemoryBudgets(forcePS2, forceXbox);

	MemCpy(pDst, pGet, 8 * sizeof(float));
}









const char* TGCoreInterface::ReportSurfaceMiniFlags(int index)
{
	if (index-- == 0) return "Preclude Stepup";
	if (index-- == 0) return "Allow Ledge Grab";
	if (index-- == 0) return "Ladder Grab";
	if (index-- == 0) return "Climbable - Indy";
	if (index-- == 0) return "Allow Slope Sliding - Indy";
	if (index-- == 0) return "Narrow Slippy Ledge - Indy";
	if (index-- == 0) return "Allow Wall Hug - Rhap";
	if (index-- == 0) return "Not used";
	if (index-- == 0) return "Allow Step Up";
	if (index-- == 0) return "Not used 2";
	if (index-- == 0) return "Not used 3";
	if (index-- == 0) return "No Ledge Down";
	if (index-- == 0) return "Vaultable";
	if (index-- == 0) return "Not used 4";
	if (index-- == 0) return "Not used 5";
	if (index) return 0;

	return "No Wall Splat";
}







void TGCoreInterface::ReportPathNodeSwitches(int index, const char** pName, const char** pDesc)
{
	if ((1u << index) & (1u << 0)) { *pName = "Walk"; *pDesc = "Can I walk between the nodes."; return; }
	if ((1u << index) & (1u << 1)) { *pName = "Jump"; *pDesc = "Can I jump between the nodes?"; return; }
	if ((1u << index) & (1u << 2)) { *pName = "Float"; *pDesc = "Can I float between the nodes?"; return; }
	if ((1u << index) & (1u << 3)) { *pName = "ZipLine"; *pDesc = "Does this connect a zipline?"; return; }
	if ((1u << index) & (1u << 4)) { *pName = "Ladder"; *pDesc = "Does a ladder connect the nodes?"; return; }
	if ((1u << index) & (1u << 5)) { *pName = "Door"; *pDesc = "Can I open a door?"; return; }
	if ((1u << index) & (1u << 6)) { *pName = "LedgeGrab"; *pDesc = "Can I grab a ledge?"; return; }
	if ((1u << index) & (1u << 24)) { *pName = "WallClimb"; *pDesc = "Can I climb a wall?"; return; }
	if ((1u << index) & (1u << 7)) { *pName = "Preclude Step Up"; *pDesc = "Prevent ledge step up."; return; }
	if ((1u << index) & (1u << 8)) { *pName = "Pipe"; *pDesc = "Pipe connects the nodes."; return; }
	if ((1u << index) & (1u << 9)) { *pName = "Vault"; *pDesc = "Vault connects the nodes."; return; }
	if ((1u << index) & (1u << 10)) { *pName = "VineClimb"; *pDesc = "Vine Climb connects the nodes"; return; }
	if ((1u << index) & (1u << 11)) { *pName = "BreakThrough"; *pDesc = "Need to break through between nodes."; return; }
	if ((1u << index) & (1u << 12)) { *pName = "FenceHole"; *pDesc = "Move thru fence hole."; return; }
	if ((1u << index) & (1u << 13)) { *pName = "WhipSwing"; *pDesc = "Whip swing between nodes."; return; }
	if ((1u << index) & (1u << 14)) { *pName = "RopeSwing"; *pDesc = "Rope swing between nodes."; return; }
	if ((1u << index) & (1u << 15)) { *pName = "WallHug"; *pDesc = "Wall hug between nodes."; return; }
	if ((1u << index) & (1u << 16)) { *pName = "WallJump"; *pDesc = "Wall jump between nodes."; return; }
	if ((1u << index) & (1u << 17)) { *pName = "Crouch"; *pDesc = "Must crouch between nodes."; return; }
	if ((1u << index) & (1u << 18)) { *pName = "MonkeyBars"; *pDesc = "MonkeyBars connect the nodes."; return; }
	if ((1u << index) & (1u << 19)) { *pName = "BalanceBeam"; *pDesc = "Balance Beam connects the nodes."; return; }
	if ((1u << index) & (1u << 20)) { *pName = "WallPaths"; *pDesc = "Nodes are on a wall."; return; }
	if ((1u << index) & (1u << 21)) { *pName = "SlipperySlopeUp"; *pDesc = "Nodes are on a upward slope."; return; }
	if ((1u << index) & (1u << 22)) { *pName = "SlipperySlopeDown"; *pDesc = "Nodes are on a downward slope."; return; }
	if ((1u << index) & (1u << 23)) { *pName = "Walk to float"; *pDesc = "Walk to float transition."; return; }


	*pName = 0;
	*pDesc = 0;
}








TSequenceExclusionContainer* TGCoreInterface::GetExcludeSequenceInfo(TArray<const char*>&) { return 0; }


IPointSpawnPlayer* TGCoreInterface::FindSpawnPoint(int index)
{
	TArray<IObject*> dPoint;
	TGO::List_GetNearObject(dPoint, TProximity(), IPointSpawnPlayer::GetClassScriptDef(), true, -1, false);


	for (int i = dPoint.Length() - 1; i >= 0; --i)
		if (!static_cast<IPointSpawnPlayer*>(dPoint[i])->IsStartupSpawn())
			dPoint.Remove(i);

	if (dPoint.Length())
	{
		int useIndex = -1;
		for (int i = 0; i < dPoint.Length(); ++i)
		{
			if (static_cast<IPointSpawnPlayer*>(dPoint[i])->m_spawnIndex == index)
			{
				useIndex = i;
				break;
			}
		}
		if (useIndex == -1)
		{


			useIndex = 0;
		}
		return static_cast<IPointSpawnPlayer*>(dPoint[useIndex]);
	}
	return 0;
}

void TGCoreInterface::PlayGlobalRumble(const char* rumbleName, float duration, float fadeUpTime, float fadeDownTime, bool loop, int rumbleSource, float range)
{
	TGO::GetPrimaryCharacter()->Rumble(rumbleName, duration, fadeUpTime, fadeDownTime, loop, rumbleSource, range);
}

void TGCoreInterface::Query_Players(TArray<IObject*>& players)
{
	if (TGO::GetPlayer())
		players.Add(TGO::GetPlayer());
}








int TGCoreInterface::GetNumberOfAIControllers() { return 16; }
#define CREATE_AI_CONTROLLER(trait, Type, name) \
	case trait: { \
		Type* pNewController; \
		if (pInfo) \
			pNewController = new Type(pAI, pInfo); \
		else { \
			Type##ControllerInfo NewInfo; \
			pNewController = new Type(pAI, &NewInfo); \
		} \
		pNewController->m_pName = name; \
		pNewController->m_type = trait; \
		return pNewController; }

void TGCoreInterface::Prop_SerializeAIControllers(TScriptDef* pScriptDef) // NONMATCHING: bytes match but no line table emitted for the controller property macros
{
	pScriptDef->Prop_Controller_AddNull("None");
	pScriptDef->_fl_Prop_Controller_Add("Pursue", TAIPursueControllerInfo(), "TGCoreInterface.cpp", __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Attack", TAIAttackControllerInfo(), "TGCoreInterface.cpp", __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Idle", TAIIdleControllerInfo(), "TGCoreInterface.cpp", __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Patrol", TAIPatrolControllerInfo(), "TGCoreInterface.cpp", __LINE__);

	pScriptDef->_fl_Prop_Controller_Add("Roam", TAIRoamControllerInfo(), "TGCoreInterface.cpp", __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Stalk", TAIStalkControllerInfo(), "TGCoreInterface.cpp", __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Wall", TAIWallControllerInfo(), "TGCoreInterface.cpp", __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Goto", TAIGotoControllerInfo(), "TGCoreInterface.cpp", __LINE__);

	pScriptDef->_fl_Prop_Controller_Add("Give Item", TAIGiveItemControllerInfo(), "TGCoreInterface.cpp", __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Interaction", TAIInteractionControllerInfo(), "TGCoreInterface.cpp", __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Retreat", TAIRetreatControllerInfo(), "TGCoreInterface.cpp", __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("Pickup", TAIPickupControllerInfo(), "TGCoreInterface.cpp", __LINE__);

	pScriptDef->_fl_Prop_Controller_Add("CoverPoint", TAICoverPointControllerInfo(), "TGCoreInterface.cpp", __LINE__);

	pScriptDef->_fl_Prop_Controller_Add("Follow", TAIFollowControllerInfo(), "TGCoreInterface.cpp", __LINE__);
	pScriptDef->_fl_Prop_Controller_Add("RunAway", TAIRunAwayControllerInfo(), "TGCoreInterface.cpp", __LINE__);
}





TAIController* TGCoreInterface::CreateAIController(unsigned int nTrait, TAI* pAI, TAIBaseControllerInfo* pInfo)
{
	switch (nTrait) {
	CREATE_AI_CONTROLLER(AI_CONTROLLER_PURSUE, TAIPursue, "Pursue")
	CREATE_AI_CONTROLLER(AI_CONTROLLER_ATTACK, TAIAttack, "Attack")
	CREATE_AI_CONTROLLER(AI_CONTROLLER_IDLE, TAIIdle, "Idle")
	CREATE_AI_CONTROLLER(AI_CONTROLLER_PATROL, TAIPatrol, "Patrol")




	CREATE_AI_CONTROLLER(AI_CONTROLLER_STALK, TAIStalk, "Stalk")



	CREATE_AI_CONTROLLER(AI_CONTROLLER_GOTO, TAIGoto, "Goto")






	CREATE_AI_CONTROLLER(AI_CONTROLLER_PICKUP, TAIPickup, "Pickup")





	CREATE_AI_CONTROLLER(AI_CONTROLLER_FOLLOW, TAIFollow, "Follow")







	}
	return 0;
}

#undef CREATE_AI_CONTROLLER



void TGCoreInterface::CopyAIControllerTrait(unsigned int nTrait, TAIBaseControllerInfo* pSrc, TAIControllerInfo* pDst) // NONMATCHING: bytes match with an extra switch row at line 508
{



	SetAIControllerTrait(nTrait, pDst);
	switch (nTrait) {
	case AI_CONTROLLER_PURSUE: *static_cast<TAIPursueControllerInfo*>(pDst->m_pData) = *static_cast<TAIPursueControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_ATTACK: *static_cast<TAIAttackControllerInfo*>(pDst->m_pData) = *static_cast<TAIAttackControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_IDLE: *static_cast<TAIIdleControllerInfo*>(pDst->m_pData) = *static_cast<TAIIdleControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_PATROL: *static_cast<TAIPatrolControllerInfo*>(pDst->m_pData) = *static_cast<TAIPatrolControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_ROAM: *static_cast<TAIRoamControllerInfo*>(pDst->m_pData) = *static_cast<TAIRoamControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_STALK: *static_cast<TAIStalkControllerInfo*>(pDst->m_pData) = *static_cast<TAIStalkControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_WALL: *static_cast<TAIWallControllerInfo*>(pDst->m_pData) = *static_cast<TAIWallControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_GOTO: *static_cast<TAIGotoControllerInfo*>(pDst->m_pData) = *static_cast<TAIGotoControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_GIVEITEM: *static_cast<TAIGiveItemControllerInfo*>(pDst->m_pData) = *static_cast<TAIGiveItemControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_INTERACTION: *static_cast<TAIInteractionControllerInfo*>(pDst->m_pData) = *static_cast<TAIInteractionControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_RETREAT: *static_cast<TAIRetreatControllerInfo*>(pDst->m_pData) = *static_cast<TAIRetreatControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_PICKUP: *static_cast<TAIPickupControllerInfo*>(pDst->m_pData) = *static_cast<TAIPickupControllerInfo*>(pSrc); break;

	case AI_CONTROLLER_COVERPOINT: *static_cast<TAICoverPointControllerInfo*>(pDst->m_pData) = *static_cast<TAICoverPointControllerInfo*>(pSrc); break;

	case AI_CONTROLLER_FOLLOW: *static_cast<TAIFollowControllerInfo*>(pDst->m_pData) = *static_cast<TAIFollowControllerInfo*>(pSrc); break;
	case AI_CONTROLLER_RUNAWAY: *static_cast<TAIRunAwayControllerInfo*>(pDst->m_pData) = *static_cast<TAIRunAwayControllerInfo*>(pSrc); break;
	}
}





void TGCoreInterface::SetAIControllerTrait(unsigned int nTrait, TAIControllerInfo* pDst) // NONMATCHING: the compiler expands each typed delete
{


	switch (pDst->m_nTrait)
	{
	case AI_CONTROLLER_NONE: pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_PURSUE: delete static_cast<TAIPursueControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_ATTACK: delete static_cast<TAIAttackControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_IDLE: delete static_cast<TAIIdleControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_PATROL: delete static_cast<TAIPatrolControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_ROAM: delete static_cast<TAIRoamControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_STALK: delete static_cast<TAIStalkControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_WALL: delete static_cast<TAIWallControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_GOTO: delete static_cast<TAIGotoControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_GIVEITEM: delete static_cast<TAIGiveItemControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_INTERACTION: delete static_cast<TAIInteractionControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_RETREAT: delete static_cast<TAIRetreatControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_PICKUP: delete static_cast<TAIPickupControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;

	case AI_CONTROLLER_COVERPOINT: delete static_cast<TAICoverPointControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_FOLLOW: delete static_cast<TAIFollowControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_RUNAWAY: delete static_cast<TAIRunAwayControllerInfo*>(pDst->m_pData); pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	default: pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	}
	pDst->SetData(nTrait, 0);
	switch (pDst->m_nTrait) {
	case AI_CONTROLLER_NONE: pDst->SetData(AI_CONTROLLER_NONE, 0); break;
	case AI_CONTROLLER_PURSUE: pDst->SetData(AI_CONTROLLER_PURSUE, new TAIPursueControllerInfo); break;
	case AI_CONTROLLER_ATTACK: pDst->SetData(AI_CONTROLLER_ATTACK, new TAIAttackControllerInfo); break;
	case AI_CONTROLLER_IDLE: pDst->SetData(AI_CONTROLLER_IDLE, new TAIIdleControllerInfo); break;
	case AI_CONTROLLER_PATROL: pDst->SetData(AI_CONTROLLER_PATROL, new TAIPatrolControllerInfo); break;
	case AI_CONTROLLER_ROAM: pDst->SetData(AI_CONTROLLER_ROAM, new TAIRoamControllerInfo); break;
	case AI_CONTROLLER_STALK: pDst->SetData(AI_CONTROLLER_STALK, new TAIStalkControllerInfo); break;
	case AI_CONTROLLER_WALL: pDst->SetData(AI_CONTROLLER_WALL, new TAIWallControllerInfo); break;
	case AI_CONTROLLER_GOTO: pDst->SetData(AI_CONTROLLER_GOTO, new TAIGotoControllerInfo); break;
	case AI_CONTROLLER_GIVEITEM: pDst->SetData(AI_CONTROLLER_GIVEITEM, new TAIGiveItemControllerInfo); break;
	case AI_CONTROLLER_INTERACTION: pDst->SetData(AI_CONTROLLER_INTERACTION, new TAIInteractionControllerInfo); break;
	case AI_CONTROLLER_RETREAT: pDst->SetData(AI_CONTROLLER_RETREAT, new TAIRetreatControllerInfo); break;
	case AI_CONTROLLER_PICKUP: pDst->SetData(AI_CONTROLLER_PICKUP, new TAIPickupControllerInfo); break;

	case AI_CONTROLLER_COVERPOINT: pDst->SetData(AI_CONTROLLER_COVERPOINT, new TAICoverPointControllerInfo); break;

	case AI_CONTROLLER_FOLLOW: pDst->SetData(AI_CONTROLLER_FOLLOW, new TAIFollowControllerInfo); break;
	case AI_CONTROLLER_RUNAWAY: pDst->SetData(AI_CONTROLLER_RUNAWAY, new TAIRunAwayControllerInfo); break;
	default: pDst->SetData(-1, 0); break;
	}
}


TAI* TGCoreInterface::CreateAI(ICharacter* pChar)
{
	return new TAI(pChar);
}




int TGCoreInterface::GetAIDifficulty()
{
	return IStandard->base.pIF->pDynamicParams->aiDifficultyLevel;
}





TAIAwarenessManager* TGCoreInterface::CreateAwarenessManager(TAI* ai)
{

	return new TAIAwarenessManager(ai);


}
