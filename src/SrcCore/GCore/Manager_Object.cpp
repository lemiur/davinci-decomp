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
// flags: -inline auto,deferred,level=8,bottomup
// QueueAddObject inlines the later Physics_InitObject, while the sector wake calls stay out of line.
#include "GO.h"
#include "TPCollisionSystem.h"
static const unsigned int MANAGER_LIGHT = 0x10;
class TEventParams_Timer
{
public:
	int handle;
	int requestedDelay;
	int actualDelay;
};
#include "ISectorInfo.h"
inline void TManager_Object::Physics_EnableObjects(bool enable, TPCollisionSystem* pSystem)
{
	TArray<IObject*>& list = dGroupByManagerFlag[L_GetLowestBitIndex(MANAGER_PHYSICS, 0)].dObject;
	for (int i = 0; i < list.Length(); ++i)
	{
		if (enable)
			Physics_InitObject(list[i]);
		else
			Physics_TermObject(list[i]);
	}
	if (!enable)
		pSystem->RemoveAll();
}
static const unsigned char SPAWNCATEGORY_PERSISTENT = 1;
static const unsigned char SPAWNCATEGORY_DYNAMIC = 3;
static const unsigned int MANAGER_RENDER = 1;
#include "StdAssert.h"
template <class T> inline bool T_TriSortList<T>::Contains(T* pObject) const
{
	int i;
	switch (pObject->spawnCategory)
	{
	case SPAWNCATEGORY_PERSISTENT:
		for (i = 0; i < nStatic; ++i)
		{
			if (dObject[i] == pObject)
				return true;
			if (dObject[i]->spawnCategory != SPAWNCATEGORY_PERSISTENT)
				return false;
		}
		return false;
	case SPAWNCATEGORY_STATIC:
		for (i = nStatic - 1; i >= 0; --i)
			if (dObject[i] == pObject)
				return true;
		return false;
	case SPAWNCATEGORY_DYNAMIC:
		for (i = nStatic; i < dObject.Length(); ++i)
			if (dObject[i] == pObject)
				return true;
		return false;
	case 0:
		return false;
	}
	return false;
}

template <class T> inline void T_TriSortList<T>::Add(T* pObject)
{
	switch (pObject->spawnCategory)
	{
	case SPAWNCATEGORY_PERSISTENT:
		dObject.InsertAtIndex(0, pObject);
		++nStatic;
		break;
	case SPAWNCATEGORY_STATIC:
		dObject.InsertAtIndex(nStatic++, pObject);
		break;
	case SPAWNCATEGORY_DYNAMIC:
		dObject.Add(pObject);
		break;
	}
}

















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
#include "EGInterface.h"
#include "GameAPIScene.h"
#include "EGlobalInterfaceTexture.h"
#include "Manager_Light.h"
#include "ILevelProperties.h"
static const TRACKING_STAGE TRACK_BEFORE_INIT = TRACKING_STAGE(1);
static const TRACKING_STAGE TRACK_AFTER_INIT = TRACKING_STAGE(3);
static const TRACKING_STAGE TRACK_ABORTED = TRACKING_STAGE(4);
#include "StdGlobalParams.h"
#include "StdFuncProfiler.h"
inline void L_ListRemove(IObject* pObject, TDListFields* pObjectDList, TObjectLinkedList& fullList)
{
	int offsetAddress = reinterpret_cast<char*>(pObjectDList) - reinterpret_cast<char*>(pObject);
	pObjectDList->inList = false;
	if (pObjectDList->pPrev)
		reinterpret_cast<TDListFields*>(reinterpret_cast<char*>(pObjectDList->pPrev) + offsetAddress)->pNext = pObjectDList->pNext;
	else
		fullList.pHead = pObjectDList->pNext;
	if (pObjectDList->pNext)
		reinterpret_cast<TDListFields*>(reinterpret_cast<char*>(pObjectDList->pNext) + offsetAddress)->pPrev = pObjectDList->pPrev;
	else
		fullList.pTail = pObjectDList->pPrev;
	pObjectDList->pPrev = 0;
	pObjectDList->pNext = 0;
	pObjectDList->listBack = false;
	pObjectDList->inList = false; // QUIRK: removal clears membership again when resetting the links.
	--fullList.length;
}




template <class T> inline void T_TriSortList<T>::RemoveItem(T* pObject)
{
	switch (pObject->spawnCategory)
	{
	case SPAWNCATEGORY_PERSISTENT:
	case SPAWNCATEGORY_STATIC:
		for (int i = 0; i < nStatic; ++i)
		{
			if (dObject[i] == pObject)
			{
				--nStatic;
				dObject.Remove(i);
				return;
			}
		}
		break;
	case SPAWNCATEGORY_DYNAMIC:
		for (int i = nStatic; i < dObject.Length(); ++i)
		{
			if (dObject[i] == pObject)
			{
				dObject.Remove(i);
				return;
			}
		}
		break;
	}
}

