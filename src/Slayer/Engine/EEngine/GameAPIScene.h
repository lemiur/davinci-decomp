#ifndef GAMEAPISCENE_H
#define GAMEAPISCENE_H

#include "GameAPIRender.h"
#include "StdIDString.h"
#include "StdRtti.h"
#include "StdCollide.h"
#include "EGlobalSound.h"

enum TRACKING_STAGE {};
enum TStreamingState {};
class TString;
class TFileName;
class TResourceDesc;
class TIDString;
class TTrivialMemoryPool;
class TSegmentLoadTiming;
class TTextReader;
class TTextReaderParams;
class TArchive;
class TMeshModel;
class TETexture;
class TMeshWorld;
class TRenderMatrix;
class TArchiveReadFile;
class TAnimationStats;

class TEResInterface
{
public:
	virtual void InformMissingImage(const TString& name) = 0;
	virtual TString GetErrorDesc() = 0;
	virtual bool RemapResource(const TFileName& name, unsigned int type, TFileName& newName, TString& failMessage) = 0;
	virtual void ForEachResourceOfType(unsigned int type, void (*callback)(const TResourceDesc&, void*), void* pAppData) = 0;
	virtual void TrackObject(const char* className, int ID, const TIDString& instanceName, TRACKING_STAGE stage) = 0;
	virtual bool RPE_Exists(const TFileName& name, unsigned int) = 0;
	virtual void* RPE_Mount(const TFileName& name, unsigned int type, void* chainAfter) = 0;
	virtual void RPE_UnMount(void* handle) = 0;
	virtual void* RPE_Lock(void* handle, const TFileName& name, unsigned int) = 0;
	virtual void RPE_Unlock(void* pData) = 0;
	virtual bool RPE_GetFileInfo(void* handle, const TFileName& name, TFileName& fileName, int& offset, int& size) = 0;
	virtual void BeginDebugLock() = 0;
	virtual void EndDebugLock() = 0;
	virtual void Push_DepartmentWarningCategory(TWarningCategory category) = 0;
	virtual void Pop_DepartmentWarningCategory() = 0;
	virtual TWarningCategory GetCurrentDeparthmentWarningCategory(TWarningCategory defaultCat) = 0;
	virtual void AllowLoad(bool status) = 0;
	virtual bool IsLoadAllowed() const = 0;
	virtual void BeginPrecache(short shift) = 0;
	virtual void EndPrecache(short shift) = 0;
	virtual void BeginGuardPackLock() = 0;
	virtual void EndGuardPackLock() = 0;
	virtual void BeginAssetSkipMode(unsigned int type) = 0;
	virtual void EndAssetSkipMode(unsigned int type) = 0;
	virtual void DeleteSkippedAssets() = 0;
	virtual short GetPrecacheModeCount() = 0;
	virtual void PackResourceTree(const TString& filename) = 0;
	virtual void Segment_DisableStreamingSystem() = 0;
	virtual void Segment_DefineSize(unsigned int bytesPerSegment, unsigned int sizeIncludingDebug, unsigned int scale1SegmentBudget) = 0;
	virtual void Segment_AssignInitialSegment(int iSegment) = 0;
	virtual void Segment_Register(int index, int requiredSegmentBuffers) = 0;
	virtual TStreamingState Segment_GetState(int iSegment, float& timeSpentLoading) = 0;
	virtual TTrivialMemoryPool* Segment_GetMemoryPool(int iSegment) = 0;
	virtual void Segment_SetTargetState(unsigned int segmentToLoad, TString& warning, bool pauseStreamingIfPossible) = 0;
	virtual int Segment_GetCurrentGroup() = 0;
	virtual bool Segment_GetTimingStats(TSegmentLoadTiming& timing) = 0;
	virtual bool Segment_IsSectorInMemory(int iSector) = 0;
	virtual bool Segment_IsStreamingYetAllowed() = 0;
	virtual void Segment_DumpAll() = 0;
	virtual void Segment_SkipDebugDelay() = 0;
	virtual void Segment_SetTripleMode() = 0;
	virtual void SuspendStreamSegment(bool suspended) = 0;
	virtual void BeginStreamSegment(int idx) = 0;
	virtual void EndStreamSegment() = 0;
	virtual bool Relock(void* pData) = 0;
	virtual void* Lock(const TFileName& _name, unsigned int type, unsigned int flags) = 0;
	virtual bool ResUnlock(void* pData) = 0;
	virtual TTextReader* TextFileLock(const TFileName& path, unsigned int type, const TTextReaderParams& params, unsigned int flags) = 0;
	virtual void FindDuplicates(unsigned int type, bool abortOnFound) = 0;
	virtual void SetQueryFuncForAssetSkipMode(bool (*ShouldSkip)(const TFileName&, unsigned int)) = 0;
	virtual void PackSkipResource(const TFileName& path, unsigned int type, bool generateLock) = 0;
	virtual void SetSerializeCallback(unsigned int, void* (*)(TArchive&, int, const TFileName&), void (*)(void*), void (*)(void*)) = 0;
	virtual void GetSerializeCallback(unsigned int, void* (*&)(TArchive&, int, const TFileName&), void (*&)(void*), void (*&)(void*)) = 0;
	virtual float AnimLength(const TFileName& lockPath) = 0;
	virtual TMeshModel* MeshModelLock(const TString& meshNames, unsigned int flags) = 0;
	virtual bool Unlock(void* pPtr) = 0;
	virtual void SystemMemoryUpdate(const char*) = 0;
	virtual bool QueryDidLockLowres() = 0;
	virtual bool QueryResourceExists(const TFileName& fullName, unsigned int type) = 0;
	virtual bool QueryIsResourceAddress(const void* pAddress) = 0;
	virtual bool QueryResourceLocations(const TFileName& _filenameOnly, unsigned int type, TArray<TFileName>& dFullPaths) = 0;
	virtual int QueryResourceSize(const TFileName& fullPath, unsigned int type) = 0;
	virtual bool QueryReadingPackFile() = 0;
	virtual bool QueryWritingPackFile() = 0;
	virtual bool QueryResourcesInSubdir(const char* pSubdir, unsigned int type, TArray<const char*>& dOutput, bool bRecursive) = 0;
	virtual bool QueryResourceNameFromData(TFileName& output, void* pData) = 0;
	virtual char* GetResourceTypeExtension(unsigned int type) = 0;
	virtual void LoadComplete(bool status) = 0;
	virtual bool IsLoadComplete() const = 0;
	virtual TETexture* LockDefaultImage() = 0;
	virtual void SetSceneLoadCallback(void (*_sceneArchiveCallback)(TMeshWorld*, TArchiveReadFile&, void*)) = 0;
	virtual void SetSceneAppData(void* pData) = 0;
	virtual void* FileManualArchive(const TFileName& filename, void* (*callback)(const TFileName&, TArchive&)) = 0;
	virtual void FileManualPack(const TFileName& filename, void* pBuffer, int bytes) = 0;
	virtual void FileManualPack(const TFileName& filename, void* (*callback)(const TFileName&, TArchive&)) = 0;
	virtual void SuspendPackMode(bool suspended) = 0;
	virtual void SecondaryPack_Begin(const TFileName&) = 0;
	virtual void SecondaryPack_End(bool) = 0;
	virtual bool SecondaryPack_Active() = 0;
	virtual void SetTargetPackFileCount(int count) = 0;
	virtual ~TEResInterface();
	virtual TAnimationStats& GetAnimationStats() = 0;
};

