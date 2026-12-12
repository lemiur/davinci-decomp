// Line table: Manager_Base.h, TGCoreInterface.h, StdDynArray.hpp
#include "GameMapManager.h"
#include "EGInterface.h"
#include "EngineMain.h"
#include "StdTimer.h"
#include "GameAPI.h"
#include "GameExec.h"
#include "StdMapSequencer.h"
#include "StdFileName.h"
#include "TGCoreInterface.h"
#include "EGlobalConsoleInterface.h"

static inline void Console_Save()
{
	IStandard->base.pIF->lpConsole->SavePreferences();
	IStandard->base.pIF->lpConsole->SaveVariables();
}
#include "StdFile.h"











































































































































































































































































































inline TPerformanceTracker::TPerformanceTracker()
{
	enabled = IStandard->base.pIF->pStaticParams->logFramerate;
	alreadyLogged = false;
	nFrameTime = 0;
	timeAboveTarget = 0.0f;
	timeUnderTarget = 0.0f;
	accumulateElapsed = 0.0f;
}




















void TPerformanceTracker::Frame(float elapsed)
{
	if (!enabled)
		return;

	accumulateElapsed += elapsed;
	if (nFrameTime < 256)
		dFrameTime[nFrameTime++] = elapsed;

	if (elapsed > 0.034f)
		timeUnderTarget += elapsed;
	else
		timeAboveTarget += elapsed;

	if (accumulateElapsed >= 0.2f)
	{
		accumulateElapsed -= 0.2f;

		float sum_elapsed = 0.0f;
		for (int i = 0; i < nFrameTime; ++i)
		{
			sum_elapsed += dFrameTime[i];
		}

		TNode node;




		node.m_charCount = 0;

		node.m_averageFPS = 0;
		if (sum_elapsed)
		{
			node.m_averageFPS = (unsigned short)(0.5f + nFrameTime / sum_elapsed);
		}


		for (int i = 0; i < TIMER_GROUP_COUNT; ++i)
		{

			node.m_timerTimes[i] = g_pGInterface->pTimer->dGroup[i].results.aveTime;
		}

		dNode.Add(node);

		nFrameTime = 0;
	}
}


void TPerformanceTracker::LogOutput()
{
	if (!enabled)
		return;

	if (alreadyLogged)
		return;

	if (!dNode.Length())
		return;

	alreadyLogged = true;

	TString displayName(IStandard->base.pIF->pStaticParams->levelName);


	TString fname("ps2_perf_%s.csv", *displayName);






	TFileWriteText file(fname);

	if (!file.Create())
		return;

	file.Write(TString("****"));
	file.Write(TString("%d,[Percent of CPU time spent at or above target frame rate]", (int)(100.0f * timeAboveTarget / (timeAboveTarget + timeUnderTarget))));
	file.Write(TString("****"));
	file.WriteExact("time,fps,charcount");


	for (unsigned int i = 0; i < TIMER_GROUP_COUNT; ++i)
	{
		file.WriteExact(",");
		file.WriteExact(g_pGInterface->pTimer->dGroup[i].desc);
	}
	file.WriteExact(",total\n");


	TString msg;
	float time = 0.034f;
	for (int i = 0; i < dNode.Length(); ++i)
	{
		msg.Set("%.3f,%d,%d", time, dNode[i].m_averageFPS, dNode[i].m_charCount);
		file.WriteExact(*msg);
		time += 0.034f;


		float sum = 0.0f;
		for (unsigned int j = 0; j < TIMER_GROUP_COUNT; ++j)
		{
			sum += dNode[i].m_timerTimes[j];
			msg.Set(",%.3f", dNode[i].m_timerTimes[j]);
			file.WriteExact(*msg);
		}
		msg.Set(",%.3f\n", sum);
		file.WriteExact(*msg);
	}
	file.Close();
}




