#ifndef MANAGER_OBJECT_H
#define MANAGER_OBJECT_H

#include "StdHash.h"
#include "Manager_Base.h"
#include "GOTypes.h"

#include "CommandManager.h"
class TTextureProperties;
class TSurfaceMini;
class TGInterpolateParams
{
public:
	TGInterpolateParams() : elapsed(0), lastElapseInFrame(false) { }
	float elapsed;
	bool lastElapseInFrame;
};
class TSectorList;
class TSectorStatus;

class TTraceObject
{
public:
	int m_id;
	int m_mode;
};

class TPCollisionSystem;
class TSurfaceManager;

class TCallbackTimer
{
public:
	TCallbackTimer* pNext;
	IObject* pObject;
	bool recur;
	int handle;
	float spacing;
	float remainingDelay;
	TGDamage damage;
};

class TDebugRender;
class TFileInterface;

class TSleepInfoPerSector
{
public:
	float m_timeSincePinged;
	bool m_hasBeenSleeped;
};

class TObjectLinkedList
{
public:
	IObject* pHead;
	IObject* pTail;
	int length;
};

class TSectorList
{
public:
	TObjectLinkedList awake;
	TObjectLinkedList asleep;
};


















template <class T>
class T_TriSortList
{
public:
	TArray<T*> dObject;
	int nStatic;
	T_TriSortList();
	~T_TriSortList();
};
template <class T> T_TriSortList<T>::T_TriSortList() : nStatic(0) { }
template <class T> T_TriSortList<T>::~T_TriSortList() { }
class TManager_Object : public TManager_Base
{
public:
	TTextureProperties* Surface_GetMini(TSurfaceMini& dst, int id);
	TManager_Object(TGameStatus* pStatus);
	virtual ~TManager_Object();
	virtual void Startup(TStartupParameters&);
	virtual void Frame_Tick(float elapsed);
	void CallAllElapse(float t, bool lastElapseInFrame);
	void ReportInitFail(IObject* pObject);
	float QueryTimeToTickSynch() const;
	void AdditionalGameObjectTick(float deltaTime);
	void AddToDirtySectorList(IObject* pObject);
	void SetSectorOfCamera(int index);
	void Sleep_InformRenderSectors(TArray<TSectorStatus*>& dList);
	void SetSectorCount(int count);
	void Sleep_SectorSleep(TSectorList& list);
	void Sleep_SectorWake(TSectorList& list);
	void LogMemory();
	bool Delete(IObject* pObject);
	void QueueAddObject(IObject* pObject);
	int AllocSingularId() { return m_nextSingularId++; }
	bool Add_Persistent(IObject* pObject, bool deleteOnFail);
	bool Add_Static(IObject* pObject);
	TArray<IObject*>& QueryGroup(unsigned int managerFlag);
	void UpdateInstanceManagerFlags(IObject* pObject);
	void Push_Initializing(IObject* pObject);
	void Pop_Initializing();
	void RenderWatches(unsigned int mode);
	void RenderEntities();
	IObject* ObjectById(int id);
	bool IsObjectPersistent(IObject* pObject);
	void Physics_InitObject(IObject* pObject);
	bool SetTickOrder(IObject* pFirst, IObject* pSecond);

	static TCallbackTimer* CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat);
	static void CreateDeathTimer(IObject* pObject, int milisecondDelay, const TGDamage& damage);
	TSurfaceManager* GetSurfaceManager() const { return m_pSurfaceManager; }
	const TArray<IObject*>& GetAllObjects() const { return dObject.dObject; }

private:
	class TTickOrderSwap
	{
	public:
		IObject* m_first;
		IObject* m_second;
	};

	TCommandState curInput[4];
	bool validInput[4];
	bool m_inInterpolateMode;
	bool m_shuttingDown;
	bool m_allinitCalled;
	TArray<IObject*> m_dDynamicSpawn;
	TTraceObject m_traceObject;
	int m_objectsSortedIntoSectors;
	T_TriSortList<IObject> dGroupByManagerFlag[32];
	T_TriSortList<IObject> dObject;
	TSleepInfoPerSector* m_dSleepInfoPerSector;
	float m_timeSinceLastRender;
	int m_nSector;
	unsigned char unk28C[12]; // m_pSectorChildLink
	TObjectLinkedList m_pListPrioritized_Tick[6];
	TObjectLinkedList m_pListPrioritized_FixedTick[6];
	TSectorList* m_pListBySector;
	TArray<IObject*>* m_dObjectRenderBoundToSectorSecondary;
	unsigned char unk330[12]; // m_dTempLight
	TArray<IObject*> m_dInitStack;
	friend class TGO;
	THash<IObject*> hashedInstances;
	TArray<IObject*> dUncheckedInstanceLinks;
	TArray<IObject*> m_dAddable;
	// m_dDeletable, m_dDeletablePtr,
	// m_dDirtySector, m_dManagerFlagUpdateObject, m_dLaterTick, m_dFunctionTemp
	unsigned char unk36C[0x3b4 - 0x36c];
	TCallbackTimer* m_pAllCallbackTimer;

	struct TObjectInitting
	{
		int id;
		IObject* pObject;
	};

	TArray<TObjectInitting> m_dInitting;
	int m_nextUniqueId;
	int m_nextSingularId;
	int m_nextPersistentId;
	int iInputUsedCount;
	bool m_okayToDelete;
	TDebugRender* m_pDebugRender;
	TDebugRender* m_pDefaultDebugRender;
	bool m_validPhysics;
	TSurfaceManager* m_pSurfaceManager;
	// m_pSurfaceManagerControllerLookup
	unsigned char unk3E8[12];
	TArray<IObject*> m_dAddingObject;
	TFileInterface* m_pCheckpoint;
	unsigned char unk404[0x46c - 0x404]; // m_cachedTimer, m_cachedTimerGroup
	TArray<TTickOrderSwap> m_orderSwaps;
	int m_tickCur;
	int m_renderFrame;
	int m_lastCameraSector;
	float m_timeIntoTick;
	bool m_ticking;
	TPCollisionSystem* m_physicsSystem;
};

#endif
