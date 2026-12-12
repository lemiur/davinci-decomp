#ifndef IFXHANDLEMANAGER_H
#define IFXHANDLEMANAGER_H

#include "IEntity.h"
#include "InstanceManager.h"
#include "StdHash.h"
#include "StdIDString.h"

class IFXGroup;
class TFXEvent;

class TFXIDStringTable
{
public:
	TFXIDStringTable();
	const char* GetGroupFilePath(const TIDString& fxID) const;

	int m_stringTableID;
	TArray<TIDString> m_fxIDList;
};

class TObjectVerificationNode
{
public:
	bool m_validated;
	int m_objectID;
	int m_refCount;
	TObjectVerificationNode* m_pPrev;
	TObjectVerificationNode* m_pNext;
};

class TObjectVerificationList
{
public:
	TObjectVerificationNode* m_pList;
};

class TFXHandle
{
public:
	TFXHandle();
	~TFXHandle();
	void Reset();
	bool Init(const TIDString& fxID, const char* groupFile, IObject* pOwner, bool persistent);
	void SetGhosted(bool ghosted);
	void ProcEvent(const TFXEvent& event);
	void SetPosition(const TVector& pos);
	void SetPosition(const TMatrix4& pos);
	void UpdatePosition(const TVector& pos);
	void UpdatePosition(const TMatrix4& pos);
	bool IsEffectActive() const;

	unsigned char m_state;
	bool m_active;
	bool m_ghosted;
	bool m_persistent;
	unsigned int m_id;
	int m_ownerID;
	int m_fxGroupID;
	IFXGroup* m_pFXGroup;
	TObjectVerificationNode* m_pVerificationNode;
};

class TFXHandlePool
{
public:
	enum { MAX_HANDLES = 700 };
	TFXHandle m_pool[MAX_HANDLES];
	TFXHandle* m_freeList[MAX_HANDLES];
	int m_numFree;

	TFXHandlePool() : m_numFree(0)
	{
		m_numFree = MAX_HANDLES;
		for (int i = 0; i < m_numFree; ++i)
			m_freeList[i] = &m_pool[i];
	}
};



































































































class IFXHandleManager : public IEntity
{
public:
	PROPERTY_RTTI(IFXHandleManager, IEntity) virtual bool IsEditorType() const { return false; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IFXHandleManager();
	virtual bool Init();
	virtual void Tick(const TGTickParams&);
	TFXHandlePool m_fxHandlePool;
	TArray<TFXHandle*> m_activeFX;
	THash<TFXHandle*> m_activeFXTable;
	TObjectVerificationList* m_pVerificationList;
	static TFXIDStringTable* m_pIDTable;
	static void LoadStringTable();
	static TFXIDStringTable* GetStringTable();
	static bool PreCacheEffect(const TIDString& fxID);
	void FreeHandle(TFXHandle* pHandle);
	void ReleaseOwnedHandlesImpl(int ownerId);
	void ReleaseHandleImpl(TFXHandle*& pFX, bool forceRelease);
	TFXHandle* SpawnHandleImpl(IFXGroup* pGroup, IObject* pOwner);
	TFXHandle* SpawnHandleImpl(const TIDString& fxID, const char* groupName, IObject* pOwner);
	TFXHandle* SpawnTransientEffectImpl(const TIDString& fxID, const char* groupName);
	static TFXHandle* GetHandle(unsigned int id);
	static void ReleaseOwnedHandles(int ownerId);
	static void ReleaseHandle(TFXHandle*& pFX, bool forceRelease);
	static TFXHandle* SpawnHandle(IFXGroup* pGroup, IObject* pOwner);
	static TFXHandle* SpawnHandle(const TIDString& fxID, IObject* pOwner);
	static TFXHandle* SpawnTransientEffect(const TIDString& fxID);
	IFXHandleManager();
	static IInstance* GetSingleton();
};

#endif
