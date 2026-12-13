// MeshRenderData_PS2.cpp -- the PS2 platform render-data implementation.

#include "MeshRenderData.h"
#include "MeshRenderData_PS2.h"
#include "ps2_materialsort.h"
#include "ps2_attrcache.h"
#include "ViewClass.h"
#include "stdGlobalProjectorLight.h"
#include "ps2_sfxmanager.h"
#include "PS2_FullScreenEdgeGlow.h"
namespace TMaterialSortManager
{
	inline void SetAttributes(TMaterialSortUnit* unit, void* attributes, unsigned int passIndex)
	{
		unit->m_Attributes = attributes;
		unit->m_passIndex = passIndex;
	}
}
namespace TPlatformRenderData
{






















void PS2_InitializeRenderableData(void*) { }




void PS2_UninitializeRenderableData(void*) { }



void* PS2_BindMeshLight(int id, const TMMesh* pMesh, int iMaterial, TColor& ambientIfFail) // NONMATCHING: the dColorStream length condition is lowered with a duplicated guard (ours 384 bytes, retail 360)
{
	TArray<TMeshLightInstanceRef>& dRef = s_pWorld->m_dMeshLightRef;

	ambientIfFail.Set(255, 255, 255, 255);

	if (!dRef.Length())
		return 0;


	int iMatch = __Util_BinarySearch(dRef, id);
	if (iMatch == -1)
		return 0;

	TMeshLightInstanceRef& ref = dRef[iMatch];
	TMeshLightInfo* pAssoc = ref.m_pInfo;

	if (!pAssoc || !ref.m_presentlyInMemory)
		return 0;

	ambientIfFail = pAssoc->estimate;
	if (!pAssoc->valid)
		return 0;

	if (pAssoc->valid && !pAssoc->ps2Initialized)
	{
		pAssoc->ps2Initialized = 1;


		if (pMesh && (pAssoc->dColorStream.Length() == 0 || pAssoc->dColorStream.Length() != pMesh->m_dMaterial.Length()))
		if (pMesh && pAssoc->dColorStream.Length() && pAssoc->dColorStream.Length() != pMesh->m_dMaterial.Length())






			pAssoc->valid = 0;


		if (pMesh && iMaterial >= pMesh->m_dMaterial.Length())

			pAssoc->valid = 0;
	}


	if (iMaterial >= pAssoc->dColorStream.Length())
	{
		return 0;
	}

	if (pAssoc->valid)
		return pAssoc->dColorStream[iMaterial];
}
















































void PS2_Render(const TMaterial& material, const TMeshAttributes* pAttributes, bool wireframe, const TMMesh* pMesh, int iMaterial, bool firstMaterial, bool bSectorMesh) // NONMATCHING: the body is complete but our compiler spills the descriptor and unitMesh where retail keeps them in a scratch register and s6 (ours 1140 bytes, retail 1072)
{
	TMaterial* pModifiedMaterial = (TMaterial*)&material;
	TMaterialDescriptor* pDescriptor = (TMaterialDescriptor*)pModifiedMaterial->m_renderLayer.m_descriptor;
	unsigned int category = TMaterialSortManager::s_forceCategory != -1 ? TMaterialSortManager::s_forceCategory : TMaterialSortManager::s_curCategory;

	if (category == 2)
	{
		signed char overlay = *((signed char*)pDescriptor->m_lowLevelHandle + 1);

		if (overlay != -1)
		{
			if (!(pModifiedMaterial->m_flags & 0x1000))
				category = overlay;
		}
		else if (pAttributes->m_Flags & 1)
		{
			category = 6;
		}
	}

	if (!pMesh->m_pModel)
	{
		if (category == 2)
		{
			category = 1;
		}
	}

	if (pModifiedMaterial->m_flags & 8)
	{
		if (category == 2)
		{
			category = 1;
		}
		else
			category = 4;
	}

	if (pModifiedMaterial->m_flags & 0x1000)
	{
		category = 4;
	}

	void* unitMesh = (bSectorMesh || pAttributes->m_Handle.m_nMatrixSeries) ? (void*)pMesh : 0;

	unsigned int meshType = 0;
	if (pAttributes->m_Flags & 1)
		meshType = 2;
	else if (pAttributes->m_Handle.m_nMatrixSeries)
		meshType = 1;
	else if (unitMesh)
		meshType = 3;

	int numPasses = 1;
	TProjectorPassData* pProjPass = 0;
	unsigned short numTextures = 0;
	void* textures[4];

	if (pModifiedMaterial->m_flags & 2)
	{
		pProjPass = PS2AttrCacheSystemAPI::s_currentProjectorCount ? PS2AttrCacheSystemAPI::s_projectorData : 0;
		numPasses = PS2AttrCacheSystemAPI::s_numProjectorPasses;
		if (numPasses >= 2)
		{
			numTextures = pModifiedMaterial->m_renderLayer.m_numTextures;
			TMaterialRenderLayer::TLayer* pLayer = pModifiedMaterial->m_renderLayer.m_dLayer;
			for (int i = 0; i < (int)numTextures; i++)
			{
				textures[i] = pLayer->m_texture;
				pLayer++;
			}
		}
	}

	int passIndex;
	for (passIndex = 0; passIndex < numPasses; passIndex++)
	{
		if (pProjPass)
		{
			TMaterialSortUnit::s_pProjectorData = pProjPass;
			if (passIndex > 0)
			{
				unsigned short numProjectorTextures = pProjPass->m_numProjectors + 1;
				pModifiedMaterial->m_renderLayer.m_numTextures = numProjectorTextures;
				pModifiedMaterial->m_renderLayer.m_dLayer[1].m_texture = ((TETexture*)pProjPass->m_projector[0]->m_hTexture)->mipmap;
				if (numProjectorTextures == 3)
					pModifiedMaterial->m_renderLayer.m_dLayer[2].m_texture = ((TETexture*)pProjPass->m_projector[1]->m_hTexture)->mipmap;
				pModifiedMaterial->m_flags |= 0xe000;
			}
			else
			{
				pModifiedMaterial->m_renderLayer.m_dLayer[pModifiedMaterial->m_renderLayer.m_numTextures].m_texture = ((TETexture*)pProjPass->m_projector[0]->m_hTexture)->mipmap;
				pModifiedMaterial->m_renderLayer.m_numTextures++;
				pModifiedMaterial->m_flags |= 0x2000;
			}
			pProjPass++;
		}

		TMaterialSortManager::s_localRenderGroup = category;
		TMaterialSortManager::s_curMaterial = pModifiedMaterial;
		TMaterialSortManager::s_activeUnit = 0;
		TMaterialSortManager::s_materialPassIdx = passIndex;
		TMaterialSortManager::s_curPalIndex = 0;
		if (!TMaterialSortManager::SetMaterial())
			return;
		if (TMaterialSortManager::s_activeUnit)
			TMaterialSortManager::s_activeUnit->SetType(meshType);
		if (TMaterialSortManager::s_activeUnit)
			TMaterialSortManager::SetAttributes(TMaterialSortManager::s_activeUnit, (void*)pAttributes, TMaterialSortManager::s_materialPassIdx);
		if (TMaterialSortManager::s_activeUnit)
			TMaterialSortManager::s_activeUnit->m_MatrixArray = gViewManager.m_BoneMatrices;
		if (TMaterialSortManager::s_activeUnit)
			TMaterialSortManager::s_activeUnit->m_renderData = pModifiedMaterial->m_renderData;
		if (TMaterialSortManager::s_activeUnit)
		{
			TMaterialSortManager::s_activeUnit->m_mesh = unitMesh;
			TMaterialSortManager::s_activeUnit->m_iMaterial = iMaterial;
		}
	}

	if (numPasses >= 2)
	{
		pModifiedMaterial->m_renderLayer.m_numTextures = numTextures;
		TMaterialRenderLayer::TLayer* pLayer = pModifiedMaterial->m_renderLayer.m_dLayer;
		for (int i = 0; i < (int)numTextures; i++)
		{
			pLayer->m_texture = textures[i];
			pLayer++;
		}
	}
	if (!s_bRenderAsOjectGlow)
		return;
	if (!g_pIFEdgeGlow || !g_pIFEdgeGlow->m_bActive)
		return;
	if (((TMaterialDescriptor*)pModifiedMaterial->m_renderLayer.m_descriptor)->m_type == R_MATERIAL_SPECIAL_CLEARZ || ((TMaterialDescriptor*)pModifiedMaterial->m_renderLayer.m_descriptor)->m_type == R_MATERIAL_SPECIAL_CLEARZ_ALPHA)
		return;
	unsigned int oldFlags = pModifiedMaterial->m_flags;
	unsigned short oldTextures = pModifiedMaterial->m_renderLayer.m_numTextures;
	TMaterialDescriptor* oldDescriptor = (TMaterialDescriptor*)pModifiedMaterial->m_renderLayer.m_descriptor;
	pModifiedMaterial->m_renderLayer.m_descriptor = g_pIFEdgeGlow->m_pDescriptor;
	pModifiedMaterial->m_flags = 0;
	pModifiedMaterial->m_renderLayer.m_numTextures = 0;
	TMaterialSortManager::s_localRenderGroup = 13;
	TMaterialSortManager::s_curMaterial = pModifiedMaterial;
	TMaterialSortManager::s_activeUnit = 0;
	TMaterialSortManager::s_materialPassIdx = 0;
	TMaterialSortManager::s_curPalIndex = 0;
	if (!TMaterialSortManager::SetMaterial())
		return;
	if (TMaterialSortManager::s_activeUnit)
		TMaterialSortManager::s_activeUnit->SetType(meshType);
	if (TMaterialSortManager::s_activeUnit)
		TMaterialSortManager::SetAttributes(TMaterialSortManager::s_activeUnit, (void*)pAttributes, TMaterialSortManager::s_materialPassIdx);
	if (TMaterialSortManager::s_activeUnit)
		TMaterialSortManager::s_activeUnit->m_MatrixArray = gViewManager.m_BoneMatrices;
	if (TMaterialSortManager::s_activeUnit)
		TMaterialSortManager::s_activeUnit->m_renderData = pModifiedMaterial->m_renderData;
	if (TMaterialSortManager::s_activeUnit)
	{
		TMaterialSortManager::s_activeUnit->m_mesh = unitMesh;
		TMaterialSortManager::s_activeUnit->m_iMaterial = iMaterial;
	}
	pModifiedMaterial->m_renderLayer.m_descriptor = oldDescriptor;
	pModifiedMaterial->m_flags = oldFlags;
	pModifiedMaterial->m_renderLayer.m_numTextures = oldTextures;



















































































}



void PS2_Serialize(TArchive& archive, void*& handle)
{
	if (archive.IsReading()) handle = new TArray<TPS2RenderGroup*>;
	archive << *(TArray<TPS2RenderGroup*>*)handle;
}

































































































































































































































int PS2_TriangleCount(const TMaterial&) { return 0; }
























void PS2_Delete(void*& handle) // NONMATCHING: the TPS2RenderGroup dtor expands inline here; retail calls it
{
	if (handle) FreeRenderGroupArray((TArray<TPS2RenderGroup*>*)handle);
	handle = 0;
}
}
