// Line table: eparticlesynthImplement.h, stdglobalparticleinterface.h, StdHash.h
#include "eparticlesynthImplement.h"
#include "StdSimple.h"
#include "EGInterface.h"
#include "RenderInterface.h"
#include "StdGlobalMaterial.hpp"
#include "EGlobalInterfaceTexture.h"
#include "GameAPIRender.h"
#include "StdSTImage.h"
#include "gamePolyRender.h"



































TParticleSynthSlayerInterface::TParticleSynthSlayerInterface()
{
	TMaterialDescriptor* materialDesc;

	IStandard->base.pIF->pParticleSynth = this;



























	m_nMatrixSeries = 0;

	m_bReloadAllRegisters = true;







	materialDesc = new TMaterialDescriptor;

	materialDesc->PS2_Default(R_MATERIAL_ADD_SINGLETEXTURE_UNLIT);
	materialDesc->m_dPass[0].m_flags |= 9;
	materialDesc->m_dPass[0].m_blendMode = 2;
	gI->pRender->ValidateDescriptor(materialDesc, true);
	m_materialDescriptorList[0] = materialDesc;

	materialDesc = new TMaterialDescriptor;
	materialDesc->PS2_Default(R_MATERIAL_BLEND_SINGLETEXTURE_UNLIT);
	materialDesc->m_dPass[0].m_flags |= 9;
	materialDesc->m_dPass[0].m_blendMode = 0;
	gI->pRender->ValidateDescriptor(materialDesc, true);
	m_materialDescriptorList[1] = materialDesc;

	materialDesc = new TMaterialDescriptor;
	materialDesc->PS2_Default(R_MATERIAL_BLEND_SINGLETEXTURE_UNLIT);
	materialDesc->m_dPass[0].m_flags |= 9;
	materialDesc->m_dPass[0].m_blendMode = 4;
	gI->pRender->ValidateDescriptor(materialDesc, true);
	m_materialDescriptorList[2] = materialDesc;

	materialDesc = new TMaterialDescriptor;
	materialDesc->PS2_Default(R_MATERIAL_ADD_SINGLETEXTURE_UNLIT);
	materialDesc->m_dPass[0].m_flags |= 9;
	materialDesc->m_dPass[0].m_zBufferTest = 2;
	materialDesc->m_dPass[0].m_blendMode = 2;
	gI->pRender->ValidateDescriptor(materialDesc, true);
	m_materialDescriptorList[3] = materialDesc;

	materialDesc = new TMaterialDescriptor;
	materialDesc->PS2_Default(R_MATERIAL_BLEND_SINGLETEXTURE_UNLIT);
	materialDesc->m_dPass[0].m_flags |= 9;
	materialDesc->m_dPass[0].m_zBufferTest = 2;
	materialDesc->m_dPass[0].m_blendMode = 0;
	gI->pRender->ValidateDescriptor(materialDesc, true);
	m_materialDescriptorList[4] = materialDesc;

	materialDesc = new TMaterialDescriptor;
	materialDesc->PS2_Default(R_MATERIAL_BLEND_SINGLETEXTURE_UNLIT);
	materialDesc->m_dPass[0].m_flags |= 9;
	materialDesc->m_dPass[0].m_zBufferTest = 2;
	materialDesc->m_dPass[0].m_blendMode = 4;
	gI->pRender->ValidateDescriptor(materialDesc, true);
	m_materialDescriptorList[5] = materialDesc;


	m_hCachedTemplates.SetDivisor(1009);


}


TParticleSynthSlayerInterface::~TParticleSynthSlayerInterface()
{










	for (unsigned int i = 0; i < 6; i++)
	{
		if (m_materialDescriptorList[i])
		{
			delete m_materialDescriptorList[i];
			m_materialDescriptorList[i] = 0;
		}
	}
}












