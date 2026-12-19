#ifndef MANAGER_OBJECT_H
#define MANAGER_OBJECT_H

#include "StdHash.h"
#include "Manager_Base.h"
#include "GOTypes.h"
#include "StdFileName.h"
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

#include "StdTimer.h"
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

class TDebugRender
{
public:
	TDebugRender(const TString& name);
	bool valid;
	TDebugRender* pNext;
	TString name;
	TFileName fullPath;
	int width, height;
	float worldWidth, worldHeight, worldRadius;
	void* handle;
};


template <class T>
class T_TriSortList
{
public:
	TArray<T*> dObject;
	int nStatic;
	T_TriSortList();
	~T_TriSortList();
	bool Contains(T* pObject) const;
	void RemoveItem(T* pObject);
	void Add(T* pObject);
};
template <class T> inline T_TriSortList<T>::T_TriSortList() : nStatic(0) { }
template <class T> T_TriSortList<T>::~T_TriSortList() { }
class TManager_Object : public TManager_Base
{
public:
	TTextureProperties* Surface_GetMini(TSurfaceMini& dst, int id);
	TManager_Object(TGameStatus* pStatus);
	virtual ~TManager_Object();
	virtual void Startup(TStartupParameters&);
	virtual void Frame_Tick(float elapsed);
	void TickApply(float elapsed);
	void CallAllTick(TObjectLinkedList* dListPrioritized, float elapsed, bool fixedTick, bool lastFixedTick, float interpolateElapsed);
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
	bool FinalizeDelete(IObject* pObject);
	void QueueAddObject(IObject* pObject);
	int AllocSingularId() { return m_nextSingularId++; }
	bool Add_Owned(IObject* pMe, IObject* pOwner);
	bool Add_Dynamic(IObject* pObject, bool deleteOnFail, bool allowInitInLevel);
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
	void QueryAllLights(TArray<class TLightDescriptor*>& dOutput);
	void ProcessObjectTimers(float elapsed);
	void Physics_GlobalEnable(bool valid, TPCollisionSystem* pSystem);
	void Physics_InitObject(IObject* pObject);
	void Physics_TermObject(IObject* pObject);
	void Physics_EnableObjects(bool enable, TPCollisionSystem* pSystem);
	void FixupInstancePointers();
	void UpdateTickOrder();
	bool SetTickOrder(IObject* pFirst, IObject* pSecond);

	static TCallbackTimer* CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat);
	static void CreateDeathTimer(IObject* pObject, int milisecondDelay, const TGDamage& damage);
	void Surface_SetManager(TSurfaceManager* pSurfaceManager);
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
	THash<IObject*> m_pSectorChildLink;
	TObjectLinkedList m_pListPrioritized_Tick[6];
	TObjectLinkedList m_pListPrioritized_FixedTick[6];
	TSectorList* m_pListBySector;
	TArray<IObject*>* m_dObjectRenderBoundToSectorSecondary;
	TArray<unsigned int> m_dTempLight;
	TArray<IObject*> m_dInitStack;
	friend class TGO;
	THash<IObject*> hashedInstances;
	TArray<IObject*> dUncheckedInstanceLinks;
	TArray<IObject*> m_dAddable;


	TArray<IObject*> m_dDeletable;
	TArray<IObject*> m_dDeletablePtr;
	TArray<IObject*> m_dDirtySector;
	TArray<IObject*> m_dManagerFlagUpdateObject;
	TArray<IObject*> m_dLaterTick;
	TArray<IObject*> m_dFunctionTemp;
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

	TArray<TTextureProperties*> m_pSurfaceManagerControllerLookup;
	TArray<IObject*> m_dAddingObject;
	TFileInterface* m_pCheckpoint;
	TTimer* m_cachedTimer[13];
	ETimerGroup m_cachedTimerGroup[13];
	TArray<TTickOrderSwap> m_orderSwaps;
	int m_tickCur;
	int m_renderFrame;
	int m_lastCameraSector;
	float m_timeIntoTick;
	bool m_ticking;
	TPCollisionSystem* m_physicsSystem;
};


class TGTickParams
{
public:
	TGTickParams() { elapsed = interpolateElapsed = 0; lastFixedTickInFrame = false; }
	float elapsed;
	bool fixedTick;
	bool lastFixedTickInFrame;
	float interpolateElapsed;
};

// TGCameraState -- the camera a frame renders through.
class TGCameraState
{
public:
	TMatrix4 world2camera;
	TMatrix4 camera2world;
};

// TGRenderParams -- what an object's Render gets each frame.
class TGRenderParams
{
public:
	unsigned int flags;
	TGCameraState camera;
	float elapsedSinceLastRender;
	bool wireframe;
	bool cameraInWater;
	bool entirelyInViewFrustum;
	bool HideSkyBox;
	TRenderGameData* pSetupData;
	int reflectionDepth;
};
#endif
