// Line table: SceneMeshModelInstance.h, ps2_vu0.h
#include "SceneMeshModelInstance.h"
#include "EGInterface.h"
TMeshModelInstance* TMeshModelInstance::s_pAll;

// The engine keeps file-local float Max helpers (see ESound/gensound.cpp); this one picks the first operand on ties.
static inline float Max(float a, float b) { return a >= b ? a : b; }

#include "RenderInterface.h"
#include "gamePolyRender.h"
#include "ViewClass.h"























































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


bool TMeshModelInstance::RenderMesh(signed char index, const TMatrix4& worldToCamera, const TRGBA& ambient, unsigned int flags, TDebugRender debugRender) // NONMATCHING: register allocation: retail keeps ambient and pMesh in s0, debugRender and old_zBias in s1, the attributes in s2; ours swaps them (121/163 words)
{
	if (!pTemplate->Loaded())
	{
		if (debugRender)
			debugRender(&worldToCamera, 1, pTemplate);
		return false;
	}





	gViewManager.m_BoneMatrices = &m_model2World; gViewManager.m_numMatrix = 1;










	TMeshAttributes* attribute = static_cast<TMeshAttributes*>(TMaterialSortManager::AllocateAligned(sizeof(TMeshAttributes)));





	attribute->m_Flags = 0;
	attribute->m_nLights = 0;
	attribute->m_dLights = 0;
	attribute->m_ambient = m_lightAmbient + ambient;
	attribute->m_scale = 1.0f;
	attribute->m_boundLightingHandle = -1;
	unsigned int old_zBias = 255;
	TMMesh* pMesh = pTemplate->QueryMesh(index);


	attribute->m_Handle.m_lightingMethod = 0; attribute->m_Handle.m_nMatrixSeries = 0; attribute->m_Handle.m_dAmbients = 0; attribute->m_Handle.m_dStaticHandles = 0; attribute->m_Handle.m_dBiasSeries = 0; attribute->m_Handle.m_dClip = 0; attribute->m_Handle.m_dShaderData = 0; attribute->m_Handle.m_visible = 0;


	unsigned int clippingRequired;
	if (flags & 0x8000)
	{
		attribute->m_Flags |= 2;
		clippingRequired = 0;
	}
	else

		clippingRequired = 0x80000000;

	if (pMesh->m_noSort < 0)

		pMesh->m_noSort = TPlatformRenderData::IsNoSortMaterial(pMesh, 0);



	if (pMesh->m_noSort > 0)
	{
		unsigned int bias = 0;

		gI->pRender->State_GetVar(RENDVAR_ZBIAS, &bias);

		gI->pRender->State_SetVar(RENDVAR_ZBIAS, bias + 1);

		old_zBias = bias;
	}




	unsigned char dataToLoad = TPlatformRenderData::GetPS2DataUploadFlags(pMesh, 0, 0, -1, 0);


	attribute->m_pShaderData = PS2AttrCacheSystemAPI::PreCacheVUData(dataToLoad | clippingRequired, &m_model2World, 1.0f, 0, 0, &m_model2World.rl, &m_model2World, 478, 0, 0);


	TPlatformRenderData::Generic_Render(pMesh, 0, attribute, (flags & 1) != 0, -1, 0, false, 0);

	gViewManager.m_BoneMatrices = 0; gViewManager.m_numMatrix = 0;





	if (old_zBias != 255) gI->pRender->State_SetVar(RENDVAR_ZBIAS, old_zBias);

	return true;
}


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

void TMeshModelFullInstance::UpdateMesh(const TMatrix4& model2World, float) // NONMATCHING: register choice: retail computes the z scale into f0 and reloads y into f1, ours swaps them
{
	m_updatedScale = m_scaleFactor;

	if (gI->bSlayEd) return;

	m_model2World = model2World;

	if (!m_nMeshes) return;


	TVector modelScale; modelScale.x = model2World.rx.Length(); modelScale.y = model2World.ry.Length(); modelScale.z = model2World.rz.Length();
	float maxAxisScale = Max(Max(modelScale.x, modelScale.y), modelScale.z);

	TCrashDataContext context = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(IStandard->base.pIF->context.m_crashArea, IStandard->base.pIF->context.m_crashId, "UpdateMesh"));
	for (int i = 0; i < m_nMeshes; i++)
	{
		TEMMeshInst* pIMesh = &m_pMeshes[i];
		TVector center;
		float radius;
		pTemplate->m_basis.Mesh_BoundSphere(i, center, radius);

		pIMesh->m_boundSphereCenter = model2World * center;
		pIMesh->m_boundSphereRadius = maxAxisScale * radius;

		if (pTemplate->Loaded() && pIMesh->m_pCustomized)
		{
			for (TEMMeshInst* pScan = pIMesh->GetCustomized()->m_pLinkRenderNext; pScan; pScan = pScan->GetCustomized()->m_pLinkRenderNext)
			{
				pIMesh->m_boundSphereRadius = Max(pIMesh->m_boundSphereRadius, maxAxisScale * pScan->Template()->boundSphereRadius);
			}
		}
	}
	IStandard->base.pIF->PopCrashDataContext(context);


}

bool TMeshModelFullInstance::Material_SetVis(const char* materialName, bool vis)
{
	bool found = false;
	for (int mesh = 0; mesh < m_nMeshes; mesh++)
	{
		TEMMeshInst* pMesh = &m_pMeshes[mesh];
		for (int mat = 0; mat < pMesh->Template()->m_dMaterial.Length(); mat++)
		{
			if (StrICmp(materialName, pMesh->Template()->m_materialManager.m_strMaterials[mat]) == 0)
			{
				found = true;
				unsigned int mask = 1 << mat;

				if (vis)
					pMesh->GetCustomized()->materialVisibility |= mask;
				else
					pMesh->GetCustomized()->materialVisibility &= ~mask;
			}

		}
	}

	return found;
}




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
