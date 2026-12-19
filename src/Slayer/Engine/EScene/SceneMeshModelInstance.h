#ifndef SCENEMESHMODELINSTANCE_H
#define SCENEMESHMODELINSTANCE_H
#include "EGlobalAnimKeys.h"
#include "GameAPIRender.h"
#include "StdRtti.h"
#include "StdFileName.h"
#include "StdIDString.h"
#include "TProperty.h"
#include "CBoneAnim.h"
class TEMMeshInst;
class TMMesh;
class TTrivialMeshRenderList;
class TMeshModel;
class TLightDescriptor;
class TCMeshStats;
class TFileName;
class TRLight;
class TBoundBox;
class TSkinnedData;
class TMeshModelInstance : public TRTTI
{
public:
	typedef void (*TDebugRender)(const TMatrix4*, int, TMeshModel*);
	PROPERTY_RTTI(TMeshModelInstance, TRTTI)

	TMeshModelInstance(TMeshModel* pTemplate);
	static void TemplatesStreamed(int iSegment);
	static void TemplateWasDeleted(TMeshModel* pTemplate);
	static TMeshModelInstance* s_pAll;

























	virtual void UpdateMesh(const TMatrix4& model2World, float);
	virtual bool Material_SetVis(const char*, bool);
	virtual void LightMesh(signed char mesh, int nLights, TLightDescriptor** dLights);
	virtual bool RenderMesh(signed char, const TMatrix4&, const TRGBA&, unsigned int, TDebugRender);
	virtual void RenderAsShadow(signed char, const TVector&, const TVector&, bool, bool, const TMatrix4&) {}
	virtual void RenderAsSimpleShadow(signed char, const TMatrix4&) {}
	virtual void RenderAsShadowGPU(signed char, const TVector&, const TVector&);
	virtual bool RenderTrivialMesh(signed char, const TMatrix4&, const TRGBA&, unsigned int, const TTrivialMeshRenderList*, TDebugRender);

	virtual bool IsAnimated();
	virtual TArray<TMatrix4>* GetTransformRender();

	virtual void SetScaleFactor(float) {}
	virtual float GetScaleFactor() { return 1.0f; }
	virtual void GetStats(signed char mesh, TCMeshStats& stats);


	virtual void TexturesConstruct(bool (*)(const TString&, TString&, const char*), TETexture* (*)(const TFileName&), TETexture* (*)(), bool (*)(TETexture*)) {}
	virtual ~TMeshModelInstance();



	virtual void SetBaseMesh(signed char mesh);
	virtual int QueryNumberOfMeshTemplate();
	virtual TMMesh* QueryMeshTemplate(int idx) const;


	virtual void UpdateCapeMesh() {}

	TMeshModelInstance* m_pNext;
	TMeshModelInstance* m_pPrev;
	short m_nMeshes;
	TEMMeshInst* m_pMeshes;
	TMeshModel* pTemplate;
	signed char m_baseMesh;
	TRGBA m_lightAmbient;
	TMatrix4 m_model2World;
};

class TMeshModelFullInstance : public TMeshModelInstance
{
public:


	PROPERTY_RTTI(TMeshModelFullInstance, TMeshModelInstance)
	TMeshModelFullInstance(TMeshModel* pTemplate);
	virtual void UpdateMesh(const TMatrix4& model2World, float);
	virtual bool Material_SetVis(const char*, bool);
	virtual void LightMesh(signed char mesh, int nLights, TLightDescriptor** dLights);
	virtual void RenderAsShadow(signed char, const TVector&, const TVector&, bool, bool, const TMatrix4&);
	virtual void RenderAsSimpleShadow(signed char, const TMatrix4&);
	virtual bool RenderTrivialMesh(signed char, const TMatrix4&, const TRGBA&, unsigned int, const TTrivialMeshRenderList*, TDebugRender);
	virtual void SetScaleFactor(float scale);
	virtual float GetScaleFactor();
	virtual void TexturesConstruct(bool (*)(const TString&, TString&, const char*), TETexture* (*)(const TFileName&), TETexture* (*)(), bool (*)(TETexture*));
	virtual ~TMeshModelFullInstance();
	virtual void RenderAsShadowGPU(signed char, const TVector&, const TVector&, unsigned int);
	bool RenderTrivialMeshAsNonInstancedMesh(signed char, const TMatrix4&, const TRGBA&, unsigned int, const TTrivialMeshRenderList*, TDebugRender);
	static void LightMeshComputation(const TVector&, TRGBA&, short&, TRLight*, int, TLightDescriptor**);
	TRLight m_dLights[4];
	short m_nLights;
	float m_scaleFactor;
	float m_updatedScale;
	int m_boundLightingHandle;
};