class TBspNode;
class TSurfaceManager;

class TBspTree
{
public:
	TBspNode* pNode;
	unsigned char unk4[0x24]; // dPolyhedron, dPlane, dSurfaceTree
	TSurfaceManager* pSurfaceManager;
	int nodeLeafCount;
};

class TCollisionInterface
{
public:
	virtual ~TCollisionInterface();
	virtual int QuerySector(const TVector& _point) = 0;
	virtual int QuerySectorList_Sphere(TArray<int>& dList, const TVector& center, float radius) = 0;
	virtual TPlane* QueryPlaneList() const = 0;
	virtual int TranslateSurfaceId(int input, const TVector& position) = 0;
	virtual TCollision* Borrow();
	virtual bool FindBoundBox(TVector& cMin, TVector& cMax) = 0;
	virtual void AccumulateHedronList(TArray<const TBspPolyhedron*>& dList, const TVector& _center, float radius) = 0;
	virtual void GetHedronList(TArray<const TBspPolyhedron*>& dList) = 0;
	virtual bool DetectCylinder(TCollision* pDst, bool getSurfaceIds, const TVector& v1, const TVector& v2, float radius, float height) = 0;
	virtual bool DetectSphere(TCollision* pDst, bool getSurfaceIds, const TVector& _v1, const TVector& _v2, float radius) = 0;
	virtual bool DetectPoint(TCollision* pDst, bool getSurfaceIds, const TVector& _v1, const TVector& _v2) = 0;
	virtual bool OverlapOBB(TCollision* pDst, bool, const TBspPolyhedron* pHedron, const TPlane* pPlaneList, float) = 0;
	virtual bool OverlapCylinder(TVector& outputNormal, const TVector& bottomCenter, float radius, float height, float epsilon) = 0;
	virtual bool OverlapSphere(TVector& outputNormal, const TVector& center, float radius, float epsilon) = 0;
	virtual bool IsPointInSolid(const TVector& center, float radius) = 0;
	virtual float HeightAtPoint(float, float) = 0;
	virtual char* OnMaterial(float, float) = 0;
	virtual TVector NormalAtPoint(float, float) = 0;
	virtual void TransformChanged();
	virtual void _RegisterGlobalCollisionInstance(int, unsigned int);
	virtual void _RegisterGlobalCollisionInstance_Ghost(int, bool);
	virtual void _RegisterGlobalCollisionDisplayParams(unsigned int);

