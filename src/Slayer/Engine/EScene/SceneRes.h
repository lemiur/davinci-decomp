#ifndef SCENERES_H
#define SCENERES_H
enum ECustomTrackType { EMEMTYPE_DEFAULT = 0, EMEMTYPE_GEOMETRY, EMEMTYPE_LIGHTMAPS, EMEMTYPE_INSTLIGHTING, EMEMTYPE_CUSTOM };
class TResourceInstance;

class TResourceManager : public TEResInterface
{
public:
	void Tick(float elapsed);
	void MemoryImageTransfer();
	unsigned char unk4[0x30];
	// m_dTracking, m_dReportMessageLog, m_hResourceRefs, m_trackingID, m_trackingName,
	// m_trackingStage
	bool m_logAnims;
	unsigned char unk35[0x883];
	// m_dAnim, m_dMusic, m_dOldAnim, m_dSemiOldAnim, m_dBoneName, m_dProceduralTexture,
	// hUnlock, m_pPack, m_newSceneFile, m_packMode, m_loadComplete, m_debugLock, m_precacheMode,
	// m_packGuardMode
	bool m_doneAll;
	unsigned char unk8B9[0xef];
	// m_dWarningCategory, m_packlistPrimary, m_packlistSecondary, m_packlist, m_packFileCount,
	// textureMipmapMode, m_maxMipmap
	void (*sceneArchiveCallback)(TMeshWorld*, TArchiveReadFile&, void*);
	unsigned char unk9AC[0xa28];
	// dSearchCandidate, dRPEGroup, nRPEGroupId, rpeCopySource, m_dMusicSampleToCopy, m_stream,
	// pDefaultTexture, pSpecialSceneLoad, pTextParams, m_dMemoryAllocListMemory, m_iCurrentMemoryTracker,
	// m_iSaveMemoryTracker, totalLock, totalUnlock, m_sceneAppData, dMissingImage, m_forceDirectorySet,
	// errorDesc, m_serializeMiliseconds, m_packCount, m_callback, m_callbackUnlock, m_callbackInit,
	// m_loadQty, m_loadTime, m_loadBytes, m_autoSkipAsset, m_autoSkipActivated, m_pLockedWorld
	int m_baseMemory;
	unsigned char unk13D8[0x350];
	// m_numResourceTracksSoFar, m_allowLoad, m_isLocking, m_secondaryPackfileCreating,
	// m_secondaryPackfileDone, m_destructing, m_dTempInst, m_dTempHandle, m_rpeCopy, m_dSkippedResource,
	// m_dAssetsToClearViaSkipping, m_ShouldSkip, m_pResourceInstanceGroup, m_pResourceInstanceFreeList,
	// m_ser, m_animStats

	bool IsSuspendPackMode() const;
































































































































































































































































































	virtual void DoneAll() { m_doneAll = true; }




































































	virtual void LogAnims() { m_logAnims = true; }
	virtual int QueryResourceCountOfType(unsigned int type) const;
	virtual void GatherLockedInstanceList(TArray<TResourceInstance*>& dList, unsigned int type);
	virtual char* GetResourceTypeName(unsigned int type) const;


















	virtual void SystemMemorySetBase(int memory) { m_baseMemory = memory; }

	int BeginTrackMemoryAllocation(const char* pName, int stage, int id, ECustomTrackType type);
	void EndTrackMemoryAllocation();














	virtual void SetSceneLoadCallback(void (*_sceneArchiveCallback)(TMeshWorld*, TArchiveReadFile&, void*)) { sceneArchiveCallback = _sceneArchiveCallback; }
	// Remaining resource loading virtual methods are not declared yet.
};
#endif