// DWARF: recorded in GameAPIMesh.cpp and SceneMeshModelInstance.cpp only; its users both reach this header.
class TCMeshStats
{
public:
	int nSrcTriangle;
	int nVertex;
	int nTriangle;
	int nBone;
};

class TStreamingStub_Mesh
{
public:
	class TSubMesh
	{
	public:
		unsigned short m_name;
		unsigned short m_nTriangle;
		unsigned short m_nMaterial;
		bool m_shadow;
		bool m_containsDistortionMaterial;
		unsigned short m_textureNameFirstIndex;
		unsigned short m_textureNameCount;
		TVectorP m_sphereCenter;
		float m_sphereRadius;
		TVectorP m_boundBoxMin;
		TVectorP m_boundBoxMax;
	};

	TMatrix4* m_pModelTransform;
	bool m_modelTransformIsIdentity;
	short m_associatedSegment;
	bool m_hasAlphaChannel;
	bool m_hasAlphaDescriptors;
	unsigned char m_nMesh;
	unsigned char m_nBone;
	bool m_rebindedMaterials;
	TStrTable m_stringTable;
	TSubMesh* m_dMesh;
	TStreamingStub_Mesh() : m_stringTable(512) {}
	void Initialize(TMeshModel* pSource, int iSegment);
	void Serialize(TArchive& archive);
	TIDString Mesh_Name(int iMesh) const;
	const char* Mesh_NameCharPtr(int iMesh) const;
	int Mesh_Polys(int iMesh) const;
	int Mesh_MatCount(int iMesh) const;
	void Mesh_BoundSphere(int iMesh, TVector& vector, float& radius) const;
	bool Mesh_IsShadow(int iMesh) const;
	bool Mesh_Distortion(int iMesh) const;
	const char* Mesh_TextureName(int iMesh, int iMaterial, const TMeshModel*) const;
};

class TCBoneAnim;
class TCBoundBoneAnim;
class TCBone;
class TCBanFile;
class TFacialAnimationBoneList;
class TTrivialMemoryPool;
class TMeshModel
{
public:
	TStreamingStub_Mesh m_basis;
	TFileName* m_pFileName;
	const char* m_pNameOnly;
	bool m_loaded;
	bool m_hasBoneAnimBindings;
	void* m_hAppData;
	int m_nMeshes;
	TMMesh** m_pMeshes;
	TSkinnedData* m_pSkinned;
	static bool s_baseLoadComplete;