	TMatrix4* pMatrix;
	TCollision m_borrowCollision;
};

class TCollisionTree : public TCollisionInterface
{
public:
	TCollisionTree(TBspTree* _pTree, bool createTransformedVersion);
	virtual ~TCollisionTree();
	virtual int QuerySector(const TVector& _point);
	virtual int QuerySectorList_Sphere(TArray<int>& dList, const TVector& center, float radius);
	virtual TPlane* QueryPlaneList() const;
	virtual int TranslateSurfaceId(int input, const TVector& position);
	virtual bool FindBoundBox(TVector& cMin, TVector& cMax);
	virtual void AccumulateHedronList(TArray<const TBspPolyhedron*>& dList, const TVector& _center, float radius);
	virtual void GetHedronList(TArray<const TBspPolyhedron*>& dList);
	virtual bool DetectCylinder(TCollision* pDst, bool getSurfaceIds, const TVector& v1, const TVector& v2, float radius, float height);
	virtual bool DetectSphere(TCollision* pDst, bool getSurfaceIds, const TVector& _v1, const TVector& _v2, float radius);
	virtual bool DetectPoint(TCollision* pDst, bool getSurfaceIds, const TVector& _v1, const TVector& _v2);
	virtual bool OverlapOBB(TCollision* pDst, bool, const TBspPolyhedron* pHedron, const TPlane* pPlaneList, float);
	virtual bool OverlapCylinder(TVector& outputNormal, const TVector& bottomCenter, float radius, float height, float epsilon);
	virtual bool OverlapSphere(TVector& outputNormal, const TVector& center, float radius, float epsilon);
	virtual bool IsPointInSolid(const TVector& center, float radius);
	virtual float HeightAtPoint(float, float);
	virtual char* OnMaterial(float, float);
	virtual TVector NormalAtPoint(float, float);
	virtual void TransformChanged();
	virtual void _RegisterGlobalCollisionInstance(int index, unsigned int registration);
	virtual void _RegisterGlobalCollisionInstance_Ghost(int index, bool ghosted);
	virtual void _RegisterGlobalCollisionDisplayParams(unsigned int mask);
	virtual bool AlreadyTransformed() const;
	virtual TBspTree* GetCurrent();

