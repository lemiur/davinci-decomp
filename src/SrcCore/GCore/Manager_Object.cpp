#include "Manager_Object.h"
#include "IObject.h"
#include "GOPhysics.h"
#include "GameExec.h"
#include "InstanceManager.h"
static const int FIRST_PERSISTENT_ID = 0x70000000;
static const unsigned int MANAGER_PHYSICS = 0x40;
static const unsigned char SPAWNCATEGORY_STATIC = 2;
#include "Standard.h"
static inline int L_GetLowestBitIndex(unsigned int flags, int start)
{
	if (!flags)
		return -1;
	unsigned int bit = 1 << start;
	int index = start;
	while (!(flags & bit))
	{
		bit <<= 1;
		index++;
	}
	return index;
}
#include "Manager_Time.h"
#include "RenderManager.h"
#include "stdMemory.h"
// flags: -inline noauto
// Sleep_InformRenderSectors calls Sleep_SectorWake twice out of line.



























































































void L_ListAdd(IObject* pObject, TDListFields* pObjectDList, TObjectLinkedList& fullList, bool addToTail)
{
	int offsetAddress = reinterpret_cast<char*>(pObjectDList) - reinterpret_cast<char*>(pObject);

	// Each object can belong to several lists. Use the same link in its neighbor.


	pObjectDList->inList = true;
	if (addToTail)
	{
		pObjectDList->pPrev = fullList.pTail;
		pObjectDList->pNext = 0;
		if (fullList.pTail)
		{

			reinterpret_cast<TDListFields*>(reinterpret_cast<char*>(fullList.pTail) + offsetAddress)->pNext = pObject;
		}
		fullList.pTail = pObject;
		if (!fullList.pHead)
			fullList.pHead = pObject;
	}
	else
	{
		pObjectDList->pNext = fullList.pHead;
		pObjectDList->pPrev = 0;
		if (fullList.pHead)
		{

			reinterpret_cast<TDListFields*>(reinterpret_cast<char*>(fullList.pHead) + offsetAddress)->pPrev = pObject;
		}
		fullList.pHead = pObject;
		if (!fullList.pTail)
			fullList.pTail = pObject;
	}
	++fullList.length;
	pObjectDList->listBack = addToTail;


}





























































// UNWRITTEN: TDebugRender::TDebugRender(const TString& name)
// {



















// }





// The manager destructor calls ClearAndDelete on its object list.
template void ClearAndDelete(TArray<IObject*>&);





// Stand in for the object manager constructor and destructor until both are recovered.
template class T_TriSortList<IObject>;



// TManager_Object::TManager_Object(TGameStatus* pStatus) // NONMATCHING: needs THash::SetDivisor in StdHash.h and remaining array members in Manager_Object.h
// 	: TManager_Base(pStatus)
// {

// 	m_pSurfaceManager = 0;
// 	m_pAllCallbackTimer = 0;
// 	m_timeIntoTick = 0.0f;
// 	m_tickCur = -1;
// 	m_ticking = false;

// 	m_lastCameraSector = -1;

// 	m_allinitCalled = false;



// 	MemSet(curInput, 0, sizeof(curInput));
// 	MemSet(validInput, 0, sizeof(validInput));

// 	hashedInstances.SetDivisor(2717);

// 	m_validPhysics = false;

// 	m_physicsSystem = 0;

// 	m_shuttingDown = false;

// 	m_renderFrame = 0;
// 	m_okayToDelete = false;


// 	m_pDefaultDebugRender = m_pDebugRender = new TDebugRender("Weapon");
// 	m_pDefaultDebugRender->pNext = 0;

// 	m_inInterpolateMode = true;

// 	m_timeSinceLastRender = 0.0f;
// 	m_pListBySector = 0;
// 	m_nSector = 0;
// 	MemSet(m_pListPrioritized_Tick, 0, sizeof(m_pListPrioritized_Tick));
// 	MemSet(m_pListPrioritized_FixedTick, 0, sizeof(m_pListPrioritized_FixedTick));

// 	MemSet(m_cachedTimer, 0, sizeof(m_cachedTimer));





































































