#include "ps2_renderimplementation.h"
#include "ps2_dmahelper.h"
#include "ps2_renderMaterial.h"
#include "ps2_attrcache.h"
#include "ps2_matdescriptor.h"
#include "ps2lib_renderstates.h"
#include "StdCollide.h"
#include "ps2_psprite.h"
#include "ViewClass.h"
#include "ps2_fullScreenshadow.h"

static VUProgramPassBatch s_shaderBillboard;
static VUProgramPassBatch s_shaderVelocity;
static VUProgramPassBatch s_shaderNormal;
static VUProgramPassBatch* s_pParticleShaders[] = { &s_shaderBillboard, &s_shaderVelocity, &s_shaderNormal };

const TRGBA gRenderAmbient(0, 0, 0, 0);

namespace TRenderImplementation
{
	bool s_bParticleRendering;
	TRenderDataFunction s_RenderData[9] =
	{
		RenderImplementNormalStaticMesh,
		RenderImplementInstancedMesh,
		RenderImplementSkinMesh,
		RenderImplementSceneMesh,
		RenderImplementParticle,
		RenderImplementPolyRender,
		RenderImplementSprite,
		PS2Shadow_RenderMesh,
		0
	};
}

using namespace TRenderImplementation;

static inline void CallBuffer(qwd128* buffer, unsigned int command)
{
	qwd128* dma = TDMAHelper::Vif1Stream()->OpenUserDMABlock("CallBuffer", 1);
	dma->ui32[0] = 0x50000000;
	dma->ui32[1] = (unsigned int)buffer;
	dma->ui32[2] = 0;
	dma->ui32[3] = command;
	TDmaVif1Gen* stream = TDMAHelper::Vif1Stream();
	stream->SetCurrentDMABuff(dma + 1);
	stream->CommitBlock();
}











static inline void SetClipping(unsigned int scissor)
{
	VUShaderManager::s_shaderManager.m_clipData.m_bClippingRequired = true;
	VUShaderManager::s_shaderManager.m_clipData.m_bScissoringRequired = scissor != 0;
}

static inline void SetParticleShader(VUProgramPassBatch* shader)
{
	VUShaderManager::s_shaderManager.m_numRenderPasses = 1;
	if (VUShaderManager::s_shaderManager.m_pCurrentShader != shader)
	{
		VUShaderManager::s_shaderManager.SetMaterialShader2(shader);
	}
	VUShaderManager::s_shaderManager.m_newProgFlags = 0;
}

static inline void SetLight(unsigned int enabled)
{
	if (VUShaderData::s_bAllowSetLight)
	{
		if (enabled)
			VUShaderManager::s_shaderManager.m_newProgFlags |= 4;
		else
			VUShaderManager::s_shaderManager.m_newProgFlags &= ~4;
	}
}

static inline void SetShaderData(qwd128* data)
{
	if (data != VUShaderData::s_pShaderData)
	{
		if (data)
		{
			qwd128* dma = TDMAHelper::Vif1Stream()->OpenUserDMABlock("ShaderData", 1);
			dma->ul128 = 0;
			dma->ui16[1] = 0x5000;
			dma->ui32[1] = (unsigned int)data & 0x0fffffff;
			TDMAHelper::Vif1Stream()->SetCurrentDMABuff(dma + 1);
			TDMAHelper::Vif1Stream()->CloseUserDMABlock();
		}
		VUShaderData::s_pShaderData = data;
	}
}

static inline void RenderBuffer(qwd128* buffer)
{
	g_shaderState.InternalFlush();
	CallBuffer(buffer, 0x14000000);
}

static inline int IsUnlit(const TPolyRenderer_RenderAttribute* attr)
{
	return attr->m_numLight == 0;
}

static inline void SetPassData(TMaterialPassData* data)
{
	SetShaderData(data->m_pVUData);
}

static inline void SetInstanceClipping(unsigned int clip)
{
	VUShaderManager::s_shaderManager.m_clipData.m_bClippingRequired = clip;
	if (!clip)
		VUShaderManager::s_shaderManager.m_clipData.m_bScissoringRequired = false;
	else
		VUShaderManager::s_shaderManager.m_clipData.m_bScissoringRequired = true;
}