	TVector as_center;
	float as_radius;
	int as_prevSector;
	TBspTree* pTree;
	TBspTree* pSrcTree[2];
	bool transformChanged;
	bool transformedInPlace;
	bool alreadyTransformed;

	static TCollisionTree* s_pSceneTree;
};

class TGameSceneInfo
{
public:
	bool containsBSP;
	int nSector;
	int nPoly;
	int nVector;
	TVector boundBoxMin;
	TVector boundBoxMax;
	TSurfaceManager* pSurfaceManager;
};

class TFogMode
{
public:
	bool enabled;
	TRGB color;
	float nearDistance;
	float farDistance;
	float density;
};

class TMModel;
class TMMeshSector;



class TStreamableWorldMesh
{
public:
	bool m_sector;
	bool m_null;
	bool m_presentlyInMemory;
	TIDString m_trackMesh;
	int m_iSector;
	int m_iSegment;
	int m_archivePos;
	TMMeshSector* m_pSector;
	TMMesh* m_pSolid;
};

class TOctTreeNode;
class TContextViewInfo;
class TSectorStatus
{
public:
	TSectorStatus* pNextInList;
	int iRenderSector;
	TMMeshSector* pSector;
	int minTraverseDepth;
	bool visible;
	// Remaining portal traversal state not yet reconstructed.
};
class TReflectionInfo;
class TProfileSystem;


class TPortalize
{
public:
	static void Init();
	static void Term();
	static TArray<TSectorStatus*>* AllocateArray();
	static void FreeArray(TArray<TSectorStatus*>* dStatus);
	static void Free(TSectorStatus* pStatus);
};

class TMeshWorld
{
public:
	// dBspTree_Bound, dBspTree_Bound_Moveable, dBspTree_Unbound, m_dMeshLightRef
	unsigned char unk0[0x30];
	TArray<TCollisionInterface*> dCollision;
	// m_dCollisionRegistrationGhosted, m_dCollisionRegistrationOfType, m_collisionRegistrationRender,
	// m_dDisabledPortalHandle
	unsigned char unk3C[0x28];
	TArray<TOctTreeNode*> m_dOctTreeNodes;
	// m_dSectorPrimInfo, m_dVisibilityMap,
	// m_filePositionStartOctree, m_bObjectsVisibleInSector, m_visibleSectors
	unsigned char unk70[0x2c];
	TBspTree* pBsp;
	TFogMode fogMode;
	float fogScale;
	TRGBA dWireColor[5];
	TArray<TStreamableWorldMesh> dSector;
	TArray<TStreamableWorldMesh> dSolid;
	int iSegmentCount;
	int iSkyboxSector;
	TVector skyboxPoint;
	TVector boundMin;
	TVector boundMax;

	void Animate(float elapsed) const;
	void SetFogScale(float scale);
	void EnablePortal(int id, bool enabled);
	void ResetContextVisibleMaterials();
	void ComputeSectorMaterialVisibility(int idx);
	bool MaterialsVisible() const;
	void QuerySectorRenderInfo(int iSector, TArray<TSectorStatus*>& result, const TRenderMatrix& camera, TSectorStatus* initial) const;
	void SetSectorRenderInfo(TContextViewInfo& info, TSectorStatus* pData);
	TSectorStatus* QueryReflectionVisible(TSectorStatus*, TReflectionInfo*, const TRenderMatrix&) const;
	void SetFogMode(const TFogMode*);
	void UpdateRenderableList();
	void Render_CollisionInfo(const TRenderMatrix&, unsigned int) const;
	TBoundBox* GetSectorBounds(int iSectorID) const;
};

class TResourceManager : public TEResInterface
{
public:
	virtual void DoneAll();
	void Tick(float elapsed);
	// Resource tracking and cache members not yet reconstructed.
};

class TProfilePoly
{
public:
	int nVertexBuffer;
	int nIndexBuffer;
	int nDrawPrimitive;
	int nDrawPrimitiveUp;
	int nDrawPrimitiveMs;
	int nClipped;
	int nLocked;
};