// 	m_nextUniqueId = 0x40000000; m_nextSingularId = FIRST_PERSISTENT_ID; m_nextPersistentId = FIRST_PERSISTENT_ID + 0x1000;
// }
// TManager_Object::~TManager_Object() // NONMATCHING: needs TEInterface::pTexture in EEngine.h for TDebugRender cleanup
// {


// 	if (m_pListBySector)
// 		delete[] (m_pListBySector - 1);

// 	if (m_pCheckpoint)
// 		delete m_pCheckpoint;

// 	for (int i = dObject.dObject.Length() - 1; i >= 0; --i)
// 	{
// 		if (dObject.dObject[i]->m_ownership.parent)

// 			dObject.dObject.Remove(i);
// 	}

// 	for (int i = dObject.dObject.Length() - 1; i >= 0; --i)
// 	{
// 		if (dObject.dObject[i]->managerFlags & MANAGER_SINGLETON)
// 		{
// 			dObject.dObject[i]->CleanupSingleton();
// 			dObject.dObject.Remove(i);
// 		}
// 	}
// 	ClearAndDelete(dObject.dObject);



// 	while (m_pDebugRender)
// 	{
// 		TDebugRender* pTemp = m_pDebugRender->pNext;
// 		if (m_pDebugRender != m_pDefaultDebugRender)
// 			delete m_pDebugRender;
// 		m_pDebugRender = pTemp;
// 	}

// 	delete m_pDefaultDebugRender;
// }



























































































































































































































void TManager_Object::LogMemory() { }
void TManager_Object::ReportInitFail(IObject* pObject) // NONMATCHING: missing owner destruction row 651
{
	if (!pObject->m_reportInitializeFailureAsWarning)
		return;









	TString owner; // QUIRK: the warning is stripped but the owner description is still built.
	if (pObject->m_ownership.parent)
		owner.Append(TString(" [owned by class %s, id %d]", pObject->m_ownership.parent->GetScriptName(), pObject->m_ownership.parent->id));





}
void TManager_Object::SetSectorCount(int count)
{
	if (m_nSector)
	{
		delete[] (m_pListBySector - 1);
	}
	m_nSector = count;
	m_pListBySector = new TSectorList[count + 1];
	MemSet(m_pListBySector, 0, sizeof(TSectorList) * (count + 1));
	++m_pListBySector;
	m_dObjectRenderBoundToSectorSecondary = new TArray<IObject*>[m_nSector];

	MemSet(m_pListPrioritized_Tick, 0, sizeof(m_pListPrioritized_Tick));
	MemSet(m_pListPrioritized_FixedTick, 0, sizeof(m_pListPrioritized_FixedTick));

	m_dSleepInfoPerSector = new TSleepInfoPerSector[m_nSector];
	MemSet(m_dSleepInfoPerSector, 0, m_nSector * sizeof(TSleepInfoPerSector));
}
void TManager_Object::Push_Initializing(IObject* pObject)
{

	m_dInitStack.Add(pObject);
}

void TManager_Object::Pop_Initializing()
{
	m_dInitStack.Pop();
}


void TManager_Object::Startup(TStartupParameters&) { }






// UNWRITTEN: void TManager_Object::QueueAddObject(IObject* pObject)
// {
//   unsigned int flags;
//   int idx;











































// }

// UNWRITTEN: void TManager_Object::SortPrioritizedObjects()
// {
//   TCrashDataContext saveContext;
//   unsigned char save;
//   int i;
//   int iLast;
//   int left;
//   int right;
//   IObject* pTemp;
//   int i;
//   IObject* pObject;
//   TSectorList* pList;
//   short iSector;
//   unsigned char listBack;
//   TSectorList* pList;
//   TSectorList* pList;
















































































































































// }


// UNWRITTEN: unsigned char TManager_Object::Add_Persistent(IObject* pObject, bool deleteOnFail)
// {
//   unsigned char bInitSuccess;


