	const char* Name() const { return m_pFileName ? m_pFileName->GetFilePath() : (m_pNameOnly ? m_pNameOnly : "?"); }
	TMeshModel();
	~TMeshModel();
	void _Stream_In(TArchive* pArchive, const TFileName* filename, TTrivialMemoryPool* pMemoryPool);
	void _Stream_Out(bool unloadFromMemory);
	bool Loaded() const;
	TMeshModelInstance* CreateRenderableData(unsigned int key, bool IsSimpleMesh) const;
	bool TexturesConstruct(const TString&, TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)(), bool (*callback_ReleaseTexture)(TETexture*));
	void TexturesRelease();
	void MergeBoneAnim(TCBoneAnim* pTree, short idx, bool fHash);
	void MergeBoneAnimList(TCBoneAnim** dAnim, int nAnim);
	static void* SerializeInBanFile(const TFileName&, TArchive& archive);
	short BindAdditionalBoneAnim(TCBoneAnim* pAnim, bool bCinematic);
	TCBanFile* PreBindBoneAnims(int nBoneAnims, TCBoneAnim** pAnims, const TArray<const char*>& dPackages, int nNames, const char** pNames, const TArray<const char*>* dOverloadDir, float verticalOffset, bool forceBindZero);
	void SetAllowableNumAnims(int count, bool fHash);
	void BindBoneAnims(int nBoneAnims, TCBoneAnim** pAnims, TCBanFile* pBanFile);
	void InitFromMeshData(TMMesh** pMeshes, int nMeshes, bool skinned);
	void InitFacialBoneList();
	static TMeshModel* CreateFromStub(TArchive& archive, const TFileName&, const char* pNameOnly);
	static TMeshModel* Create(TArchive& archive, const TFileName& filename, int iSegment);
	bool UsesBones() const;
	int QueryMeshCount() const;
	TMMesh* QueryMesh(int idx) const;
	int QueryBoneCount() const;
	TCBone* QueryBone(int idx) const;
	bool QueryBoneIndex(const TIDString& pName, short& index) const;
	TFacialAnimationBoneList* QueryFacialBoneList();
	bool QueryAnimIndex(const char* pName, short& index) const;
	int QueryBoneAnimCount() const;
	TCBoneAnim* QueryBoneAnim(int idx) const;
	void ClearBoneAnims();
	TCBoundBoneAnim* QueryBoundBoneAnim(int idx) const;
	void SetBANFile(TCBanFile* pFile);
	bool QueryLocalBoundingBox(int iMesh, TBoundBox& box) const;
	bool QueryLocalBoundingSphere(int iMesh, TVector& center, float& radius) const;
	void BindNewAnim(TCBoneAnim* pAnim);
};
class TEMMeshInst
{
public:
	TVectorP m_boundSphereCenter;
	float m_boundSphereRadius;
	TMeshModel* m_pTemplate;
	struct TCustomized
	{
		TEMMeshInst* m_pLinkRenderNext;
		unsigned int materialVisibility;
		TArray<TMaterial*> m_dModifiedMaterial;
		TETexture** m_dModifiedTexture;

		TCustomized()
		{
			materialVisibility = ~0u;
			m_dModifiedTexture = 0;
			m_pLinkRenderNext = 0;
		}

		~TCustomized()
		{
			delete[] m_dModifiedTexture;
		}
	};

	TCustomized* m_pCustomized;
	short m_indexMesh;
	bool m_hasModifiedTexture;

	TCustomized* GetCustomized()
	{
		if (!m_pCustomized)
			m_pCustomized = new TCustomized;
		return m_pCustomized;
	}

	TEMMeshInst* GetLinkRenderNext()
	{
		return m_pCustomized ? GetCustomized()->m_pLinkRenderNext : 0;
	}

	TMMesh* Template();
	void TemplateWasStreamed();
	TMaterial* GetCustomizedMaterial(int index);
	unsigned char IsThereACustomizedMaterial(int index);
	void TexturesRelease();
	unsigned char TexturesConstruct(bool (*callback_ModifyTextureName)(const TString&, TString&, const char*), TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)());
	static void GenerateTexturePath(TFileName& output, const TString& inputPath, const TFileName& meshFilePath, bool);
	void Set(const TMeshModel* pModel, short iMesh);
	~TEMMeshInst();
	TEMMeshInst();
};



#include "StdMathQuat.h"

#include "StdHierarchy.h"

