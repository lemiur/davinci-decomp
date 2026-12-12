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

TGCoreInterface* TGCoreInterface::sm_pGCoreInterface;




























void TGCoreInterface::SetGCoreInterface(TGCoreInterface* pGCoreInterface) { sm_pGCoreInterface = pGCoreInterface; }


void TGCoreInterface::Init()
{
	InitRankStrings();
	InitPropertyFiles();




	ICameraControlManager::SetCameraControlManager(GetGCoreInterface()->CreateCameraManager());
}

// UNWRITTEN: void TGCoreInterface::InitPropertyFiles()
// {







// }

// UNWRITTEN: void TGCoreInterface::DeInitPropertyFiles()
// {












// }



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





// UNWRITTEN: void TGCoreInterface::DisplayDialogText(int, localization::TText, localization::TText, IObject*, float, const char*) { }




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

// UNWRITTEN: void TGCoreInterface::GetRelaunchParameters(TArray<TString>& dParam, TArray<TString>& dClearParam, const TString& mapname)
// {





























// }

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

// UNWRITTEN: void TGCoreInterface::PrecacheCharacters()
// {
//   TArray dList;
//   int n;
//   TScriptDef* pDef;
//   int i;
//   ICharacter* pObject;




























// }



void TGCoreInterface::UncacheCharacters() { bCachedCharacters = false; }

// bool TGCoreInterface::SetSequencerMap(const char* pMap, int spawnIndex) // NONMATCHING: needs TEInterface::pMapSequencer in EEngine.h
// {
// 	return g_pGInterface->pMapSequencer->SetCurrentMap(pMap, spawnIndex);
// }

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









// UNWRITTEN: char* TGCoreInterface::ReportSurfaceMiniFlags(int index)
// {


















// }







// UNWRITTEN: void TGCoreInterface::ReportPathNodeSwitches(int index, const char** pName, const char** pDesc)
// {





























// }








TSequenceExclusionContainer* TGCoreInterface::GetExcludeSequenceInfo(TArray<const char*>&) { return 0; }


// UNWRITTEN: IPointSpawnPlayer* TGCoreInterface::FindSpawnPoint(int index)
// {
//   TArray dPoint;
//   int i;
//   int useIndex;
//   int i;
























// }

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













// UNWRITTEN: void TGCoreInterface::Prop_SerializeAIControllers(TScriptDef* pScriptDef)
// {




















// }





// UNWRITTEN: TAIController* TGCoreInterface::CreateAIController(unsigned int nTrait, TAI* pAI, TAIBaseControllerInfo* pInfo)
// {
//   TAIPursue* pNewController;
//   TAIPursueControllerInfo NewInfo;
//   TAIAttack* pNewController;
//   TAIAttackControllerInfo NewInfo;
//   TAIIdle* pNewController;
//   TAIIdleControllerInfo NewInfo;
//   TAIPatrol* pNewController;
//   TAIPatrolControllerInfo NewInfo;
//   TAIStalk* pNewController;
//   TAIStalkControllerInfo NewInfo;
//   TAIGoto* pNewController;
//   TAIGotoControllerInfo NewInfo;
//   TAIPickup* pNewController;
//   TAIPickupControllerInfo NewInfo;
//   TAIFollow* pNewController;
//   TAIFollowControllerInfo NewInfo;




















// }





// UNWRITTEN: void TGCoreInterface::CopyAIControllerTrait(unsigned int nTrait, TAIBaseControllerInfo* pSrc, TAIControllerInfo* pDst)
// {























// }





// UNWRITTEN: void TGCoreInterface::SetAIControllerTrait(unsigned int nTrait, TAIControllerInfo* pDst)
// {













































// }


TAI* TGCoreInterface::CreateAI(ICharacter* pChar)
{
	return new TAI(pChar);
}




// int TGCoreInterface::GetAIDifficulty() // NONMATCHING: needs TEInterface::pDynamicParams in EEngine.h
// {
// 	return IStandard->base.pIF->pDynamicParams->aiDifficultyLevel;
// }





TAIAwarenessManager* TGCoreInterface::CreateAwarenessManager(TAI* ai)
{

	return new TAIAwarenessManager(ai);


}