TFXTemplate* TParticleSynthSlayerInterface::Template_Lock(const char* pszTemplateName, TFXType aTemplateType)
{

	switch (aTemplateType)
	{
		case FXNONE:
		case FXPARTICLE: return (TFXTemplate*)ReadThroughTemplateCache(pszTemplateName, 25, true);
		case FXMESH: return (TFXTemplate*)ReadThroughTemplateCache(pszTemplateName, 29, true);
		case FXSTRIP: return (TFXTemplate*)ReadThroughTemplateCache(pszTemplateName, 30, true);
	}
	return 0;
}




TFXGroupTemplate* TParticleSynthSlayerInterface::Group_Lock(const char* pszGroupName)
{
	return (TFXGroupTemplate*)ReadThroughTemplateCache(pszGroupName, 26, true);
}




// UNWRITTEN: void* TParticleSynthSlayerInterface::ReadThroughTemplateCache(const char* filename, unsigned int type, bool bUseDefault)
// {
//   char lookupName[256];
//   unsigned int hash;
//   void* pTemplate;
//   unsigned char packSuspended;

















// }



void TParticleSynthSlayerInterface::BeginRendering()
{
	m_bReloadAllRegisters = true;




}








void TParticleSynthSlayerInterface::EndRendering() {}





















































// UNWRITTEN: void TParticleSynthSlayerInterface::SetMaterials(const TParticleRenderAttributes& att, bool bWireframe, unsigned int category)
// {
//   TMaterial* pMaterial;
//   TMaterial* pMaterial;
//   TETexture* pTexture;

















































































































// }







































































































































































































































































































































































































































































































































































































































































































// UNWRITTEN: int TParticleSynthSlayerInterface::Render(const TParticleSynthBasic_Base* pList, const TParticleRenderAttributes& attributes, IInstance*, const TMatrix4& tmObject, const TMatrix4&, bool bWireframe)
// {
//   int nRendered;
//   unsigned int category;
//   TMaterialParticleAttribute* attr;
//   TMatrix4* pWorldMatrix;
//   qwd128** ppShaderArray;
//   TMatrix4* pMatrixSeries;
//   unsigned int i;
//   TMatrix4 particleMatrix;
//   TMatrix4* pParticleMatrix;

































































































// }

















































































































void* TParticleSynthSlayerInterface::Texture_Precache_LensFlare(const char* pszTextureName)
{
	TString strTextureName("Textures\\Lensflares\\%s", pszTextureName);
	return Texture_Precache(*strTextureName, true);
}



void* TParticleSynthSlayerInterface::Texture_Precache(const char* pszTextureName, bool bUseDefault)
{
	return ReadThroughTemplateCache(pszTextureName, 0, bUseDefault);
}












int TParticleSynthSlayerInterface::Texture_FrameCount(void* hndTexture) { return gI->pTexture->GetFrameCount(hndTexture); }




void TParticleSynthSlayerInterface::Texture_GetSize(void* hndTexture, int& nWidth, int& nHeight)
{
	if (hndTexture)
	{

		TImage* pImage = ((TETexture*)hndTexture)->pImage;
		if (pImage)
		{
			nWidth = pImage->m_width;
			nHeight = pImage->m_height;
			return;
		}
	}

	nWidth = 0;
	nHeight = 0;
}




void* TParticleSynthSlayerInterface::AllocMeshModelInst(const TString&) { return 0; }



void TParticleSynthSlayerInterface::FreeMeshModelInst(void*) {}
















bool TParticleSynthSlayerInterface::GetMeshVector(void*, const TMatrix4&, TVector&, TVector&) { return false; }





int TParticleSynthSlayerInterface::QueryMeshCount(void*) const { return 0; }





const char* TParticleSynthSlayerInterface::QueryMeshName(void*, int) const { return 0; }






















TPolyRenderer_Implement* TParticleSynthSlayerInterface::CreatePolyRenderer() { return 0; }



void TParticleSynthSlayerInterface::DeletePolyRenderer(TPolyRenderer_Implement* pPolyRenderer)
{
	delete pPolyRenderer;
}
