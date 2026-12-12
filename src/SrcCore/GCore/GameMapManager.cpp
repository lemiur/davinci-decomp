// Line table: Manager_Base.h, TGCoreInterface.h, StdDynArray.hpp
#include "GameMapManager.h"
























































































































































































































































































































































// void TPerformanceTracker::Frame(float elapsed) // NONMATCHING: needs TEInterface::pTimer in EGInterface.h
// {
// 	if (!enabled)
// 		return;
//
// 	accumulateElapsed += elapsed;
// 	if (nFrameTime < 256)
// 		dFrameTime[nFrameTime++] = elapsed;
//
// 	if (elapsed > 0.034f)
// 		timeUnderTarget += elapsed;
// 	else
// 		timeAboveTarget += elapsed;
//
// 	if (accumulateElapsed >= 0.2f)
// 	{
// 		accumulateElapsed -= 0.2f;
//
// 		float sum_elapsed = 0.0f;
// 		for (int i = 0; i < nFrameTime; ++i)
// 		{
// 			sum_elapsed += dFrameTime[i];
// 		}
//
// 		TNode node;
//
//
//
// 		node.m_charCount = 0;
//
//
// 		if (sum_elapsed != 0.0f)
// 		{
// 			node.m_averageFPS = (unsigned short)(0.5f + nFrameTime / sum_elapsed);
// 		}
// 		else
// 		{
// 			node.m_averageFPS = 0;
// 		}
//
// 		for (int i = 0; i < TIMER_GROUP_COUNT; ++i)
// 			node.m_timerTimes[i] = g_pGInterface->pTimer->dGroup[i].results.aveTime;
//
// 		dNode.Add(node);
//
// 		nFrameTime = 0;
// 	}
// }



// UNWRITTEN: void TPerformanceTracker::LogOutput()
// {
//   TString displayName;
//   TString fname;
//   TFileWriteText file;
//   unsigned int i;
//   TString msg;
//   float time;
//   int i;
//   float sum;
//   unsigned int j;



















































// }




// TGameMapManager::TGameMapManager() // NONMATCHING: needs TEInterface::pStaticParams in EGInterface.h and TStaticParams::logFramerate for TPerformanceTracker
// 	: m_fJustLoadedMap(false)
// {
// 	m_isValid = false;

// 	m_pLevelProperties = 0;

// 	m_queueMapChange = false;
// 	m_queueMainMenu = false;

// 	m_debugNextmap = false;

// 	m_outroPlayed = false;
// 	m_sameMap = false;
// }
TGameMapManager::~TGameMapManager()
{
}

// UNWRITTEN: void TGameMapManager::ManageMap_SetInstances(TArray<IInstance*> dInstance, TPathSystem* pPathSystem, const TFileName& mapName)
// {
//   int i;
//   IInstance* pInstance;
//   ISectorInfo* pSect;
//   int j;
//   int i;
//   TString capsName;
//   TSequenceUsageTracker* pTracker;
//   int i;
//   TStandardPersistent* pTSP;
//   TArray dList[3];
//   int i;
//   IObject* pObj;
//   int pass;
//   TArray& dInstance;
//   int i;
//   IObject* pObject;
//   unsigned char bInitSuccess;
//   int nSkybox;
//   int i;
//   ISectorInfo* pInfo;
















































































































































































































































































// }
// void TGameMapManager::ManageMap_Free(TPCollisionSystem* pCollisionSystem) // NONMATCHING: needs TEInterface::pEngine in EGInterface.h and TIF_EngineAPI::Scene_End
// {
// 	if (!m_isValid)
// 		return;

// 	IStandard->base.pIF->pEngine->Scene_End();





// 	gGame->m_pManagerObject->Physics_GlobalEnable(false, pCollisionSystem);


// 	pCollisionSystem->ClearWorld();



// 	ILevelProperties::s_globalInstance = 0;
// 	IPickup::UncachePickups();
// 	TGCoreInterface::GetGCoreInterface()->UncacheCharacters();

// 	m_isValid = true; // QUIRK: freeing the map writes true back to the validity flag.
// 	m_name = "";

// 	gGame->m_pManagerObject->Surface_SetManager(0);

// 	delete m_pLevelProperties;
// 	m_pLevelProperties = 0;
// }
// UNWRITTEN: unsigned char TGameMapManager::Queue_MapChange(const TString& _name, bool, bool, const TString& message, bool ignoreSequencer)
// {
//   TString name;
//   TMapSequencer* pSequencer;
//   TString base;
//   int indexNext;
//   TFileName fullPath;









































// }
// bool TGameMapManager::Queue_MainMenu() // NONMATCHING: needs TEInterface::pStaticParams in EGInterface.h
// {
// 	m_queueMainMenu = true;
// 	IStandard->base.pIF->pStaticParams->spawnIndex = -1;
// 	return true;
// }

// UNWRITTEN: void TGameMapManager::Frame_Finalize(TGame*)
// {
//   TMapSequencer* pSequencer;
//   TString shellname;
//   TArray dParam;
//   TArray dRemoveParam;
//   TString error;
//   int i;
//   int i;
//   TArray dParam;
//   TArray dRemoveParam;












































































// }