namespace TRenderImplementation
{
	inline void RenderSkinned(const void* renderData)
	{
		const TPS2VertexData* data = (const TPS2VertexData*)renderData;
		int count = data->dGroup.Length();
		const TMatrix4* matrices = gViewManager.m_BoneMatrices;
		for (int i = 0; i < count; ++i)
		{
			TPS2RenderGroup* group = data->dGroup[i];
			void* index = group->hndIndex;
			unsigned short* bones = group->dBoneIndices.Data();
			int numBones = group->dBoneIndices.Length();
			int qwords = numBones * 4;
			qwd128* dma = TDMAHelper::Vif1Stream()->OpenUserDMABlock("SetMatrixGroup", 67);
			dma->ui16[0] = qwords;
			dma->ui16[1] = DMA_CNT_TAG;
			dma->ui32[2] = 0x14000000;
			dma->ui32[3] = 0x6c0001de | (qwords << 16);
			++dma;
			while (numBones--)
			{
				const TMatrix4& matrix = matrices[*bones++];
				dma[0].ul128 = matrix.Row0();
				dma[1].ul128 = matrix.Row1();
				dma[2].ul128 = matrix.Row2();
				dma[3].ul128 = matrix.Row3();
				dma += 4;
			}
			dma->ul128 = 0;
			dma->ui16[1] = 0x5000;
			dma->ui32[1] = (unsigned int)index;
			TDMAHelper::Vif1Stream()->SetCurrentDMABuff(dma + 1);
			TDMAHelper::Vif1Stream()->CloseUserDMABlock();
		}
	}
}

static inline void SetMeshClipping(bool clip)
{
	SetInstanceClipping(clip != 0);
}









static inline void SetInstancedSceneTriList(qwd128* index, DMABlockTable* vertices, DMABlockTable* colors)
{
	qwd128* dma = TDMAHelper::Vif1Stream()->OpenUserDMABlock("InstancedMesh", 2 * vertices->m_numBlocks + 2);
	qwd128* scratch = (qwd128*)PS2SPRMem() + 49;
	scratch->ul128 = 0;
	scratch->ui32[0] = 0x10000001;
	scratch->ui32[3] = 0x14000000;
	*dma++ = *scratch;
	dma->ul64[0] = index->ul64[1];
	dma->ul64[1] = 0;
	++dma;
	BlockData* color = colors->m_pBlockData;
	BlockData* vertex = vertices->m_pBlockData;
	int count = vertices->m_numBlocks;
	scratch->ul128 = 0;
	while (count--)
	{
		scratch[1].ul64[0] = color++->m_data;
		scratch[1].ul64[1] = vertex++->m_data;
		scratch->ui32[0] = 0x30000000 | scratch[1].ui32[1];
		scratch->ui32[1] = scratch[1].ui32[0];
		*dma++ = *scratch;
		scratch->ui32[0] = 0x30000000 | scratch[1].ui32[3];
		scratch->ui32[1] = scratch[1].ui32[2];
		*dma++ = *scratch;
	}
	TDMAHelper::Vif1Stream()->SetCurrentDMABuff(dma);
	TDMAHelper::Vif1Stream()->CloseUserDMABlock();
}







void RenderImplementNormalStaticMesh(const TMaterialSortUnit* unit) // NONMATCHING: needs PS2SPRMem in Standard/ps2/ps2_sprmanager.h and instance DMA inlining
{


	TMeshAttributes* attr = (TMeshAttributes*)unit->m_Attributes;




	TPS2VertexData* pData = (TPS2VertexData*)unit->m_renderData;

	if (pData->dGroup.Length() <= 0 || pData->dGroup.Length() >= 10000)
		return;


	gViewManager.m_BoneMatrices = unit->m_MatrixArray;


	bool bContainColorStream = (pData->dGroup[0]->m_flags & 1) != 0;
	TMMesh* pMesh = (TMMesh*)unit->m_mesh;
	DMABlockTable* vtxTables = pData->dGroup[0]->m_vtxTables;
	TPS2ColorStreamTable* colorStream = 0;
	bool bContainInstanceStream = false;
	TColor ambient;

	if (attr->m_boundLightingHandle != -1 && vtxTables)
	{



		colorStream = (TPS2ColorStreamTable*)TPlatformRenderData::BindMeshLight(attr->m_boundLightingHandle, pMesh, unit->m_iMaterial, ambient);

		if (colorStream && colorStream->m_colorTables && colorStream->m_colorTables->m_numBlocks == vtxTables->m_numBlocks)
			bContainInstanceStream = true;
	}

	unit->m_curDescriptor->SetMaterial(unit, attr->m_ambient, true, true, bContainColorStream | bContainInstanceStream);

	TMaterialPassData* pShaderData = &attr->m_pShaderData[unit->m_passIndex];

	SetMeshClipping(!(attr->m_Flags & 2));
	SetLight(attr->m_nLights);
	SetShaderData(pShaderData->m_pVUData);
	g_shaderState.InternalFlush();


	if (bContainInstanceStream)
		SetInstancedSceneTriList((qwd128*)pData->dGroup[0]->hndIndex, vtxTables, colorStream->m_colorTables);
	else
		CallBuffer((qwd128*)pData->dGroup[0]->hndIndex, 0x14000000);

	s_bParticleRendering = false;


}