class TCBone : public THierarchy<TCBone>
{
public:
	TMatrix4* pBaseTMInverse;
	TVector baseRelPosition;
	TQuat baseRelRotation;
	TIDString pNodeName;
	short id;
	short nMeshes;
	TMeshModel* pOwner;
	TCBone()
	{
		nMeshes = 0;
		pParent = 0;
		pOwner = 0;
	}
	~TCBone() {}
	TCBoneNodeAnim* GetBoneNodeAnim(short anim);
	void FindBoneToModelTMsRecursiveFast(short animIndex, short frame, TMatrix4& parentTM, TArray<TMatrix4>& boneTMs, TArray<TBoneRotKeyFrameSearch>& dRotSearch, TArray<TBoneTranKeyFrameSearch>& dTranSearch);
	static TCBone* DefineFromBaseMesh(TMeshModel* pOwner, TMMesh* pMesh, int srcBoneIdx, TArray<TCBone*>& dBone, const TMatrix4& parentTMInverse);
};

class TBoneUpdateContext;

class TCIBone : public THierarchy<TCIBone>
{
public:
	TQuat rotSrc;
	TQuat rotCur;
	TQuat rotDst;
	TVector transSrc;
	TVector transCur;
	TVector transDst;
	TBoneRotKeyFrameSearch m_rotSearch;
	TBoneTranKeyFrameSearch m_tranSearch;
	class TCAnimElapsedState* pTimeState;
	TCBone* pTemplateBone;
	unsigned int m_LastUpdate;
	float tweenVal;
	TCBoneRotType rotationType;
	TMatrix4* rotationTM;
	bool m_bCurrentChanged;
	bool m_interpLocked;
	class TStackEntry
	{
	public:
		TCIBone* pParent;
		TCIBone* pThis;
		TCIBone* pProcessChild;
		TMatrix4* parentTM;
		TMatrix4 thisBoneTM;

		TStackEntry() {}
	};
	const TIDString& GetName() const { return pTemplateBone->pNodeName; }
	short GetID() const { return pTemplateBone->id; }
	TCIBone();
	virtual ~TCIBone();
	static void DefineHierarchy(const TCBone* pBone, TCIBone* bones);
	static void UpdateBoneAnimation(int NumberOfBones, TCIBone* pRoot);
	static void UpdateBoneMatrix(TCIBone* pBoneToUpdate, TMatrix4* pBoneMatrices, const TMatrix4& parent, bool bCalcingRenderMatrices, const TMatrix4& modelToWhateverTM, const TMatrix4& worldToCameraTM, const TMatrix4* scaleTM, unsigned int UpdateCount);
	static void UpdateMatrices(int, TCIBone* pRoot, TMatrix4* pBoneMatrices, const TMatrix4& parent, bool bCalcingRenderMatrices, const TMatrix4& modelToWhateverTM, const TMatrix4& worldToCameraTM, const TMatrix4* scaleTM, unsigned int UpdateCount);
	void UpdateCustomBoneData(const TBoneUpdateContext& context);
	void SetDst();
	static TCAnimElapsedState* s_dDirtyAnim[16];
	static int s_nDirtyAnim;
};






class TCIBoneTreeAnimKeys
{
public:
	TRTKey cur;
	TRTKey curKey;
	TRTKey nextKey;
};

class TCharTMUpdate;
class TCinematicData;
class TCineCameraNode;
class TAnimKeyData;
class TFacialAnimation;
class TCIBoneRootAnim
{
public:
	TCIBoneTreeAnimKeys m_originKeys;
	TCIBoneTreeAnimKeys m_rootKeys;
	TBoundHeightKeyFrameSearch m_boundBoneValSearch;
	TCIBoneRootAnim();
	TBoneRotKeyFrameSearch m_boundRootRotSearch;
	TBoneTranKeyFrameSearch m_boundRootTranSearch;
	TBoneRotKeyFrameSearch m_boundOriginRotSearch;
	TBoneTranKeyFrameSearch m_boundOriginTranSearch;
	int m_priority;
	bool m_bUseRootRel;
	TCIBoneTreeAnimKeys* m_attachedKeys[6];
	virtual ~TCIBoneRootAnim();
	unsigned int m_tmodeTrans;
	unsigned int m_tmodeRot;
	TCBoundBoneAnim* m_pTemplateBoundBoneAnim;

