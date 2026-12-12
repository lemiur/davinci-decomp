#ifndef GMMESH_H
#define GMMESH_H
#include "TProperty.h"
#include "GMMeshSpec.h"
#include "ILensFlare.h" // TRenderDataBoundSphere
#include "GMAttachment.h"
class TMeshModelInterface;
class TBoundBox;
class TLightingDesc;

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
	unsigned char unk2C[8]; // m_texnameCallback, m_pProperties
	TArray<TGMAttachment*> m_dAttachment;
	char* m_ginFileOverride;
	signed char m_baseMesh;
	// Later members, starting with m_IsSimpleMesh, not yet reconstructed.





















































	PROPERTY_RTTI(TGMMesh, TRTTI)
	virtual ~TGMMesh();
	virtual void CoreLight(signed char mesh, int nLight, const unsigned int* dLight);
	virtual void CoreLight(signed char mesh, TArray<unsigned int>& dLight, bool removeDeleted);
	virtual void Update_Base(const TMatrix4& modelToWorld, float elapsed, float scale);
	virtual void Update_BoundSphereOnly(const TMatrix4& modelToWorld, float scale);
	virtual void Light_Base(int nLights, unsigned int* pLights, float rElapsed);
	virtual void Light_FromDesc(TLightingDesc* pDesc, float rElapsed, bool bRenderedLastFrame);
	virtual void Render_Base(unsigned int flags, const TRGBA& ambient, bool applyTwoPassAlpha, float scale);






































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
#endif