TDebugRender::TDebugRender(const TString& name) // NONMATCHING: debug renderer construction differs
{
	this->name = name;

	pNext = 0;

	valid = false;


	fullPath.SetFile(TString("CommonAssets\\ToolImages\\%s", *name));

	if (!IStandard->base.pIF->pRes->QueryReadingPackFile())
		handle = g_pGInterface->pTexture->Cache(fullPath, &width, &height, true, true, true);

	if (!handle) // QUIRK: the pack-file path reads handle without initializing it.
		return;

	valid = true;
	worldWidth = 0.2f * width;
	worldHeight = 0.2f * height;
	worldRadius = MSqrt(worldWidth * worldWidth + worldHeight * worldHeight);
}





// The manager destructor calls ClearAndDelete on its object list.
template void ClearAndDelete(TArray<IObject*>&);










TManager_Object::TManager_Object(TGameStatus* pStatus)

	: TManager_Base(pStatus), m_pCheckpoint(0)
{
	m_pSurfaceManager = 0;
	m_pAllCallbackTimer = 0;
	m_timeIntoTick = 0.0f;
	m_tickCur = -1;
	m_ticking = false;

	m_lastCameraSector = -1;

	m_allinitCalled = false;



	MemSet(curInput, 0, sizeof(curInput));
	MemSet(validInput, 0, sizeof(validInput));

	hashedInstances.SetDivisor(2717);

	m_validPhysics = false;

	m_physicsSystem = 0;

	m_shuttingDown = false;

	m_renderFrame = 0;

	m_okayToDelete = false;

	m_pDefaultDebugRender = m_pDebugRender = new TDebugRender("Weapon");
	m_pDefaultDebugRender->pNext = 0;

	m_inInterpolateMode = true;

	m_timeSinceLastRender = 0.0f;
	m_pListBySector = 0;
	m_nSector = 0;
	MemSet(m_pListPrioritized_Tick, 0, sizeof(m_pListPrioritized_Tick));
	MemSet(m_pListPrioritized_FixedTick, 0, sizeof(m_pListPrioritized_FixedTick));

	MemSet(m_cachedTimer, 0, sizeof(m_cachedTimer));





































































	m_nextUniqueId = 0x40000000; m_nextSingularId = FIRST_PERSISTENT_ID; m_nextPersistentId = FIRST_PERSISTENT_ID + 0x1000;
}
TManager_Object::~TManager_Object() // NONMATCHING: manager teardown and array destruction differ
{


	if (m_pListBySector)
		delete[] (m_pListBySector - 1);

	if (m_pCheckpoint)
		delete m_pCheckpoint;

	for (int i = dObject.dObject.Length() - 1; i >= 0; --i)
	{
		if (dObject.dObject[i]->m_ownership.parent)

			dObject.dObject.Remove(i);
	}

	for (int i = dObject.dObject.Length() - 1; i >= 0; --i)
	{
		if (dObject.dObject[i]->managerFlags & MANAGER_SINGLETON)
		{
			dObject.dObject[i]->CleanupSingleton();
			dObject.dObject.Remove(i);
		}
	}
	ClearAndDelete(dObject.dObject);



	while (m_pDebugRender)
	{
		TDebugRender* pTemp = m_pDebugRender->pNext;
		if (m_pDebugRender != m_pDefaultDebugRender)
			delete m_pDebugRender;
		m_pDebugRender = pTemp;
	}

	delete m_pDefaultDebugRender;
}


















































inline void TManager_Object::Physics_TermObject(IObject* pObject)
{
	if (pObject->m_pPhysics)
	{
		pObject->m_pPhysics->SystemEnable(0);
		delete pObject->m_pPhysics;
		pObject->m_pPhysics = 0;
	}
}
































































































































