	void FreezeSrc();
	void Init(TCBoundBoneAnim* pTemplateAnim, const TCAnimTime& time, int priority, bool bUseRootRel);
	void Transition(TCBoundBoneAnim* pTemplateAnim, const TCAnimTime& time, TCharTMUpdate* pUpdate);
	void SetDst(const TCAnimTime& tickTimeIn, unsigned int loop, TCharTMUpdate* pUpdate);
	TVector GetOriginTranFast(short tickTime);
	TQuat GetOriginRotFast(short tickTime);
	TVector GetRootTranFast(short tickTime);
	TQuat GetRootRotFast(short tickTime);
	void Interp(float t);
	// Inline helper: retail expands it on one row in the ctor, Init and Transition. No name survives; it is
	// named after the SetCurrAnim of the searches it forwards to (param pNew as theirs is recorded).
	void SetCurrAnim(TCBoundBoneAnim* pNew)
	{
		m_pTemplateBoundBoneAnim = pNew;
		if (pNew == 0)
		{
			m_boundBoneValSearch.SetCurrAnim(0);
			m_boundRootRotSearch.SetCurrAnim(0);
			m_boundRootTranSearch.SetCurrAnim(0);
			m_boundOriginRotSearch.SetCurrAnim(0);
			m_boundOriginTranSearch.SetCurrAnim(0);
		}
		else
		{
			m_boundBoneValSearch.SetCurrAnim(pNew);
			m_boundBoneValSearch.Reset();
			m_boundRootRotSearch.SetCurrAnim(pNew->pTemplateAnim->GetBone(1));
			m_boundRootRotSearch.Reset();
			m_boundRootTranSearch.SetCurrAnim(pNew->pTemplateAnim->GetBone(1));
			m_boundRootTranSearch.Reset();
			m_boundOriginRotSearch.SetCurrAnim(pNew->pTemplateAnim->GetBone(0));
			m_boundOriginRotSearch.Reset();
			m_boundOriginTranSearch.SetCurrAnim(pNew->pTemplateAnim->GetBone(0));
			m_boundOriginTranSearch.Reset();
		}
	}
};

class TBoneSnapshot
{
public:
	TVector transCur;
	TQuat rotCur;
};

#include "StdAnimationTypes.h"

#include "ESMModelAnimInst.h"

class TAnimKeyframeQueryData;