void RenderImplementInstancedMesh(const TMaterialSortUnit* unit) // NONMATCHING: needs PS2SPRMem in Standard/ps2/ps2_sprmanager.h and instance DMA inlining
{
	TPS2VertexData* pData = (TPS2VertexData*)unit->m_renderData;

	if (!pData) return;
	if (pData->dGroup.Length() <= 0) return;

	TMeshAttributes* attr = (TMeshAttributes*)unit->m_Attributes;

	gViewManager.m_BoneMatrices = unit->m_MatrixArray;



	unit->m_curDescriptor->SetMaterial(unit, attr->m_ambient, true, true, false);

	SetMeshClipping(!(attr->m_Flags & 2));
	SetLight(attr->m_nLights);

	int passIndex = unit->m_passIndex;

	if (attr->m_pShaderData && !attr->m_Handle.m_nMatrixSeries)
	{


		SetPassData(&attr->m_pShaderData[passIndex]);
	}



	TMMesh* pMesh = (TMMesh*)unit->m_mesh;

	int* dStaticLightHandles = (attr->m_Handle.m_lightingMethod & 2) ? attr->m_Handle.m_dStaticHandles : 0;

	TMaterialPassData** ppShaderData = attr->m_Handle.m_dShaderData;
	int numInstances = attr->m_Handle.m_nMatrixSeries;
	unsigned char* dClip = attr->m_Handle.m_dClip;

	if (!dClip)
		g_shaderState.InternalFlush();


	if (attr->m_Handle.m_dAmbients)

		VUShaderData::s_pFastShaderData->m_ambientData = 0;


	unsigned int count = 0;

	while (numInstances--)
	{

		if (attr->m_Handle.m_visible && !attr->m_Handle.m_visible[count++])
		{



			++ppShaderData;
			if (dClip) ++dClip;

			if (dStaticLightHandles) ++dStaticLightHandles;

			continue;
		}



		TMaterialPassData* pShaderData = &(*ppShaderData++)[passIndex];

		SetShaderData(pShaderData->m_pVUData);

		if (dClip)
		{
			SetInstanceClipping(*dClip++);
			g_shaderState.InternalFlush();
		}


		if (dStaticLightHandles)
		{
			DMABlockTable* vtxTables = pData->dGroup[0]->m_vtxTables;

			if (vtxTables)
			{
				TColor ambient;
				TPS2ColorStreamTable* colorStream = (TPS2ColorStreamTable*)TPlatformRenderData::BindMeshLight(*dStaticLightHandles, pMesh, unit->m_iMaterial, ambient);

				if (colorStream && colorStream->m_colorTables->m_numBlocks == vtxTables->m_numBlocks)
				{
					SetInstancedSceneTriList((qwd128*)pData->dGroup[0]->hndIndex, vtxTables, colorStream->m_colorTables);
				}
				else
				{







					CallBuffer((qwd128*)pData->dGroup[0]->hndIndex, 0x14000000);
				}
			}
			else
			{




				CallBuffer((qwd128*)pData->dGroup[0]->hndIndex, 0x14000000);
			}

			++dStaticLightHandles;
		}
		else
		{

			CallBuffer((qwd128*)pData->dGroup[0]->hndIndex, 0x14000000);
		}




	}

	s_bParticleRendering = false;
}


void RenderImplementSkinMesh(const TMaterialSortUnit* unit) // NONMATCHING: skinned group inlining
{
	TMeshAttributes* attr = (TMeshAttributes*)unit->m_Attributes;

	gViewManager.m_BoneMatrices = unit->m_MatrixArray;




	unit->m_curDescriptor->SetMaterial(unit, attr->m_ambient, true, true, false);

	TMaterialPassData* pShaderData = &attr->m_pShaderData[unit->m_passIndex];

	SetMeshClipping(!(attr->m_Flags & 2));
	VUShaderManager::s_shaderManager.m_newProgFlags |= 2;
	SetLight(attr->m_nLights);
	SetShaderData(pShaderData->m_pVUData);
	g_shaderState.InternalFlush();

	RenderSkinned(unit->m_renderData);

	s_bParticleRendering = false;

}


void RenderImplementSceneMesh(const TMaterialSortUnit* unit) // NONMATCHING: visibility and group DMA scheduling
{
	TMeshAttributes* attr = (TMeshAttributes*)unit->m_Attributes;



	TPS2VertexData* pData = (TPS2VertexData*)unit->m_renderData;

	unit->m_curDescriptor->SetMaterial(unit, attr->m_ambient, true, true, true);



	SetPassData(&attr->m_pShaderData[unit->m_passIndex]);



	TMMeshSector* pMeshSector = (TMMeshSector*)unit->m_mesh;
	unsigned int length = pData->dGroup.Length();


	if (pMeshSector->m_pVisibilityMap)
	{
		for (int i = 0; i < length; ++i)
		{
			TSplitNodeOctTreeExportData* pVisibilityData = pMeshSector->m_pVisibilityMap->FindNode(unit->m_iMaterial, i);

			if (!pVisibilityData || pVisibilityData->m_visiblityFlag == 1)
				continue;
			SetInstanceClipping(pVisibilityData->IsClipped());

			RenderBuffer((qwd128*)pData->dGroup[i]->hndIndex);

		}
	}
	else
	{
		SetMeshClipping(true);
		g_shaderState.InternalFlush();

		for (int i = 0; i < length; ++i)
		{
			CallBuffer((qwd128*)pData->dGroup[i]->hndIndex, 0x14000000);
		}
	}


	s_bParticleRendering = false;
}



