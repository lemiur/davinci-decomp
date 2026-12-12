#ifndef RENDERMANAGER_H
#define RENDERMANAGER_H

class TShadowInfo;
class TRenderGameData;
class IObject;

class TSectorStatus
{
public:
	TSectorStatus* pNextInList;
	int iRenderSector;
	// Later members not reconstructed yet.
};

class TRenderManager
{
public:
	static TRenderManager* Get() { return s_pInstance; }
	void SetShadow(TShadowInfo* pShadow, TRenderGameData* pData);
	void AddObject(IObject* pObject);
	void RemoveObject(IObject* pObject);
	void ObjectDirtyState(IObject* pObject);

	int GetFrameNumber() const { return m_frameNumber; }

private:
	// m_renderEnabled, m_nRenderedSector, m_nRenderedShadow, m_iRenderSector, m_stats,
	// m_pCollisionInterface, m_dGameData, m_pFreeList, m_pToBeInitialized, m_backdrop,
	// m_cameraSector, m_dSector, m_nSector, m_nAllocated, m_nFree, m_nToInitialize, m_renderParams
	unsigned char unk0[0xe160];
	bool m_debugRender;
	int m_frameNumber;
	static TRenderManager* s_pInstance;
	// Later members not yet reconstructed.
};

#endif