// }
bool TManager_Object::Add_Static(IObject* pObject)
{




	pObject->spawnCategory = SPAWNCATEGORY_STATIC;
	QueueAddObject(pObject);
	dUncheckedInstanceLinks.Add(pObject);
	return true;
}
// UNWRITTEN: unsigned char TManager_Object::Add_Dynamic(IObject* pObject, bool deleteOnFail, bool allowInitInLevel)
// {
//   TObjectInitting init;
//   int iInitting;
//   unsigned char bInitSuccess;
//   int i;
//   TLightDescriptor* pLight;











































































// }

// UNWRITTEN: unsigned char TManager_Object::Add_Owned(IObject* pMe, IObject* pOwner)
// {
//   TObjectInitting init;
//   int iInitting;
//   unsigned char bInitSuccess;
//   int i;
//   TLightDescriptor* pLight;




















































































































// }
// UNWRITTEN: void TManager_Object::AddToDirtySectorList(IObject* pObject)
// {
//   int i;













// }
void TManager_Object::Sleep_SectorSleep(TSectorList& list)
{
	for (IObject* pScan = list.awake.pHead; pScan; pScan = pScan->m_lInSector.pNext)
	{
		if (pScan->m_sleepData.asleep)
			continue;

		if (pScan->m_sleepData.neverSleep)
			continue;

		if (pScan->managerFlags & MANAGER_SINGLETON)
			continue;

		if (pScan->Sleep_AttemptToSleep())
		{
			pScan->Event_Sleep();
			pScan->m_sleepData.asleep = true;
			AddToDirtySectorList(pScan);
		}
	}
}
void TManager_Object::Sleep_SectorWake(TSectorList& list)
{
	for (IObject* pScan = list.asleep.pTail; pScan; pScan = pScan->m_lInSector.pPrev)
	{
		if (pScan->m_sleepData.asleep)
		{
			pScan->Event_Wake();
			pScan->m_sleepData.asleep = false;
			AddToDirtySectorList(pScan);
		}
	}
}
void TManager_Object::SetSectorOfCamera(int index)
{
	if (index != m_lastCameraSector)
	{

		if (m_lastCameraSector != -1)
		{
			for (int i = 0; i < m_dObjectRenderBoundToSectorSecondary[m_lastCameraSector].Length(); ++i)
				AddToDirtySectorList(m_dObjectRenderBoundToSectorSecondary[m_lastCameraSector][i]);
		}
		if (index != -1)
		{
			for (int i = 0; i < m_dObjectRenderBoundToSectorSecondary[index].Length(); ++i)
				AddToDirtySectorList(m_dObjectRenderBoundToSectorSecondary[index][i]);
		}
		m_lastCameraSector = index;
	}
}
void TManager_Object::Sleep_InformRenderSectors(TArray<TSectorStatus*>& dList)
{



	Sleep_SectorWake(m_pListBySector[-1]);
	for (int i = 0; i < dList.Length(); ++i)
	{
		int iSector = dList[i]->iRenderSector;
		m_dSleepInfoPerSector[iSector].m_timeSincePinged = 0;


		Sleep_SectorWake(m_pListBySector[iSector]);
		m_dSleepInfoPerSector[iSector].m_hasBeenSleeped = false;

	}




































}

































































TCallbackTimer* TManager_Object::CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat)
{
	TCallbackTimer* pScan = gGame->m_pManagerObject->m_pAllCallbackTimer;
	while (pScan)
	{
		if (pScan->pObject == pObject && pScan->handle == handle)
		{
			float timeRemaining = 0.001f * milisecondDelay;
			pScan->recur = continuallyRepeat;

			if (handle != -1 || timeRemaining <= pScan->remainingDelay)


				pScan->remainingDelay = pScan->spacing = timeRemaining;
			return pScan;
		}
		pScan = pScan->pNext;
	}
	pScan = new TCallbackTimer;
	pScan->pObject = pObject;
	pScan->pNext = gGame->m_pManagerObject->m_pAllCallbackTimer;
	gGame->m_pManagerObject->m_pAllCallbackTimer = pScan;

	pScan->handle = handle;
	pScan->recur = continuallyRepeat;
	pScan->spacing = pScan->remainingDelay = 0.001f * milisecondDelay;
	return pScan;
}
void TManager_Object::CreateDeathTimer(IObject* pObject, int milisecondDelay, const TGDamage& damage)
{
	TCallbackTimer* pDst = CreateObjectTimer(pObject, -1, milisecondDelay, false);
	pDst->damage = damage;
}






























