class TBoneAnimInterface
{
public:
	virtual void System_GetAnims(const TArray<const char*>&, const TArray<const char*>&, const TArray<bool>*, TArray<const void*>&, TArray<const char*>&, bool) = 0;
	virtual unsigned char System_GetAnim(int, const void* const*, const char*, short&) = 0;
	virtual char* System_GetAnimName(const void*) = 0;
	virtual char* System_GetAnimName(void*, short) = 0;
	virtual char* System_GetAnimPackage(const void*) = 0;
	virtual char* System_GetAnimTransMode(const void*, unsigned int&) = 0;
	virtual void System_GetAnimStats(const void*, int, int&) = 0;
	virtual void System_GetAnimStats(void*, short, int, int&) = 0;
	virtual int System_GetAnimBoneCount(const void*) = 0;
	virtual TIDString& System_GetAnimBoneName(const void*, int) = 0;
	virtual void System_FlagAnimForZeroTranslationDuringTween(const void*) = 0;
	virtual void System_SetCharScriptName(const char*) = 0;
	virtual void Model_ForceZeroBinding(void*) = 0;
	virtual unsigned char Model_LockBones(void*, bool) = 0;
	virtual unsigned char Model_GetPrimaryAnimData(void*, short&, TString&, TCAnimTime&) = 0;
	virtual void Model_LogAnimState(void*) = 0;
	virtual unsigned char Model_GetAHOWorldTM(void*, short, TMatrix4*) = 0;
	virtual unsigned char Model_GetAHORenderData(void*, short, unsigned short&, TVectorP**, unsigned short&, unsigned short**) = 0;
	virtual void* Model_GetUniqueModelHandle(void*) = 0;
	virtual short Model_BindAnim(void*, TCBoneAnim*, bool) = 0;
	virtual unsigned char Model_GetAnimOriginTM(void*, TMatrix4&, short, unsigned int) = 0;
	virtual void Model_GetAnimRootTM(void*, TMatrix4&, unsigned int) = 0;
	virtual unsigned char Model_GetAnimRootTM(void*, short, TMatrix4&, unsigned int) = 0;
	virtual void Model_BindAnims(void*, int, const void**, const TArray<const char*>&, TArray<const char*>*, TArray<const char*>*, float) = 0;
	virtual void Model_Rebind(void*, bool) = 0;
	virtual unsigned char Model_GetAnims(void*, TArray<const void*>&) = 0;
	virtual void Model_FreeAnims(void*) = 0;
	virtual unsigned char Model_GetAnim(void*, const char*, short&) = 0;
	virtual void Model_GetAnimStats(void*, short, int, int&) = 0;
	virtual void Model_GetNumBones(void*, int&) = 0;
	virtual TMatrix4& Model_GetBoneMatrix(void*, short) = 0;
	virtual TMatrix4* Model_GetModelToBoneMatrix(void*, short) = 0;
	virtual unsigned char Model_GetKeyframeInformation(void*, short, short, float, TAnimKeyframeQueryData&) = 0;
	virtual void Model_GetBoneMatrices(void*, TMatrix4*&, bool) = 0;
	virtual void Model_GetBoneRenderMatrices(void*, TMatrix4*&) = 0;
	virtual void Model_GetRender2World(void*, TMatrix4&) = 0;
	virtual void Model_SetAlternateTransformRenderMatrices(void*, const TArray<TMatrix4>*) = 0;
	virtual void Model_GetBoneParents(void*, int*&) = 0;
	virtual TIDString Model_GetBoneName(void*, short) = 0;
	virtual unsigned char Model_GetBone(void*, const TIDString&, short&) = 0;
	virtual void Model_ManipulateRootAnims(void*, short, const TCAnimTime&, int, int, bool) = 0;
	virtual void Model_GetBoneKeyframeMatrix(void*, short, TMatrix4&) = 0;
	virtual void Model_ConvertBoneWorldSpaceToSlayerWorldSpace(void*, short, TMatrix4&) = 0;
	virtual void Model_StopRootAnim(void*, int) = 0;
	virtual void Model_SetBonesStatic(void*, bool) = 0;
	virtual void Model_TransformModelSpaceToWorld(void*, TVector*, TVector*, const TVector*, const TVector*, short&) = 0;
	virtual int Model_GetNumberOfBonesUpdated(void*) = 0;
	virtual void Root_Init(void*, short, const TCAnimTime&) = 0;
	virtual void Root_GetTotalTranslation(void*, short, TVector&, const TCAnimTime&) = 0;
	virtual bool Root_GetAttached(void*, int, TMatrix4&, bool, float) = 0;
	virtual void Root_SetAnim(void*, short, const TCAnimTime&, TCharTMUpdate&) = 0;
	virtual void Root_SetDst(void*, const TCAnimTime&, unsigned int, TCharTMUpdate&, int) = 0;
	virtual void Root_Interp(void*, float) = 0;
	virtual void Bone_GetParent(void*, short, short&) = 0;
	virtual void Bone_GetFirstChild(void*, short, short&) = 0;
	virtual void Bone_GetSibling(void*, short, short&) = 0;
	virtual void Bone_GetChildren(void*, short, TArray<short>&) = 0;
	virtual void Bone_SetAnim(void*, short, TCAnimElapsedState*, bool) = 0;
	virtual void Bone_LockInterp(void*, short, TCAnimElapsedState*) = 0;
	virtual unsigned char FacialAnimation_IsValid(void*) = 0;
	virtual TFacialAnimation* FacialAnimation_Init(void*, const char*, const char*, const char*, const char*) = 0;
	virtual TFacialAnimation* FacialAnimation_Get(void*) = 0;
	virtual void FacialAnimation_InformAnimTrans(void*) = 0;
	virtual TCinematicData Stream_Query(const TFileName&, bool) = 0;
	virtual unsigned char Stream_Begin(TCinematicData&) = 0;
	virtual unsigned char Stream_End(TCinematicData&, void*) = 0;
	virtual unsigned char Stream_Bind(TCinematicData&, int, void*, void*) = 0;
	virtual unsigned char Stream_SetBlock(TCinematicData&, int) = 0;
	virtual unsigned char Stream_GetCameraNode(TCinematicData&, TCineCameraNode&, unsigned short, int) = 0;
	virtual unsigned char Stream_SetAnimState(TCinematicData&, int, void*, unsigned short, float) = 0;
	virtual unsigned char Stream_GetRootPos(TCinematicData&, int, TMatrix4&, unsigned short, float) = 0;
	virtual unsigned char Stream_GetStartRootPos(TCinematicData&, int, TMatrix4&) = 0;
	virtual unsigned char Stream_GetEndRootPos(TCinematicData&, int, TMatrix4&) = 0;
	virtual unsigned char Stream_GetPositionOffset(TCinematicData&, int, TVector&) = 0;
	virtual unsigned char Stream_GetOriginTran(TCinematicData&, int, unsigned short, TVector&) = 0;
	virtual void BonesBatchInterpolate(void*, float) = 0;
	virtual void BonesBatchSetDst(void*, const TCAnimTime&, unsigned char*) = 0;
	virtual TAnimKeyData* Anim_GetKeyData(TCBoneAnim*) = 0;
};