void TManager_Object::LogMemory() { }
void TManager_Object::ReportInitFail(IObject* pObject) // NONMATCHING: owner destruction is missing its row at line 651
{
	if (pObject->m_reportInitializeFailureAsWarning)
	{









		TString owner; // QUIRK: the warning is stripped but the owner description is still built.
		if (pObject->m_ownership.parent)
			owner.Append(TString(" [owned by class %s, id %d]", pObject->m_ownership.parent->GetScriptName(), pObject->m_ownership.parent->id));


		Warning(WARNING_LevelDesign, TString("[*** INITFAIL ***] (%s, %d)%s", pObject->GetScriptName(), pObject->id, *owner));

	}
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






void TManager_Object::QueueAddObject(IObject* pObject)
{
	AddToDirtySectorList(pObject);


	if (dObject.Contains(pObject))
		return;

	Physics_InitObject(pObject);

	if (m_ticking)
	{

		m_dAddable.Add(pObject);
		return;
	}

	pObject->m_disabled = false;

	m_dDirtySector.Add(pObject);
	dObject.Add(pObject);

	pObject->GetScriptDef()->Object_Add(pObject);






	unsigned int flags = pObject->managerFlags;
	int idx = 0;
	while (flags)
	{
		idx = L_GetLowestBitIndex(flags, idx);
		flags &= ~(1u << idx);

		dGroupByManagerFlag[idx].Add(pObject);
		++idx;
	}
	pObject->managerFlags_Registered = pObject->managerFlags;

	if (pObject->managerFlags_Registered & MANAGER_RENDER)
		TRenderManager::Get()->AddObject(pObject);


	hashedInstances.Insert(pObject->id, pObject);
	pObject->m_registeredWithObjectManager = true;
}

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



















































































































































bool TManager_Object::Add_Persistent(IObject* pObject, bool deleteOnFail) // NONMATCHING: persistent insertion and init failure path differ
{
	if (pObject->id == -1)
		pObject->id = m_nextPersistentId++;
	m_dAddingObject.Add(pObject);
	pObject->spawnCategory = SPAWNCATEGORY_PERSISTENT;
	pObject->UpdateObjectLinks();


	g_pGInterface->pRes->TrackObject(pObject->GetScriptName(), pObject->id, pObject->m_instanceName, TRACK_BEFORE_INIT);
	Push_Initializing(pObject);

	bool bInitSuccess = pObject->InitRequest();

	Pop_Initializing();
	g_pGInterface->pRes->TrackObject(pObject->GetScriptName(), pObject->id, pObject->m_instanceName,
		bInitSuccess && !pObject->m_bDelayedInit ? TRACK_AFTER_INIT : TRACK_ABORTED);
	m_dAddingObject.RemoveItem(pObject);
	if (!bInitSuccess)
	{
		ReportInitFail(pObject);

		if (deleteOnFail)
			delete pObject;
		return false;
	}

	QueueAddObject(pObject);
	return true;
}
bool TManager_Object::Add_Static(IObject* pObject)
{




	pObject->spawnCategory = SPAWNCATEGORY_STATIC;
	QueueAddObject(pObject);
	dUncheckedInstanceLinks.Add(pObject);
	return true;
}
bool TManager_Object::Add_Dynamic(IObject* pObject, bool deleteOnFail, bool allowInitInLevel) // NONMATCHING: dynamic insertion is two instructions short
{
	if (pObject->id == -1)
		pObject->id = m_nextUniqueId++;

	m_dAddingObject.Add(pObject);

	pObject->spawnCategory = SPAWNCATEGORY_DYNAMIC;
	pObject->m_fuckingSpawned = true;
	pObject->UpdateObjectLinks();
	if (m_dInitStack.Length())
	{
		pObject->m_pClassSpawnedBy = m_dInitStack[m_dInitStack.Length() - 1]->GetScriptName();
		pObject->m_objectSpawnedBy = m_dInitStack[m_dInitStack.Length() - 1]->GetID();
	}

	TObjectInitting init;
	init.id = pObject->id;
	init.pObject = pObject;
	int iInitting = m_dInitting.Add(init);
	StrICmp(pObject->GetScriptName(), "IFXGroup"); // QUIRK: the comparison survives without a branch on its result.





	g_pGInterface->pRes->TrackObject(pObject->GetScriptName(), pObject->id, pObject->m_instanceName, TRACK_BEFORE_INIT);
	Push_Initializing(pObject);

	bool bInitSuccess = pObject->InitRequest();

	Pop_Initializing();
	g_pGInterface->pRes->TrackObject(pObject->GetScriptName(), pObject->id, pObject->m_instanceName,
		bInitSuccess && !pObject->m_bDelayedInit ? TRACK_AFTER_INIT : TRACK_ABORTED);
	if (!bInitSuccess)
	{
		m_dInitting.Remove(iInitting);

		ReportInitFail(pObject);
		m_dAddingObject.RemoveItem(pObject);
		if (deleteOnFail)
			delete pObject;
		return false;
	}


	if (m_allinitCalled && allowInitInLevel)
	{


		pObject->InitInLevel();
	}



	if ((pObject->managerFlags & MANAGER_LIGHT) && !pObject->Ghosted())
	{
		if (pObject->GetLight(m_dTempLight))
		{
			for (int i = 0; i < m_dTempLight.Length(); ++i)
			{
				TLightDescriptor* pLight = TGOLight::Light_Get(m_dTempLight[i]);
				if (pLight)
					gGame->m_pManagerLight->AddLight(pLight);
			}
			m_dTempLight.Clear();
		}
	}



	m_dInitting.Remove(iInitting);

	m_dAddingObject.RemoveItem(pObject);

	QueueAddObject(pObject);





	return true;
}

bool TManager_Object::Add_Owned(IObject* pMe, IObject* pOwner) // NONMATCHING: owner setup and tracking registers differ
{

	if (pMe->id == -1)
	{
		switch (pOwner->spawnCategory)
		{
		case SPAWNCATEGORY_PERSISTENT:
			pMe->id = m_nextPersistentId++;
			break;

		case SPAWNCATEGORY_STATIC:
		case SPAWNCATEGORY_DYNAMIC:
			pMe->id = m_nextUniqueId++;
			break;
		}
	}



	pMe->spawnCategory = pOwner->spawnCategory;
	pMe->m_pClassSpawnedBy = pOwner->GetScriptName();
	pMe->m_objectSpawnedBy = pOwner->GetID();
	pMe->m_fuckingSpawned = true;

	m_dAddingObject.Add(pMe);

	TObjectInitting init;
	init.id = pMe->id;
	init.pObject = pMe;
	int iInitting = m_dInitting.Add(init);


	g_pGInterface->pRes->TrackObject(pMe->GetScriptName(), pMe->id, pMe->m_instanceName, TRACK_BEFORE_INIT);
	Push_Initializing(pMe);

	bool bInitSuccess = pMe->InitRequest();

	Pop_Initializing();
	g_pGInterface->pRes->TrackObject(pMe->GetScriptName(), pMe->id, pMe->m_instanceName,
		bInitSuccess && !pMe->m_bDelayedInit ? TRACK_AFTER_INIT : TRACK_ABORTED);
	if (!bInitSuccess)
	{
		m_dInitting.Remove(iInitting);

		ReportInitFail(pMe);
		m_dAddingObject.RemoveItem(pMe);
		return false;
	}



	if (m_tickCur >= 0)
		pMe->InitInLevel();


	m_dInitting.Remove(iInitting);




	if ((pMe->managerFlags & MANAGER_LIGHT) && !pMe->Ghosted())
	{





		if (pMe->GetLight(m_dTempLight))
		{
			for (int i = 0; i < m_dTempLight.Length(); ++i)
			{
				TLightDescriptor* pLight = TGOLight::Light_Get(m_dTempLight[i]);
				if (pLight)
					gGame->m_pManagerLight->AddLight(pLight);
			}
			m_dTempLight.Clear();
		}
	}





	m_dAddingObject.RemoveItem(pMe);

	if (!pMe->m_ownership.parent)
	{




		pMe->UpdateObjectLinks();




		switch (pOwner->spawnCategory)
		{
		case SPAWNCATEGORY_PERSISTENT:
			if (pMe->id == -1)
				pMe->id = m_nextPersistentId++;
			break;
		case SPAWNCATEGORY_DYNAMIC:
		case SPAWNCATEGORY_STATIC:
			if (pMe->id == -1)
				pMe->id = m_nextUniqueId++;
			break;
		}





		pMe->m_ownership.parent = pOwner;


		pMe->m_ownership.sibling = pOwner->m_ownership.child;
		pOwner->m_ownership.child = pMe;
	}

	QueueAddObject(pMe);
	return true;
}
void TManager_Object::AddToDirtySectorList(IObject* pObject)
{
	if (!m_dDirtySector.Contains(pObject))
	{
		if (!pObject->m_registeredWithObjectManager)
			return;

		if (pObject->m_bindSector)
		{
			m_dDirtySector.InsertAtIndex(0, pObject);
			for (int i = 0; i < pObject->m_bindSector->dChild.Length(); ++i)
				AddToDirtySectorList(pObject->m_bindSector->dChild[i]);
		}
		else
			m_dDirtySector.Add(pObject);
	}
}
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






























































bool TManager_Object::FinalizeDelete(IObject* pObject)
{
	int dirtyIdx = m_dDirtySector.Idx(pObject);
	if (dirtyIdx >= 0)
		m_dDirtySector.Remove(dirtyIdx);

	Physics_TermObject(pObject);


	if (pObject->m_ownership.child)
	{
		IObject* pScan = pObject->m_ownership.child;
		while (pScan)
		{
			IObject* pSibling = pScan->m_ownership.sibling;
			Delete(pScan);
			pScan = pSibling;
		}
	}

	{
		TCallbackTimer* pScan = m_pAllCallbackTimer;
		TCallbackTimer* pPrev = 0;
		while (pScan)
		{
			if (pScan->pObject == pObject)
			{
				TCallbackTimer* pNext = pScan->pNext;
				if (pPrev)
					pPrev->pNext = pNext;
				else
					m_pAllCallbackTimer = pNext;

				delete pScan;
				pScan = pNext;
			}
			else
			{
				pPrev = pScan;
				pScan = pScan->pNext;
			}
		}
	}

	if (pObject->managerFlags_Registered & MANAGER_RENDER)
		TRenderManager::Get()->RemoveObject(pObject);

	pObject->Object_Remove();

	if (pObject->managerFlags & MANAGER_LIGHT)
	{
		if (pObject->GetLight(m_dTempLight))
		{
			for (int i = 0; i < m_dTempLight.Length(); ++i)
			{
				TGOLight::Light_Free(m_dTempLight[i]);
			}
			m_dTempLight.Clear();
		}
	}


	unsigned int flags = pObject->managerFlags_Registered;
	int idx = 0;
	while (flags)
	{
		idx = L_GetLowestBitIndex(flags, idx);
		flags &= ~(1u << idx);

		dGroupByManagerFlag[idx].RemoveItem(pObject);
		++idx;
	}


	if (pObject->spawnCategory != SPAWNCATEGORY_DYNAMIC && !pObject->m_canDeleteIfStatic)
	{
		AddToDirtySectorList(pObject);
		pObject->SetDisabled(2);
		pObject->m_renderEnabled = false;
		return true;
	}

	if (pObject->m_lInSector.inList)
	{
		TSectorList* pList = &m_pListBySector[pObject->m_sleepData.inSector];
		L_ListRemove(pObject, &pObject->m_lInSector, pObject->m_lInSector.listBack ? pList->asleep : pList->awake);
	}

	if (pObject->m_lPrioritized_Tick.inList)
		L_ListRemove(pObject, &pObject->m_lPrioritized_Tick, m_pListPrioritized_Tick[pObject->managerSortOrder]);
	if (pObject->m_lPrioritized_FixedTick.inList)
		L_ListRemove(pObject, &pObject->m_lPrioritized_FixedTick, m_pListPrioritized_FixedTick[pObject->managerSortOrder]);

	pObject->managerFlags_Registered = 0;

	dObject.RemoveItem(pObject);

	hashedInstances.Remove(pObject->id);
	pObject->m_registeredWithObjectManager = false;


	if (!pObject->m_ownership.parent || pObject->m_canDeleteIfStatic)
	{
		if (pObject->Disabled() != 3)
		{

			m_dDeletablePtr.Add(pObject);
		}
	}

	return true;
}

bool TManager_Object::SetTickOrder(IObject* pFirst, IObject* pSecond)
{
	TTickOrderSwap swap;
	swap.m_first = pFirst;
	swap.m_second = pSecond;
	m_orderSwaps.Add(swap);
	return true;
}

void TManager_Object::UpdateTickOrder()
{
	for (int i = m_orderSwaps.Length() - 1; i >= 0; --i)
	{
		IObject* pFirst = m_orderSwaps[i].m_first;
		IObject* pSecond = m_orderSwaps[i].m_second;
		m_orderSwaps.Remove(i);

		if (pFirst->m_lPrioritized_Tick.inList && !pFirst->m_lPrioritized_Tick.listBack)
		{
			if (pSecond->m_lPrioritized_Tick.inList && !pFirst->m_lPrioritized_Tick.listBack) // QUIRK: Both tests use the first object's listBack.
			{
				if (pFirst->m_lPrioritized_Tick.pNext != pSecond)
				{

					L_ListRemove(pFirst, &pFirst->m_lPrioritized_Tick, m_pListPrioritized_Tick[pFirst->managerSortOrder]);
					L_ListRemove(pSecond, &pSecond->m_lPrioritized_Tick, m_pListPrioritized_Tick[pSecond->managerSortOrder]);
					L_ListAdd(pSecond, &pSecond->m_lPrioritized_Tick, m_pListPrioritized_Tick[pSecond->managerSortOrder], false);
					L_ListAdd(pFirst, &pFirst->m_lPrioritized_Tick, m_pListPrioritized_Tick[pFirst->managerSortOrder], false);
				}
			}
		}

		if (pFirst->m_lPrioritized_FixedTick.inList && !pFirst->m_lPrioritized_FixedTick.listBack)
		{
			if (pSecond->m_lPrioritized_FixedTick.inList && !pFirst->m_lPrioritized_FixedTick.listBack) // QUIRK: Both tests use the first object's listBack.
			{
				if (pFirst->m_lPrioritized_FixedTick.pNext != pSecond)
				{

					L_ListRemove(pFirst, &pFirst->m_lPrioritized_FixedTick, m_pListPrioritized_FixedTick[pFirst->managerSortOrder]);
					L_ListRemove(pSecond, &pSecond->m_lPrioritized_FixedTick, m_pListPrioritized_FixedTick[pSecond->managerSortOrder]);
					L_ListAdd(pSecond, &pSecond->m_lPrioritized_FixedTick, m_pListPrioritized_FixedTick[pSecond->managerSortOrder], false);
					L_ListAdd(pFirst, &pFirst->m_lPrioritized_FixedTick, m_pListPrioritized_FixedTick[pFirst->managerSortOrder], false);
				}
			}
		}
	}
}

bool TManager_Object::Delete(IObject* pObject)
{
	pObject->SetWaitingForDeletion();
	pObject->m_renderEnabled = false;

	if (m_okayToDelete)
	{
		if (dObject.Contains(pObject))
			return FinalizeDelete(pObject);
		return false;
	}
	else
	{

		if (pObject->m_pPhysics)
		{
			pObject->m_pPhysics->m_pRep->m_reject = true;
		}


		if (m_dDeletable.Contains(pObject))
		{

			return false;
		}
		else if (dObject.Contains(pObject))
		{
			m_dDeletable.Add(pObject);
			hashedInstances.Remove(pObject->id);


			return true;
		}
		else if (m_dAddable.Contains(pObject))
		{
			m_dAddable.RemoveItem(pObject);
			return FinalizeDelete(pObject);
		}
	}
	return false;

}





































































// The engine's inline SetCrashInfo updates both the live and saved contexts.
static inline void L_SetCrashInfo(TCrashArea area, const char* data, int id)
{
	TEInterface* pIF = IStandard->base.pIF;
	pIF->context.m_crashArea = area;
	pIF->context.m_crashId = id;
	pIF->context.m_pCrashData = data;
	pIF->saveContext = pIF->context;
}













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

void TManager_Object::AdditionalGameObjectTick(float deltaTime)
{
	if (!deltaTime)
		return;

	TArray<IObject*>& dObject = dGroupByManagerFlag[L_GetLowestBitIndex(0x400, 0)].dObject;



	float time = deltaTime;
	while (time)
	{
		float elapsed = time > 0.2f ? 0.2f : time;

		TGTickParams tickParams;

		tickParams.elapsed = elapsed;
		tickParams.fixedTick = true;

		for (int i = 0; i < dObject.Length(); i++)
		{
			IObject* pObject = dObject[i];

			if ((pObject->managerFlags & 8) && !pObject->Ghosted())
			{
				L_SetCrashInfo(TCrashArea(1), pObject->GetScriptName(), pObject->id);
				pObject->GetScriptName(); // QUIRK: another virtual name query immediately precedes Tick at 0046a8a4.
				pObject->Tick(tickParams);
			}

		}

		L_SetCrashInfo(TCrashArea(0), "", 0);

		time -= elapsed;
	}

	int nSlots = (int)(deltaTime * TTickTime::m_tps);
	if (nSlots <= 0) nSlots = 1;
	for (int i = 0; i < nSlots; i++)
	{
		TGTickParams tickParams;


		tickParams.elapsed = TTickTime::m_tickTime;
		tickParams.fixedTick = true;

		for (int j = 0; j < dObject.Length(); j++)
		{
			IObject* pObject = dObject[j];
			if ((pObject->managerFlags & 4) && !pObject->Ghosted())
			{

				pObject->FixedTick(tickParams);
			}

		}
	}
}

TArray<IObject*>& TManager_Object::QueryGroup(unsigned int managerFlag)
{
	return dGroupByManagerFlag[L_GetLowestBitIndex(managerFlag, 0)].dObject;
}
void TManager_Object::FixupInstancePointers()
{
	for (int i = 0; i < dUncheckedInstanceLinks.Length(); ++i)
		dUncheckedInstanceLinks[i]->UpdateObjectLinks();
	dUncheckedInstanceLinks.Reset();

	for (int i = 0; i < dObject.dObject.Length(); ++i)
	{
		IObject* pObject = dObject.dObject[i];
		if (pObject->m_tieToSector)
		{
			IObject* pAttachTo = pObject->m_tieToSector;

			if (!pAttachTo->m_bindSector)
				pAttachTo->m_bindSector = new TBindSectorChild;
			pAttachTo->m_bindSector->dChild.Add(pObject);
		}

		if (pObject->m_pTieToSector_Secondary)
		{
			int iSector = pObject->m_pTieToSector_Secondary->indexSector;
			if (iSector != -1)
			{

				if (pObject->m_tieToSector)


					m_dObjectRenderBoundToSectorSecondary[iSector].Add(pObject);
			}
		}
	}
}













































































void TManager_Object::RenderWatches(unsigned int mode) { }


















void TManager_Object::RenderEntities() { }































float TManager_Object::QueryTimeToTickSynch() const
{
	return TTickTime::m_tickTime - m_timeIntoTick;
}

void TManager_Object::TickApply(float elapsed)
{

	int i;

	if (!IStandard->base.pIF->pDynamicParams->conRenderOptions.collision)
	{
		for (i = 0; i < m_nSector; ++i)
		{
			m_dSleepInfoPerSector[i].m_timeSincePinged += elapsed;
			if (m_dSleepInfoPerSector[i].m_timeSincePinged > 5.0f)
			{

				Sleep_SectorSleep(m_pListBySector[i]);

				m_dSleepInfoPerSector[i].m_timeSincePinged = 0.0f;
				m_dSleepInfoPerSector[i].m_hasBeenSleeped = true;
			}
		}
	}

	m_objectsSortedIntoSectors = 0;

	m_timeSinceLastRender = elapsed;

	float secondsPerTick = TTickTime::m_tickTime;


	TGTickParams params;
	params.elapsed = elapsed;
	params.fixedTick = false;
	ILevelProperties::s_globalInstance->Tick(params);


	if (m_tickCur < 0)
	{

		CallAllTick(m_pListPrioritized_FixedTick, 0.0f, true, false, 0.0f);
		CallAllTick(m_pListPrioritized_Tick, 0.0f, false, false, 0.0f);
		CallAllElapse(0.0f, false);
		m_tickCur = 0;
		m_timeIntoTick = 0.0f;
	}


	float workingElapse = elapsed;
	float toNextTick = secondsPerTick - m_timeIntoTick;

	if (workingElapse < toNextTick)
	{
		CallAllElapse(workingElapse, false);
		m_timeIntoTick += workingElapse;
	}
	else
	{
		CallAllElapse(toNextTick, false);
		workingElapse -= toNextTick;

		for (;;)
		{
			bool lastFixedTick = workingElapse < secondsPerTick;

			CallAllTick(m_pListPrioritized_FixedTick, TTickTime::m_tickTime, true, lastFixedTick, lastFixedTick ? workingElapse : secondsPerTick);
			++m_tickCur;

			if (lastFixedTick)

			{


				m_timeIntoTick = workingElapse;

				CallAllElapse(workingElapse, true);

				break;

			}
			CallAllElapse(secondsPerTick, false);
			workingElapse -= secondsPerTick;
		}

	}

	CallAllTick(m_pListPrioritized_Tick, elapsed, false, false, 0.0f);









}
void TManager_Object::Frame_Tick(float elapsed)
{
	L_SetCrashInfo(TCrashArea(5), "TManager_Object::Frame_Tick", -1);

	if (elapsed > 0.0f)
	{
		static int count = 0;
		count++;
		if (count > 1 && IStandard->base.pIF->pFunctionProfilers)
			IStandard->base.pIF->pFunctionProfilers->AdvanceFrame();
	}

	bool bLogTimers = false;
	unsigned int nMark = 0;
	do
	{
		if (!bLogTimers && TGO::Cine_IsCutsceneFastForwarding())
		{

			nMark = g_pGInterface->pTimer->GetClocks();
			bLogTimers = true;
		}

		float incomingElapsed = TGO::Cine_IsCutsceneFastForwarding() ? 0.1f : elapsed;
		float fMaxUpdateTime = TGO::Cine_IsCutsceneFastForwarding() ? 0.1f : 0.2f;


		while (incomingElapsed)
		{
			elapsed = incomingElapsed <= fMaxUpdateTime ? incomingElapsed : fMaxUpdateTime;
			TickApply(elapsed);
			incomingElapsed -= elapsed;
		}
	} while (TGO::Cine_IsCutsceneFastForwarding());


	UpdateTickOrder();

	if (bLogTimers)
	{
		TGO::DumpTimerHierarchy();

		g_pGInterface->pTimer->GetClocksDeltaAndConvertMs(nMark);
	}


	L_SetCrashInfo(TCrashArea(5), "Exit TManager_Object::Frame_Tick", -1);
}
void TManager_Object::QueryAllLights(TArray<TLightDescriptor*>& dOutput)
{
	TArray<IObject*>& dList = dGroupByManagerFlag[L_GetLowestBitIndex(MANAGER_LIGHT, 0)].dObject;
	for (int i = 0; i < dList.Length(); ++i)
	{
		if (dList[i]->Disabled())
			continue;

		if (dList[i]->GetLight(m_dTempLight))
		{
			for (int j = 0; j < m_dTempLight.Length(); ++j)
			{
				if (TLightDescriptor* pLight = TGOLight::Light_Get(m_dTempLight[j]))
					dOutput.Add(pLight);
			}
			m_dTempLight.Clear();
		}
	}
}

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

void TManager_Object::ProcessObjectTimers(float elapsed)
{
	TCallbackTimer* pPrev = 0;
	TCallbackTimer* pCur = m_pAllCallbackTimer;

	m_dFunctionTemp.Clear();
	while (pCur)
	{
		pCur->remainingDelay -= elapsed;
		if (pCur->remainingDelay <= 0.0f)
		{
			if (pCur->handle == -1)
			{

				m_dFunctionTemp.Add(pCur->pObject);
			}
			else
			{
				TEventParams_Timer params;
				params.handle = pCur->handle;
				params.requestedDelay = (int)(1000.0f * pCur->spacing);
				params.actualDelay = (int)(1000.0f * (pCur->spacing - pCur->remainingDelay));
				if (!pCur->pObject->Event_Timer(params) || !pCur->recur)
				{
					if (pPrev)
						pPrev->pNext = pCur->pNext;
					else
						m_pAllCallbackTimer = pCur->pNext;

					TCallbackTimer* pDelete = pCur;
					pCur = pCur->pNext;
					delete pDelete;
					continue;
				}
			}
			pCur->remainingDelay = pCur->spacing;
		}
		pPrev = pCur;
		pCur = pCur->pNext;
	}

	for (int i = 0; i < m_dFunctionTemp.Length(); ++i)
		TGO::Object_Destroy(m_dFunctionTemp[i], 0, TGDamage());
}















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
void TManager_Object::Physics_GlobalEnable(bool valid, TPCollisionSystem* pSystem)
{

	m_validPhysics = valid;

	if (m_validPhysics)
	{
		m_physicsSystem = pSystem;
		Physics_EnableObjects(true, pSystem);
	}
	else
	{
		Physics_EnableObjects(false, pSystem);
		m_physicsSystem = 0;
	}
}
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














// struct TTempCallbackData
// {
// 	TSurfaceManager* pManager;
// 	TTextureInterface* pTexture;
// };


// static void ForEachTexture(const TResourceDesc& desc, void* pAppData) // NONMATCHING: needs TResourceDesc fields in eglobalresourcetypes.h and TSurfaceManager in EGlobalSurface.h
// {
// 	if (!desc.pResPointer)
// 		return;
// 	TTempCallbackData* pData = static_cast<TTempCallbackData*>(pAppData);
// 	void* texture = desc.pResPointer;
// 	for (int i = 0; i < pData->pManager->nTextureTable; ++i)
// 	{
// 		if (StrICmp(pData->pManager->dTextureTable[i].name, desc.pNameOnly) == 0)
// 		{
// 			pData->pManager->dTextureTable[i].properties.nMaterial = pData->pTexture->GetMaterialType(texture);
// 			return;
// 		}
// 	}
// }


// void TManager_Object::Surface_SetManager(TSurfaceManager* pSurfaceManager) // NONMATCHING: needs ForEachTexture and TSurfaceManager in EGlobalSurface.h
// {
// 	m_pSurfaceManager = pSurfaceManager;
// 	if (m_pSurfaceManager)
// 	{
// 		TTempCallbackData data;











// 		data.pManager = m_pSurfaceManager;
// 		data.pTexture = g_pGInterface->pTexture;
// 		g_pGInterface->pRes->ForEachResourceOfType(0, ForEachTexture, &data);
// 	}
// }
// TTextureProperties* TManager_Object::Surface_GetMini(TSurfaceMini& dst, int id) // NONMATCHING: needs TSurfaceManager::dSurface, dTextureTable and dTextureTypeOverride in EGlobalSurface.h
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
void TManager_Object::UpdateInstanceManagerFlags(IObject* instance) // NONMATCHING: bytes match with an extra shift row at line 2645
{
	unsigned int managerFlags = instance->managerFlags;


	if ((managerFlags & 8) && (managerFlags & 4) && !(managerFlags & 0x100))
	{
		managerFlags ^= 8;
		instance->managerFlags = managerFlags;
	}

	if (!dObject.Contains(instance))
		return;



	if ((managerFlags ^ instance->managerFlags_Registered) & 0xc)
	{
		if (m_ticking)
		{
			m_dManagerFlagUpdateObject.Add(instance);
			return;
		}





		if (instance->m_lPrioritized_Tick.inList)
		{

			L_ListRemove(instance, &instance->m_lPrioritized_Tick, m_pListPrioritized_Tick[instance->managerSortOrder]);
		}
		if (instance->m_lPrioritized_FixedTick.inList)
		{

			L_ListRemove(instance, &instance->m_lPrioritized_FixedTick, m_pListPrioritized_FixedTick[instance->managerSortOrder]);
		}
		AddToDirtySectorList(instance);
	}

	if ((instance->managerFlags & MANAGER_RENDER) != (managerFlags & MANAGER_RENDER)) // QUIRK: compares the live flags with their local copy before reading the registered flags.
	{
		if (instance->managerFlags & MANAGER_RENDER)
		{

			TRenderManager::Get()->RemoveObject(instance);
		}
		else
		{

			TRenderManager::Get()->AddObject(instance);
		}
	}

	unsigned int currentFlags = instance->managerFlags_Registered;
	instance->managerFlags_Registered = managerFlags;

	int i;
	unsigned int considerFlags;

	for (i = 0, considerFlags = managerFlags ^ currentFlags; i < 32 && considerFlags; ++i)
	{
		const unsigned int curFlag = 1u << i;
		if (considerFlags & curFlag)
		{
			if (currentFlags & curFlag)
			{
				if (curFlag == MANAGER_PHYSICS)
					Physics_TermObject(instance);

				T_TriSortList<IObject>& groupByFlag = dGroupByManagerFlag[i];
				groupByFlag.RemoveItem(instance);
			}
			else
			{
				if (curFlag == MANAGER_PHYSICS)
					Physics_InitObject(instance);

				T_TriSortList<IObject>& groupByFlag = dGroupByManagerFlag[i];
				groupByFlag.Add(instance);
			}
			considerFlags &= ~curFlag;
		}
	}
}
