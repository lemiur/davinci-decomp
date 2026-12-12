#ifndef IFXGROUP_H
#define IFXGROUP_H

#include "StdDynArray.h"
#include "StdString.h"

class TArchive;
class TFileName;
class TFXEventMapper;
class IFXGroup;

enum EParticleFadeDistance { PARTICLE_FADE_DEFAULT = 1 };

class TFXGroupTemplate
{
public:
	TFXGroupTemplate()
	{
		m_nRenderMode = 1;
		m_fBoundingRadius = 0.0f;
		m_bTickOffScreen = false;
		m_nFadeDistance = PARTICLE_FADE_DEFAULT;
		m_flgFlags = 0;
		m_flgOptions = 0;
		m_fCamPullPercentage = 0.05f;
	}
	~TFXGroupTemplate();
	void Clear();
	TFXEventMapper* GetEventMapper(int nIndex);
	int GetEventMapperCount();
	void BindMappersToParents();
	int FindParentMesh(const TString& name) const;
	bool Serialize(TArchive& aArchive, TString& strError);
	static void* ResourceSerialize(TArchive& aArchive, int, const TFileName&);
	static void ResourceFree(void* pData);
	static void Setup();

	TString m_strName;
	TArray<TFXEventMapper*> m_dEventArray;
	int m_nRenderMode;
	EParticleFadeDistance m_nFadeDistance;
	float m_fBoundingRadius;
	bool m_bTickOffScreen;
	float m_fCamPullPercentage;
	int m_flgFlags;
	int m_flgOptions;
};


#include "IGroupEntity.h"
#include "ILensFlare.h"
#include "TFXInstance.h"

class TGMAttachment;

enum EParticleRenderConstraint { PARTICLE_RENDER_DEFAULT, PARTICLE_RENDER_GLOW, PARTICLE_RENDER_OVERLAY };
enum EParticleAttachType { PARTICLE_ATTACH_WORLD = 1, PARTICLE_ATTACH_MESH = 2, PARTICLE_ATTACH_BONE = 3, PARTICLE_ATTACH_ATTACHMENT = 5, PARTICLE_ATTACH_CHUNKS = 6 };
enum EParticleEventMsg { PARTICLE_EVENT_RESET = 1, PARTICLE_EVENT_INIT = 2, PARTICLE_EVENT_TRIGGER = 4, PARTICLE_EVENT_UNTRIGGER = 5 };

// Event data and mapper layouts have no recorded inline header.
class TFXEvent
{
public:
	TFXEvent(EParticleEventMsg msg) : m_msg(msg) {}
	EParticleEventMsg m_msg;
	int m_subMsg;
	TVector m_point;
	TVector m_normal;
};

class TFXEventMap
{
public:
	int m_nMsg;
	unsigned int m_nSubMsg;
	float m_fTime;
};

class TFXEventMapper
{
public:
	char m_pszEventLayerName[16];
	TMatrix4 m_tmOffset;
	TVector m_vRotation;
	float m_fScale;
	TString m_strTemplateName;
	TFXType m_aTemplateType;
	TFXEventMap m_Start;
	TFXEventMap m_Stop;
	TFXEventMap m_Drop;
	TFXTemplate* m_pTemplate;
	TString m_strParentMesh;
	int m_nParentIndex;
	bool m_bHasOffset;
	// inferred vptr +0xa0
	virtual ~TFXEventMapper();
	// gap (possible padding) +0xa4..+0xb0
	bool Serialize(TArchive& aArchive);
	bool UpdateOffset();
	TFXEventMapper();
};

class TParticleSeriesCallbackData
{
public:
	int m_i;
	float m_f;
	void* m_pAppData;
};






















// These static interfaces have no recorded header. IFXGroup owns the dynamic instance list.
class TFXEffectsInstanceManager
{
public:
	static TFXInstance* AllocDynamicInstance(TFXTemplate* pTemplate);
	static TFXInstance* FreeDynamicInstance(TFXInstance* pInstance);
};

class TModulatorManager
{
public:
	static void SetProgrammableModulator(int nProgramModIndex, float fValue);
};