TGameMapManager::TGameMapManager()
	: m_fJustLoadedMap(false)
{
	m_isValid = false;

	m_pLevelProperties = 0;

	m_queueMapChange = false;
	m_queueMainMenu = false;

	m_debugNextmap = false;

	m_outroPlayed = false;
	m_sameMap = false;
}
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
// void TGameMapManager::ManageMap_Free(TPCollisionSystem* pCollisionSystem) // NONMATCHING: needs IPickup::UncachePickups in IPickup.h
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
bool TGameMapManager::Queue_MapChange(const TString& _name, bool, bool, const TString& message, bool ignoreSequencer)
{
	m_loadMessage = message;

	TString name(_name);

	TMapSequencer* pSequencer = g_pGInterface->pMapSequencer;
	if (pSequencer && !ignoreSequencer)
	{
		TString base(m_name);
		base.Path_GetName();

		int indexNext = pSequencer->IndexNext(m_debugNextmap);
		if (indexNext == -1 || (IStandard->base.pIF->pStaticParams->toShellWhenDone && !IStandard->base.pIF->pStaticParams->nextmap))
			m_queueMainMenu = true;
		else
		{
			TMapSequencer::TEntry& entry = pSequencer->dEntry[indexNext];
			name = entry.mapName;
			IStandard->base.pIF->pStaticParams->spawnIndex = entry.spawnIndex;
			IStandard->base.pIF->pStaticParams->playerMesh = entry.meshIndex;
			m_debugNextmap = false;
		}
	}







	if (!name.Length() || m_queueMainMenu)
	{
		gGame->m_status.mapCompleted = false;
		return false;
	}

	TFileName fullPath;
	if (!TManager_Base::ConvertMapName(name, fullPath))
	{
		gGame->m_status.mapCompleted = false;
		return false;
	}

	m_queueMapChange = true;
	m_queueMapChangeName = name;

	return true;
}
bool TGameMapManager::Queue_MainMenu()
{
	m_queueMainMenu = true;
	IStandard->base.pIF->pStaticParams->spawnIndex = -1;
	return true;
}

void TGameMapManager::Frame_Finalize(TGame*)
{

















	if ((m_queueMainMenu || m_queueMapChange) && !m_outroPlayed)
	{

		TGCoreInterface::GetGCoreInterface()->PlayOutroMovie();
		m_outroPlayed = true;
	}

	if (m_queueMainMenu)
	{

		m_queueMainMenu = false;

		Console_Save();

		TMapSequencer* pSequencer = g_pGInterface->pMapSequencer;
		TString shellname;
		pSequencer->GetShellMapName(shellname);


		TArray<TString> dParam;
		TArray<TString> dRemoveParam;
		TGCoreInterface::GetGCoreInterface()->GetRelaunchParameters(dParam, dRemoveParam, shellname);




		g_pGInterface->pEngine->Sys_PlatformMapLoad(dParam, dRemoveParam);
		gGame->m_relaunch = true;
	}

	if (m_queueMapChange)
	{

		m_queueMapChange = false;
		TString error; // QUIRK: DWARF error at sp+0xb8, constructed at 0044b794 and destroyed unused at 0044b9f0.

		if (!IStandard->base.pIF->pStaticParams->sessionName.IsEmpty() && !IStandard->base.pIF->pStaticParams->nextmap && gGame->m_status.mapCompleted)
		{


			for (int i = 0; i < gGame->m_dManager.Length(); ++i) gGame->m_dManager[i]->Map_Completed();
		}

		for (int i = 0; i < gGame->m_dManager.Length(); ++i) gGame->m_dManager[i]->Map_Ended();

		if (m_queueMapChangeName.Length())
		{
			Console_Save();
			if (m_sameMap)
				IStandard->base.pIF->pStaticParams->resurrected++;
			else
				IStandard->base.pIF->pStaticParams->resurrected = 0;

			TArray<TString> dParam;
			TArray<TString> dRemoveParam;
			TGCoreInterface::GetGCoreInterface()->GetRelaunchParameters(dParam, dRemoveParam, m_queueMapChangeName);




			g_pGInterface->pEngine->Sys_PlatformMapLoad(dParam, dRemoveParam);


			m_queueMapChangeName = "";

			gGame->m_relaunch = true;
		}
	}
}