void RenderImplementSprite(const TMaterialSortUnit* unit) // NONMATCHING: needs PS2Surface::SynchroniseUploads in StdMoviePS2.h
{
	qwd128* buffer = (qwd128*)unit->m_renderData;

	TPlatformRenderMaterial::Set(unit, gRenderAmbient, false, false, false);

	CallBuffer(buffer, 0);

	SynchroniseUploads(true);

	s_bParticleRendering = false;
}















void RenderImplementPolyRender(const TMaterialSortUnit* unit)
{
	TPolyRenderer_RenderAttribute* attr = (TPolyRenderer_RenderAttribute*)unit->m_Attributes;



	VUShaderData::s_pFastShaderData->m_materialStates[0].m_uvDecompression.ui32[2] = attr->m_tintColour.data | 0x7f;

	unit->m_curDescriptor->SetMaterial(unit, attr->m_ambient, true, true, IsUnlit(attr));


	VUShaderManager::s_shaderManager.m_primType = (eVUPrimitiveType)attr->m_PrimType;
	SetClipping(attr->m_bEnableScissoring);



	if (attr->m_particleShader == -1)
	{
		SetLight(attr->m_numLight);

		s_bParticleRendering = false;
	}

	else
		SetParticleShader(s_pParticleShaders[attr->m_particleShader]);


	SetShaderData(attr->m_pShaderData->m_pVUData);

	RenderBuffer((qwd128*)unit->m_renderData);


	VUShaderManager::s_shaderManager.m_primType = (eVUPrimitiveType)1;
	VUShaderData::s_pFastShaderData->m_materialStates[0].m_uvDecompression.ui32[2] = 0x7f7f7f;
}


void RenderImplementParticle(const TMaterialSortUnit* unit)
{
	using namespace PS2AttrCacheSystemAPI;



	TMaterialParticleAttribute* attr = (TMaterialParticleAttribute*)unit->m_Attributes;

	if (!attr->m_nMatrixSeries)
		return;

	if (!s_bParticleRendering)
	{
		s_bParticleRendering = true;

		TDMAHelper::Vif1Stream()->OpenUserDMABlock("Particle", 7);
		TDMAHelper::Vif1Stream()->InsertRef((unsigned int)s_particleConstants, 6, DMATAG_DISABLE_INTERRUPT);
		TDMAHelper::Vif1Stream()->Word(0x10000000);
		TDMAHelper::Vif1Stream()->UnpackVectors(6, 484);
		TDMAHelper::Vif1Stream()->CloseUserDMABlock();
	}








	TPlatformRenderMaterial::Set(unit, gRenderAmbient, false, true, false);


	SetClipping(attr->m_Clip != 0);
	SetParticleShader(s_pParticleShaders[attr->m_AlignMode]);
	g_shaderState.InternalFlush();

	qwd128** ppShaderData = attr->m_pShaderData;


	for (unsigned int i = 0; i < attr->m_nMatrixSeries; ++i)
	{
		SetShaderData(*ppShaderData);



		++ppShaderData;
		RenderParticleGroup(attr->m_AlignMode, unit->m_renderData, attr);
	}

}





void PS2Shadow_RenderMesh(const TMaterialSortUnit* unit) // NONMATCHING: skinned group inlining
{
	TMMesh* pMesh = (TMMesh*)unit->m_mesh;

	gViewManager.m_BoneMatrices = unit->m_MatrixArray;

	TPS2Shadow::TShadowAttributes* pMeshAttributes = (TPS2Shadow::TShadowAttributes*)unit->m_Attributes;

	unsigned int matVisbility = pMeshAttributes->m_materialVisibility;
	int numMaterials = pMesh->m_dMaterial.Length();

	TPlatformRenderMaterial::SetShadowMaterial(TPS2Shadow::pShadowMaterial);

	SetShaderData(TPS2Shadow::CreateShaderData(pMeshAttributes));
	g_shaderState.InternalFlush();

	for (int i = 0; i < numMaterials; ++i)
	{


		if (matVisbility & (1 << i))
		{


			RenderSkinned(pMesh->m_dMaterial[i].m_renderData);
		}
	}
}