class IFXGroup : public IGroupEntity
{
public:
	PROPERTY_RTTI(IFXGroup, IGroupEntity) virtual bool IsEditorType() const { return false; }
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IFXGroup();
	virtual bool Init();
	virtual void Ghost();
	virtual void UnGhost();
	virtual void Event_Sleep();
	virtual void Event_Wake();
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	virtual void PostRender(const TGRenderParams&);
	virtual void Mtx_SetWorld(const TMatrix4& input);
	virtual bool Render_Init(TRenderGameData* pData);
	virtual void Reset();
	TString m_strGroupName;
	TFXGroupTemplate* m_paGroup;
	TIDString m_id;
	TArray<TFXInstance*> m_dInstanceArray;
	unsigned int m_bitInstanceState;
	bool m_bEnabled;
	bool m_boundWarningIssued;
	float m_Age;
	float m_OldAge;
	short m_nBoneIndex;
	bool m_bBoneOrientation;
	TGMMesh* m_pMesh;
	int m_nObjectID;
	TMatrix4 m_tmRotation;
	TVector m_vOffsetPos;
	EParticleEventMsg m_aState;
	bool m_bAxisRender;
	float m_fAxisSize;
	bool m_bDebugSphere;
	bool m_bPlaced;
	EParticleAttachType m_aAttachmentType;
	bool m_bHasLivingParticles;
	float m_fGroupScale;
	unsigned char unk2FC[12]; // m_dChunkArray, TArray element type unknown
	unsigned char unk308[12]; // m_dEmissionArray, TArray element type unknown
	float m_fProgramMod[4];
	bool (*m_seriesCallback)(TMatrix4*&, int&, IFXGroup*, TParticleSeriesCallbackData&);
	TParticleSeriesCallbackData m_seriesCallbackData;
	TMatrix4* m_pMatrixSeries;
	int m_numMatrices;
	int m_attachmentObjectId;
	TGMMesh* m_pAttachmentSafetyMesh;
	TGMAttachment* m_pInternalAttachmentPtr;
	TString m_ownerNameDebug;
	bool m_bRenderAlways;
	float m_fGroupAlphaMultiplier;
	float m_fGroupAlphaAdd;
	bool m_skipMatrixSeriesCallback;
	bool m_alwaysTickOffscreen;
	unsigned char m_nRenderGroupOverride;
	TRenderDataBoundSphere m_boundSphere;
	void SetOffset(const TMatrix4& tmOffset);
	bool Update_DynamicInstance(TFXInstance* pInstance, TFXEventMapper* pMapper);
	void Attach_Attachment(int nObjectID, const TIDString& strAttachmentName);
	void Attach_Bone(int nObjectID, short nBoneIndex, bool bBoneOrientation);
	bool CacheTemplatesAndInstantiateInstances();
	void SetAbsPosition(const TMatrix4& pos);
	void SetAbsPosition(const TVector& pos);
	void UpdateGroupPosition();
	void UpdatePosition(const TMatrix4& mat);
	void UpdatePosition(const TVector& pos);
	bool IsActive();
	static bool PreCache(const char* pszFilename, const TIDString&);
	static IFXGroup* Alloc(const char* pszFilename, const TIDString& pID);
	int DoTick(float fElapsed);
	void Render_UpdateAttachmentBoundSphere();
	bool SetupMatrixSeries(const TGRenderParams& params);
	void SetMatrixSeries(TMatrix4* pMatrixList, int numMatrices);
	void SetSleeper(bool bCanSleep);
	void Instance_Restore();
	void ClearInstances();
	void Instance_Release();
	IFXGroup();














































	virtual void Enable(bool bEnabled) { m_bEnabled = bEnabled; }
	virtual bool IsEnabled() { return true; } // QUIRK: returns 1 even after Enable(false).
	virtual void EnableGlow(bool bGlow);
	virtual void EnableOverlay(bool bOverlay);
	virtual void RenderConstraints(EParticleRenderConstraint aConstraint);
	virtual void SendEvent(const TFXEvent& aEvent);
	virtual bool SetGroupTemplate(TFXGroupTemplate* pGroup);




























	virtual TFXGroupTemplate* GetGroupTemplate() { return m_paGroup; }
};

#endif