// UNWRITTEN: unsigned char TManager_Object::FinalizeDelete(IObject* pObject)
// {
//   IObject* pScan;
//   IObject* pSibling;
//   TCallbackTimer* pScan;
//   TCallbackTimer* pPrev;
//   int i;
//   unsigned int flags;
//   int idx;
//   TSectorList* pList;





































































































// }

bool TManager_Object::SetTickOrder(IObject* pFirst, IObject* pSecond)
{
	TTickOrderSwap swap;
	swap.m_first = pFirst;
	swap.m_second = pSecond;
	m_orderSwaps.Add(swap);
	return true;
}

// UNWRITTEN: void TManager_Object::UpdateTickOrder()
// {
//   int i;
//   IObject* pFirst;
//   IObject* pSecond;

































// }

// UNWRITTEN: unsigned char TManager_Object::Delete(IObject* pObject)
// {







































// }



























































































// UNWRITTEN: void TManager_Object::ClearDeletableInstances()
// {
//   char buffer[256];
//   TCrashDataContext save;
//   int n;
//   IObject* pObject;
//   IObject* pParent;
//   IObject* pLast;
//   IObject* pScan;
//   int n;
//   char buffer[256];
//   TCrashDataContext save;

















































// }

// UNWRITTEN: void TManager_Object::AdditionalGameObjectTick(float deltaTime)
// {
//   TArray& dObject;
//   float time;
//   TGTickParams tickParams;
//   int i;
//   IObject* pObject;
//   int nSlots;
//   int i;
//   TGTickParams tickParams;
//   int j;
//   IObject* pObject;














































// }

TArray<IObject*>& TManager_Object::QueryGroup(unsigned int managerFlag)
{
	return dGroupByManagerFlag[L_GetLowestBitIndex(managerFlag, 0)].dObject;
}
// UNWRITTEN: void TManager_Object::FixupInstancePointers()
// {
//   int i;
//   int i;
//   IObject* pObject;
//   int iSector;

























// }













































































void TManager_Object::RenderWatches(unsigned int mode) { }


















void TManager_Object::RenderEntities() { }































float TManager_Object::QueryTimeToTickSynch() const
{
	return TTickTime::m_tickTime - m_timeIntoTick;
}

// UNWRITTEN: void TManager_Object::TickApply(float elapsed)
// {
//   int i;
//   float secondsPerTick;
//   TGTickParams params;
//   float workingElapse;
//   float toNextTick;
//   unsigned char lastFixedTick;





















































































// }
// UNWRITTEN: void TManager_Object::Frame_Tick(float elapsed)
// {
//   unsigned char bLogTimers;
//   unsigned int nMark;
//   float incomingElapsed;
//   float fMaxUpdateTime;
//   int count;








































// }
// UNWRITTEN: void TManager_Object::QueryAllLights(TArray<TLightDescriptor*>& dOutput)
// {
//   TArray& dList;
//   int i;
//   int j;
//   TLightDescriptor* pLight;












// }

// UNWRITTEN: void TManager_Object::CallAllTick(TObjectLinkedList* dListPrioritized, float elapsed, bool fixedTick, bool lastFixedTick, float interpolateElapsed)
// {
//   TGTickParams tickParams;
//   unsigned char consoleActive;
//   unsigned int whichManagerFlag;
//   int i;
//   int* pTickCrashId;
//   IObject* pInstance;




































































































































// }