class TProfileTexture
{
public:
	float overdraw;
	int nTextureUnit;
	int totalMemTextureUnit[4];
	int allocMemtextureUnit[4];
	int frameMemTextureUnit[4];
	int frameCountTextureUnit[4];
	int nContextSwitch[4];
	int nPaletteSwitch;
};

class TProfileSystem
{
public:
	int nScenePoly;
	int nSectorPoly;
	int nOtherPoly;
	TProfilePoly scene;
	TProfilePoly character;
	TProfilePoly mesh;
	TProfilePoly effects;
	TProfilePoly particles;
	TProfilePoly lighting;
	TProfilePoly shadow;
	TProfilePoly welded;
	TProfilePoly water;
	TProfilePoly other;
	TProfileTexture texture;
};

class TSceneManager
{
public:
	unsigned char unk0[0x30]; // borrowVector, borrowMatrix, borrowRGBA, borrowUV
	TMatrix4 m_mWorldToCamera;
	bool noLightmaps;
	bool renderEnableTextures;
	bool renderEnableLightmaps;
	bool renderOnlyFirstLayer;
	bool forceUpdate;
	bool logBones;
	void ProfileClear();
	bool m_particleSynthDirtyContext;
	TProfileSystem profile;
	~TSceneManager();
	bool ToFullScreen(const TRendVideoMode& aVideo, bool firstTimeLoad);
	void ProfileGet(TProfileSystem* pDst);
	void FrameAnimate(float elapsed);
	bool UpdateRenderModes(bool textures, bool lightmaps, bool onlyFirstLayer);
	// Data members not yet reconstructed.
};

class TLightHandle;
class TLightHandleDescriptor : public TRTTI
{
public:
	virtual TTypeInfoPrim GetTypeInfo() const;
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	virtual const char* GetTypeName();
};
class TLightDescriptor : public TLightHandleDescriptor
{
public:
	virtual TTypeInfoPrim GetTypeInfo() const;
	virtual bool IsTypeOf(TTypeInfoPrim aTypeInfo) const;
	virtual TTypeInfoPrim GetParentTypeInfo() const;
	virtual const char* GetTypeName();
	unsigned int type;
	unsigned int stdFlags;
	unsigned int dynFlags;
	unsigned int mix;
	unsigned char unk14[8]; // data (spot or parallel)
	TRGBA color;
	float intensity;
	TVector location;
	TVector direction;
	float range;
	unsigned int attenuation;
	unsigned char isDynamic;
	unsigned char bMoveable;
	unsigned int mask;
	TLightHandle* pHandle;
	int colormodHandle;
	unsigned int clf;
	void* pSpatialData[2];
	unsigned char dirty;
	unsigned char added;
	unsigned char isVolatile;
	unsigned int handle;
	int debugId;
	void* pAssociatedData;
};

class TLightHandle
{
public:
	bool valid;
	TLightHandleDescriptor* handle;
};

namespace TSceneLights
{
	void SceneLightsShutdown();
	void EndFrame();
	void CreateModifyLight(TLightHandleDescriptor*&, TLightDescriptor*, bool);
	void DeleteDynamicLight(TLightHandleDescriptor*&);
}

inline TMatrix4 InvertCameraMatrix(const TMatrix4& matrix)
{
	TMatrix4 result;
	result.rx.Set(matrix.rx.x, matrix.ry.x, matrix.rz.x);
	result.ry.Set(matrix.rx.y, matrix.ry.y, matrix.rz.y);
	result.rz.Set(matrix.rx.z, matrix.ry.z, matrix.rz.z);
	result.rx.w = result.ry.w = result.rz.w = 0.0f;
	result.rl.x = -(matrix.rx.x * matrix.rl.x + matrix.rx.y * matrix.rl.y + matrix.rx.z * matrix.rl.z);
	result.rl.y = -(matrix.ry.x * matrix.rl.x + matrix.ry.y * matrix.rl.y + matrix.ry.z * matrix.rl.z);
	result.rl.z = -(matrix.rz.x * matrix.rl.x + matrix.rz.y * matrix.rl.y + matrix.rz.z * matrix.rl.z);
	result.rl.w = 1.0f;
	return result;
}
#endif
