#ifndef STDGLOBALPARTICLEINTERFACE_H
#define STDGLOBALPARTICLEINTERFACE_H

class TMatrix4; class TVector; class TString; class IInstance; class TLensFlare; class TPolyRenderer_Implement;
class TFXTemplate; class TFXGroupTemplate; class TParticleRenderAttributes; struct TParticleSynthBasic_Base;
template <class T> class TArray;

// TFXType -- The kinds of effect template: particle, mesh and strip effects.
enum TFXType
{
	FXNONE,
	FXPARTICLE,
	FXMESH,
	FXSTRIP,
	FXTOTAL
};













































































































































































































































// TParticleSynthInterface -- The engine services the particle system uses: textures, effect templates,
// particle rendering and mesh emitters. The engine sets it in IStandard->base.pIF->pParticleSynth.
// Texture, template and mesh handles are opaque.

class TParticleSynthInterface
{
public:
	virtual ~TParticleSynthInterface() {}
	virtual void* Texture_Precache(const char* pszTextureName, bool bUseDefault) = 0;
	virtual void Texture_Uncache(const char* pszTextureName) = 0;
	virtual void Texture_Lock() = 0;
	virtual void Texture_Unlock() = 0;
	virtual int Texture_FrameCount(void* hndTexture) = 0;
	virtual void Texture_GetSize(void* hndTexture, int& nWidth, int& nHeight) = 0;

	virtual int Render(const TParticleSynthBasic_Base* pList, const TParticleRenderAttributes& attributes, IInstance* piInstance,
		const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, bool bWireframe) = 0;

	virtual TFXGroupTemplate* Group_Lock(const char* pszGroupName) = 0;
	virtual TFXTemplate* Template_Lock(const char* pszTemplateName, TFXType aTemplateType) = 0;




	virtual bool Template_Exists(const char* pszTemplateName) { return false; }
	virtual void RenderEmitterGeometry(int nEmitterShape, unsigned int flgFlags, const TVector& vDimensions,
		const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject) = 0;

	virtual void BeginRendering() {}
	virtual void EndRendering() {}

	virtual void GetLensFlareTextures(TArray<const char*>& dOutput) = 0;
	virtual TLensFlare* LensFlare_Lock(const char* pszLensFlareName) = 0;
	virtual void* Texture_Precache_LensFlare(const char* pszTextureName) = 0;

	virtual void* AllocMeshModelInst(const TString& strFilename) = 0;
	virtual void FreeMeshModelInst(void* pRndModel) = 0;
	virtual bool GetMeshVector(void* pRndModel, const TMatrix4& tmObject, TVector& vPosition, TVector& vNormal) = 0;
	virtual int QueryMeshCount(void* pRndModel) const = 0;
	virtual const char* QueryMeshName(void* pRndModel, int idx) const = 0;
	virtual void Material_GetAllMaterialNames(void* pRndModel, TArray<TString>& dNames) = 0;

	virtual TPolyRenderer_Implement* CreatePolyRenderer() = 0;
	virtual void DeletePolyRenderer(TPolyRenderer_Implement* pPolyRenderer) = 0;
};

#endif