void TManager_Object::CallAllElapse(float t, bool lastElapseInFrame)
{


	gGame->m_pManagerTime->Advance_GameElapsed(t);




	m_ticking = true;

	TGInterpolateParams interpParams;
	interpParams.elapsed = t;
	interpParams.lastElapseInFrame = lastElapseInFrame;

	for (int i = 0; i < 6; ++i)
	{
		IObject* pInstance = m_pListPrioritized_FixedTick[i].pHead;
		while (pInstance)
		{



			if (!pInstance->m_tickDisabled)
			{

				pInstance->Interpolate(interpParams);
			}
			pInstance = pInstance->m_lPrioritized_FixedTick.pNext;
		}
	}

	m_ticking = false;


}

// UNWRITTEN: void TManager_Object::ProcessObjectTimers(float elapsed)
// {
//   TCallbackTimer* pPrev;
//   TCallbackTimer* pCur;
//   TEventParams_Timer params;
//   TCallbackTimer* pDelete;
//   int i;




































// }















IObject* TManager_Object::ObjectById(int id)
{
	if (!id)
		return 0;






	IObject* pObject = hashedInstances.Find(id);
	if (pObject)
	{

		return pObject->Disabled() ? 0 : pObject;
	}


	for (int i = 0; i < m_dAddingObject.Length(); ++i)
		if (id == m_dAddingObject[i]->id)
			return m_dAddingObject[i];

	for (int i = 0; i < m_dInitting.Length(); ++i)
		if (id == m_dInitting[i].id)
			return m_dInitting[i].pObject;

	for (int i = 0; i < m_dAddable.Length(); ++i)
		if (id == m_dAddable[i]->id)
			return m_dAddable[i];

	return 0;
}




bool TManager_Object::IsObjectPersistent(IObject* pObject)
{
	return pObject && pObject->id >= FIRST_PERSISTENT_ID;
}
// UNWRITTEN: void TManager_Object::Physics_GlobalEnable(bool valid, TPCollisionSystem* pSystem)
// {













// }
void TManager_Object::Physics_InitObject(IObject* pObject)
{
	if (!m_validPhysics)
		return;

	if (!(pObject->managerFlags & MANAGER_PHYSICS))
		return;

	if (pObject->Disabled())
		return;

	if (!pObject->m_pPhysics)
		return;

	if (pObject->m_bDelayedInit)
		return;

	pObject->m_pPhysics->SystemEnable(m_physicsSystem);
}





















// UNWRITTEN: void ForEachTexture(const TResourceDesc& desc, void* pAppData)
// {
//   TTempCallbackData* pData;
//   void* texture;
//   int i;










// }

// UNWRITTEN: void TManager_Object::Surface_SetManager(TSurfaceManager* pSurfaceManager)
// {
//   TTempCallbackData data;


















// }
// TTextureProperties* TManager_Object::Surface_GetMini(TSurfaceMini& dst, int id) // NONMATCHING: needs EGlobalSurface.h and EGlobalTextureProperties.h
// {
// 	MemSet(&dst, 0, sizeof(dst));
// 	dst.textureIndex = -1;
// 	if (!m_pSurfaceManager)
// 		return 0;

// 	if (id < 0 || id >= m_pSurfaceManager->nSurface)
// 		return 0;

// 	dst = m_pSurfaceManager->dSurface[id];

// 	if (dst.textureIndex == -1 || !m_pSurfaceManager->dTextureTable)
// 		return 0;


// 	TTextureProperties* pTexProps = &m_pSurfaceManager->dTextureTable[dst.textureIndex].properties;


// 	if (dst.textureMaterialOverride != -1)
// 	{
// 		m_pSurfaceManager->dTextureTypeOverride[dst.textureIndex] = *pTexProps;
// 		m_pSurfaceManager->dTextureTypeOverride[dst.textureIndex].nMaterial = (TTextureMaterialType)dst.textureMaterialOverride;
// 		pTexProps = &m_pSurfaceManager->dTextureTypeOverride[dst.textureIndex];
// 	}

// 	return pTexProps;
// }
// UNWRITTEN: void TManager_Object::UpdateInstanceManagerFlags(IObject* instance)
// {
//   unsigned int managerFlags;
//   unsigned int currentFlags;
//   int i;
//   unsigned int considerFlags;
//   unsigned int curFlag;
//   T_TriSortList& groupByFlag;
//   T_TriSortList& groupByFlag;












































































// }
