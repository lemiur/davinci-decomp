#ifndef EPARTICLESYNTHIMPLEMENT_H
#define EPARTICLESYNTHIMPLEMENT_H
#include "stdglobalparticleinterface.h"
#include "StdHash.h"
#include "StdDynArray.h"

class TMaterialDescriptor;




































// TParticleSynthSlayerInterface -- The engine's particle interface. It caches the effect templates and
// textures it loads by their hashed resource name, and owns the six particle material descriptors
// (additive, alpha and multiplied blending, each with and without a z test).
class TParticleSynthSlayerInterface : public TParticleSynthInterface
{
public:
	int m_nParticles;
	int m_nLargestVertexSize;
	TMatrix4* m_pMatrixSeries;
	int m_nMatrixSeries;
	TMatrix4* m_pDefaultTransform;
	bool m_bReloadAllRegisters;
	THash<void*> m_hCachedTemplates;
	TMaterialDescriptor* m_materialDescriptorList[6];

	TParticleSynthSlayerInterface();
	virtual ~TParticleSynthSlayerInterface();
	void* ReadThroughTemplateCache(const char* filename, unsigned int type, bool bUseDefault);

	virtual void* Texture_Precache(const char* pszTextureName, bool bUseDefault);
	virtual void Texture_Uncache(const char* pszTextureName) {}
	virtual void* Texture_Precache_LensFlare(const char* pszTextureName);
	virtual void Texture_Lock() {}
	virtual void Texture_Unlock() {}
	virtual int Texture_FrameCount(void* hndTexture);
	virtual void Texture_GetSize(void* hndTexture, int& nWidth, int& nHeight);

	virtual TFXGroupTemplate* Group_Lock(const char* pszGroupName);
	virtual TFXTemplate* Template_Lock(const char* pszTemplateName, TFXType aTemplateType);

	virtual int Render(const TParticleSynthBasic_Base* pList, const TParticleRenderAttributes& attributes, IInstance* piInstance, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject, bool bWireframe);
	virtual void RenderEmitterGeometry(int nEmitterShape, unsigned int flgFlags, const TVector& vDimensions, const TMatrix4& tmWorldToCamera, const TMatrix4& tmObject) {}
	void SetMaterials(const TParticleRenderAttributes& att, bool bWireframe, unsigned int category);
	virtual void BeginRendering();
	virtual void EndRendering();


	virtual void GetLensFlareTextures(TArray<const char*>& dOutput) { dOutput.Clear(); }
	virtual TLensFlare* LensFlare_Lock(const char* pszLensFlareName) { return 0; }

	virtual void* AllocMeshModelInst(const TString& strFilename);
	virtual void FreeMeshModelInst(void* pRndModel);
	virtual bool GetMeshVector(void* pRndModel, const TMatrix4& tmObject, TVector& vPosition, TVector& vNormal);
	virtual int QueryMeshCount(void* pRndModel) const;
	virtual const char* QueryMeshName(void* pRndModel, int idx) const;



	virtual void Material_GetAllMaterialNames(void* pRndModel, TArray<TString>& dNames) {}
	virtual TPolyRenderer_Implement* CreatePolyRenderer();
	virtual void DeletePolyRenderer(TPolyRenderer_Implement* pPolyRenderer);
};

#endif
