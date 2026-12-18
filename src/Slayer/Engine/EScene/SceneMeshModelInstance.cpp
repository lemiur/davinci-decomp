// Line table: SceneMeshModelInstance.h, ps2_vu0.h
#include "SceneMeshModelInstance.h"
#include "EGInterface.h"
TMeshModelInstance* TMeshModelInstance::s_pAll;






























































/* static */ void TMeshModelInstance::TemplatesStreamed(int iSegment)
{


	for (TMeshModelInstance* pScan = s_pAll; pScan; pScan = pScan->m_pNext)
	{



		if (pScan->pTemplate->m_basis.m_associatedSegment == iSegment && !pScan->pTemplate->m_basis.m_rebindedMaterials && pScan->pTemplate->Loaded())
		{
			for (int i = 0; i < pScan->m_nMeshes; i++)
				pScan->m_pMeshes[i].TemplateWasStreamed();
		}
	}


	for (TMeshModelInstance* pScan = s_pAll; pScan; pScan = pScan->m_pNext)
	{
		if (pScan->pTemplate->m_basis.m_associatedSegment == iSegment && !pScan->pTemplate->m_basis.m_rebindedMaterials && pScan->pTemplate->Loaded())
		{
			pScan->pTemplate->m_basis.m_rebindedMaterials = true;
		}
	}
}


/* static */ void TMeshModelInstance::TemplateWasDeleted(TMeshModel* pTemplate)
{
	for (TMeshModelInstance* pScan = s_pAll; pScan; )
	{
		if (pScan->pTemplate == pTemplate)
		{
			pScan->pTemplate = 0;
			if (pScan->m_pPrev)
				pScan->m_pPrev->m_pNext = pScan->m_pNext;
			else
				s_pAll = pScan->m_pNext;

			if (pScan->m_pNext)
				pScan->m_pNext->m_pPrev = pScan->m_pPrev;

			TMeshModelInstance* pOld = pScan;
			pScan = pScan->m_pNext;
			pOld->m_pNext = 0;
			pOld->m_pPrev = 0;
		}
		else pScan = pScan->m_pNext;
	}
}

TMeshModelInstance::TMeshModelInstance(TMeshModel* pTemplate)
{
	m_nMeshes = 0;
	m_pMeshes = 0;

	this->pTemplate = pTemplate;

	m_lightAmbient.Set(0.0f, 0.0f, 0.0f, 0.0f);

	m_pNext = s_pAll;
	m_pPrev = 0;
	if (m_pNext)
		m_pNext->m_pPrev = this;
	s_pAll = this;
}


TMeshModelInstance::~TMeshModelInstance()
{
	if (m_pPrev)
		m_pPrev->m_pNext = m_pNext;
	else if (s_pAll == this)
		s_pAll = m_pNext;

	if (m_pNext)
		m_pNext->m_pPrev = m_pPrev;
}




// UNWRITTEN: void TMeshModelInstance::LightMesh(signed char mesh, int nLights, TLightDescriptor** dLights)
// {
//   TVector& center;
//   TVector lightDelta;
//   int i;






















// }


// UNWRITTEN: unsigned char TMeshModelInstance::RenderMesh(signed char index, const TMatrix4& worldToCamera, const TRGBA& ambient, unsigned int flags, void (*debugRender)(const TMatrix4*,int,TMeshModel*))
// {
//   TMeshAttributes* attribute;
//   unsigned int old_zBias;
//   TMMesh* pMesh;
//   unsigned int clippingRequired;
//   unsigned int bias;
//   unsigned char dataToLoad;


















































































// }


// UNWRITTEN: unsigned char TMeshModelInstance::RenderTrivialMesh(signed char index, const TMatrix4&, const TRGBA& ambient, unsigned int renderFlags, const TTrivialMeshRenderList* pRenderList, void (*debugRender)(const TMatrix4*,int,TMeshModel*))
// {
//   TMeshAttributes* attribute;
//   unsigned int clippingRequired;
//   TMMesh* pMesh;
//   unsigned int old_zBias;
//   unsigned int bias;
//   unsigned char dataToLoad;
//   TMaterialPassData** ppShaderArray;
//   int i;
//   TMatrix4* pWorldMatrix;
//   TRGBA* pAmbient;
//   TVector2* pUVBias;
//   unsigned int instanceClipRequired;
//   int* staticHandle;
//   unsigned char* Clip;
//   unsigned int projectorMask;
//   TMeshAttributes* attr;
//   unsigned int pIndex;
//   unsigned char drawComplete[512];
//   unsigned int drawCount;
//   unsigned int j;
//   unsigned char foundNext;









































































































































































































































// }



void TMeshModelInstance::UpdateMesh(const TMatrix4& model2World, float)
{
	if (!gI->bSlayEd)

		m_model2World = model2World;

}





bool TMeshModelInstance::Material_SetVis(const char*, bool) { return false; }


void TMeshModelInstance::GetStats(signed char mesh, TCMeshStats& stats)
{
	stats.nSrcTriangle = stats.nTriangle = pTemplate->m_basis.Mesh_Polys(mesh);
	stats.nVertex = 0;
	stats.nBone = 1;
}




