#ifndef GMMESH_H
#define GMMESH_H
#include "TProperty.h"
#include "GMMeshSpec.h"
#include "ILensFlare.h" // TRenderDataBoundSphere
#include "GMAttachment.h"
#include "StdLightTypes.h" // TLightFader
class TMeshModelInterface; class TMeshProperties; class TMeshAttachmentInfo; class TGAAnimState; class TLightDescriptor;
class TBoundBox;
class TLightingDesc;
class TMeshPrecache;
#include "StdGlobalMeshProperties.h" // TMeshBoundInfo
class TGMMesh : public TRTTI
{
public:
	TGMMesh* m_pNextToDestroy;
	TGMMesh* m_pManagerNext;
	int m_managerData;
	TRenderDataBoundSphere m_boundSphere;
	TMeshModelInterface* m_IF;
	void* m_resource;
	void* m_hAnim;
	unsigned char (*m_texnameCallback)(...); // +0x2c
	TMeshProperties* m_pProperties; // +0x30
	TArray<TGMAttachment*> m_dAttachment; // +0x34
	char* m_ginFileOverride; // +0x40
	signed char m_baseMesh; // +0x44
	unsigned char m_IsSimpleMesh; // +0x45
	unsigned char m_acceptDefaultGin; // +0x46
	unsigned char m_nofailMessage; // +0x47
	unsigned char m_anySuitable; // +0x48
	unsigned char m_useFixedDirectionLight; // +0x49
	unsigned char m_IsHoloGraph; // +0x4a
	unsigned char m_meshGlow; // +0x4b
	TLightFader m_dFader[4]; // +0x4c <array@2379e>, 0x50 bytes
	TLightDescriptor* m_dFaderVolatile[4]; // +0x9c <array@23cda>, 0x10 bytes
	short m_nFader; // +0xac
	short m_nMaxApplyLight; // +0xae
	float m_dynamicLightIntensityFactor; // +0xb0
	TArray<int> m_capsuleInfoFiles; // +0xb4 DWARF: element type not recorded
	TArray<int> m_dTraceEntry; // +0xc0 DWARF: element type not recorded
	unsigned char m_initialized; // +0xcc
	unsigned char m_fFirstLightPass; // +0xcd
	float m_scaleCache; // +0xd0
	TMeshBoundInfo* m_pBoundInfo; // +0xd4
	TMeshAttachmentInfo* m_pAttachmentInfo; // +0xd8
	TArray<int> m_meshCapsuleInfoList; // +0xdc DWARF: element type not recorded
	TArray<int> m_meshCapsules; // +0xe8 DWARF: element type not recorded
	TArray<const TMeshBoundInfo::TBound*> m_meshBounds; // +0xf4 evidence: IMesh::GetMeshBound binds this as TArray<const TMeshBoundInfo::TBound*>&
	static TRGB m_meshGlowColor;
	static TColor s_holoGraphColor;
	static void SetGlowParams(const TRGB& color);
	static void SetHoloGraphColor(unsigned char r, unsigned char g, unsigned char b);
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	static TLightDescriptor* (*s_verifyLight)(unsigned int);
	static bool (*s_collisionTrace)(const TVector&, const TVector&);
	static float s_collisionTraceDelay;
	static unsigned char s_noFaders;
	static TVector m_fixedLight_localSpaceDirection;
	static TRGB m_fixedLight_color;
	static void SetLightVerificationRoutine(TLightDescriptor* (*verify)(unsigned int));
	static void SetCollisionTraceRoutine(bool (*trace)(const TVector&, const TVector&));
	static void SetCollisionTraceDelay(float delayBetweenTraces);
	static TMeshPrecache Precache(const TFileName& fileName, bool (*callback)(const TString&, TString&, const char*));
	static void Uncache(TMeshPrecache& data);
	PROPERTY_RTTI(TGMMesh, TRTTI)
	TGMMesh();
	virtual ~TGMMesh();
	virtual void CoreLight(signed char mesh, int nLight, const unsigned int* dLight);
	virtual void CoreLight(signed char mesh, TArray<unsigned int>& dLight, bool removeDeleted);
	virtual void Update_Base(const TMatrix4& modelToWorld, float elapsed, float scale);
	virtual void Update_BoundSphereOnly(const TMatrix4& modelToWorld, float scale);
	virtual void Light_Base(int nLights, unsigned int* pLights, float rElapsed);
	virtual void Light_FromDesc(TLightingDesc* pDesc, float rElapsed, bool bRenderedLastFrame);
	virtual void Render_Base(unsigned int flags, const TRGBA& ambient, bool applyTwoPassAlpha, float scale);
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	//
	virtual bool GetAnimationName(TString&, bool&) const { return false; }
	virtual void ChangeMesh(const TIDString& name);
	virtual void GetLocalBounds(signed char mesh, TBoundBox& bbLocal);
	virtual void ResetIntoNewLevel();
	virtual bool Load(const TGMMeshSpec& spec, bool, bool, bool);
	virtual void TrashBones();
	virtual void AllocateBones();
	virtual TVector GetMeshOrigin();
	virtual bool GetLightList(TArray<unsigned int>& dList);
	virtual void LightingFlush();
	virtual bool Unload();
	virtual void VerifyFaders();
	virtual void UpdateFaders(int nSrcLight, unsigned int* dSrcLight, float rElapsed);
	virtual void ApplyFaders(bool fApply);
	virtual void RenderPass(unsigned int flags, const TRGBA& ambient, bool applyTwoPassAlpha);
	virtual void RenderPassAdditive(unsigned int flags, const TRGBA& ambient);
};

class TGMAnimMesh : public TGMMesh
{
public:
	TGAAnimState* m_pAnimState; // +0x100
	int m_baseAnimNameLength; // +0x104
	TArray<int> m_dAnim_Action; // +0x108 DWARF: element type not recorded
	TArray<int> m_dAnimName_Action; // +0x114 DWARF: element type not recorded
	unsigned char m_animBound; // +0x120
	unsigned char m_bAnimLoop; // +0x121
	unsigned char m_fAutoBindAnims; // +0x122
	float m_fAnimTime; // +0x124
	float m_fAnimSpeed; // +0x128
	int m_iAnimLen; // +0x12c
	short m_playingAnim; // +0x130
	float m_lastScale; // +0x134
	float m_stdTween; // +0x138
	float m_fullTween; // +0x13c
	unsigned char m_bSetTweenDestinations; // +0x140
	unsigned char m_bonesLocked; // +0x141
	unsigned char m_abortOnMissingAnims; // +0x142
	unsigned char m_inCinematicSuspendAnim; // +0x143
	void* m_playedAnim; // +0x144
	TString m_playedName; // +0x148
	unsigned char m_playedLooping; // +0x14c
};

#endif