class TSceneBoneAnimImp : public TBoneAnimInterface
{
public:
	void RemoveModel(unsigned int key);
	void UpdateModel(unsigned int key, TMeshModel* pTemplateModel, TMeshAnimModelInstance* pModel);
	void* GetModel(unsigned int key);
	void AddModel(unsigned int key, TMeshModel* pTemplateModel, TMeshAnimModelInstance* pModel); // Package and model tables not yet reconstructed.
};

#include "StdHashString.h"

class TCBanFile;
// DWARF: recorded in IDaVinciGameShell.cpp; SceneMeshModel.cpp deletes it inline.
class TFacialAnimationBoneList
{
public:
	TArray<short> m_dGroup[4];
	TArray<short> m_dMapToAnimData[4];
};
class TSkinnedData
{
public:
	TArray<TCBone*> m_dBone; // DWARF: element type not recorded
	THashString<short, 83>* m_pAnimHash; // DWARF: template arguments not recorded; SceneMeshModel.cpp's THashString<short, 83> instances give them
	THashAllocator<short>* m_pAnimHashNode; // DWARF: template arguments not recorded
	TArray<TIDString> m_BoneNames; // DWARF: element type not recorded
	TArray<TCBoneAnim*> dBoneAnims; // DWARF: element type not recorded
	TArray<TCBoundBoneAnim*> dBoundBoneAnims; // DWARF: element type not recorded
	TArray<unsigned char*> m_dSkeletonMappingRawData; // DWARF: element type not recorded
	TArray<unsigned char> m_dAnim_IndexSkeletonRemap; // DWARF: element type not recorded
	TCBanFile* m_pBanFile;
	TFacialAnimationBoneList* m_pFacialBoneList;

	TSkinnedData()
	{
		m_pAnimHash = 0;
		m_pAnimHashNode = 0;
		m_pBanFile = 0;
		m_pFacialBoneList = 0;
	}
};

#endif