int TMeshModelInstance::QueryNumberOfMeshTemplate() { return pTemplate->QueryMeshCount(); }





TMMesh* TMeshModelInstance::QueryMeshTemplate(int idx) const { return pTemplate->QueryMesh(idx); }
// }

TMeshModelFullInstance::TMeshModelFullInstance(TMeshModel* pTemplate)
	: TMeshModelInstance(pTemplate)
{

	m_model2World.Identity();

	m_updatedScale = 1.0f;

	m_boundLightingHandle = -1;

	m_nLights = 0;

	m_scaleFactor = 1.0f;

	m_nMeshes = pTemplate->QueryMeshCount();
	if (m_nMeshes)
	{
		m_pMeshes = new TEMMeshInst[m_nMeshes];
		for (int i = 0; i < m_nMeshes; i++)
			m_pMeshes[i].Set(pTemplate, i);
	}
}


TMeshModelFullInstance::~TMeshModelFullInstance()
{
	delete[] m_pMeshes;
}





void TMeshModelFullInstance::SetScaleFactor(float scaleFactor) { m_scaleFactor = scaleFactor; }




float TMeshModelFullInstance::GetScaleFactor() { return m_scaleFactor; }

void TMeshModelFullInstance::TexturesConstruct(bool (*callback_ModifyTextureName)(const TString&, TString&, const char*), TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)(), bool (*)(TETexture*))
{



	for (int i = 0; i < m_nMeshes; i++)
	{
		m_pMeshes[i].TexturesConstruct(callback_ModifyTextureName, callback_GetTexture, callback_GetDefaultTexture);
	}
}







// UNWRITTEN: /* static */ void TMeshModelFullInstance::LightMeshComputation(const TVector& center, TRGBA& ambient, short& nDstLight, TRLight* dDstLight, int nSrcLight, TLightDescriptor** dSrcLight)
// {
//   int i;
//   TVector lightDelta;
//   TRLight* pDst;
//   unsigned char parallelLightsFound;
//   int j;








































































































// }
void TMeshModelFullInstance::LightMesh(signed char mesh, int nLights, TLightDescriptor** dLights)
{
	LightMeshComputation(m_pMeshes[mesh].m_boundSphereCenter, m_lightAmbient, m_nLights, m_dLights, nLights, dLights);
}

// UNWRITTEN: void TMeshModelFullInstance::UpdateMesh(const TMatrix4& model2World, float)
// {
//   TVector modelScale;
//   float maxAxisScale;
//   TCrashDataContext context;
//   int i;
//   TEMMeshInst* pIMesh;
//   TVector center;
//   float radius;
//   TEMMeshInst* pScan;


























// }

// UNWRITTEN: unsigned char TMeshModelFullInstance::Material_SetVis(const char* materialName, bool vis)
// {
//   unsigned char found;
//   int mesh;
//   TEMMeshInst* pMesh;
//   int mat;
//   unsigned int mask;
















// }




// UNWRITTEN: unsigned char TMeshModelFullInstance::RenderTrivialMeshAsNonInstancedMesh(signed char index, const TMatrix4&, const TRGBA& ambient, unsigned int renderFlags, const TTrivialMeshRenderList* pRenderList, void (*)(const TMatrix4*,int,TMeshModel*))
// {
//   TMeshAttributes* attribute;
//   unsigned int clippingRequired;
//   TEMMeshInst& Mesh;
//   TMMesh* pMesh;
//   unsigned int old_zBias;
//   unsigned int bias;
//   TRGBA* pAmbient;
//   TVector2* pUVBias;
//   unsigned char dataToLoad;
//   TMatrix4* pWorldMatrix;
//   TEMMeshInst* pScan;
//   TArray s_dEmptyModifiedMaterial;
//   signed char @18152;














































































































// }



// UNWRITTEN: unsigned char TMeshModelFullInstance::RenderTrivialMesh(signed char index, const TMatrix4& worldToCamera, const TRGBA& ambient, unsigned int renderFlags, const TTrivialMeshRenderList* pRenderList, void (*debugRender)(const TMatrix4*,int,TMeshModel*))
// {
//   TMeshAttributes* attribute;
//   unsigned int old_zBias;
//   unsigned int clippingRequired;
//   TEMMeshInst& Mesh;
//   TMMesh* pMesh;
//   unsigned int bias;
//   unsigned char dataToLoad;
//   TMaterialPassData** ppShaderArray;
//   int i;
//   TMatrix4* pWorldMatrix;
//   TRGBA* pAmbient;
//   TVector2* pUVBias;
//   unsigned int instanceClipRequired;
//   int* staticHandle;
//   unsigned char* Clip;
//   unsigned int projectorMask;
//   TMeshAttributes* attr;
//   unsigned int pIndex;
//   TEMMeshInst* pScan;
//   unsigned char drawComplete[512];
//   unsigned int drawCount;
//   unsigned int j;
//   unsigned char foundNext;
//   TEMMeshInst* pScan;
//   TArray s_dEmptyModifiedMaterial;
//   signed char @18272;
//   TArray s_dEmptyModifiedMaterial;
//   signed char @18234;






















































































































































































































































// }
