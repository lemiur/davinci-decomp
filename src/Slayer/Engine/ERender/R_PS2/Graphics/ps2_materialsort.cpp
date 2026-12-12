// flags: -sdatathreshold 4
// Render uses HI16/LO16 for both eight-byte material caches and GP for s_pLastTexture.
#include "ps2_materialsort.h"
#include "ps2_renderMaterial.h"
#include "ps2_attrcache.h"
#include "ps2_matdescriptor.h"
#include "PS2_FullScreenBloom.h"
#include "StdSimple.h"
#include "ps2lib_renderstates.h"

TProjectorPassData* TMaterialSortUnit::s_pProjectorData;

namespace TMaterialSortManager
{
	TMaterialSortCategory mCategorys[16];
	TPrevGroupMaterial categoryGroupMaterials[16];
	TMaterialSortUnit* s_MaterialUnitPools;
	TMaterialSortGroup* s_MaterialGroupPools;
	TMaterialSortGroupSurfaceList* s_SurfaceListPools;
	TMaterialSortGroupSurface* s_SurfacePools;
	qwd128* s_alnMemPools;
	int s_alnCurMem;
	int s_forceCategory = -1;
	int s_localRenderGroup = -1;
	int s_materialPassIdx;
	TMaterial* s_curMaterial;
	bool s_bBreakGroup;
	unsigned int categoryRemapTbl[16];
	TMaterialSortUnit* s_curUnit;
	TMaterialSortGroup* s_CurGroup;
	TMaterialSortGroupSurface* s_curSurface;
	TMaterialSortGroupSurfaceList* s_CurSurfaceList;
	TMaterialSortUnit* s_activeUnit;
	unsigned short s_curPalIndex;
}

using namespace TMaterialSortManager;

void SetSkyBoxCategoryPostProcess();

inline TMaterialSortUnit* TMaterialSortGroup::GetUnit(TMaterial* material)
{
	TMaterialSortUnit* unit = TMaterialSortManager::GetUnit();
	unit->m_Material = material;
	unit->m_texture = material->m_renderLayer.m_dLayer[0].m_texture;
	unit->m_group = this;
	unit->SetDescriptor(material);
	TMaterialSortManager::s_activeUnit = unit;
	if (!m_NumUnits)
		m_ListHead = m_ListTail = unit;
	else
	{
		m_ListTail->m_Next = unit;
		m_ListTail = unit;
	}
	++m_NumUnits;
	return unit;
}














void SetSkyBoxCategoryPreProcess()
{
	TPlatformRenderMaterial::s_globalControlStates |= 1;
}

void SetSkyBoxCategoryPostProcess() // NONMATCHING: needs CHardwareRenderDevice::Clear in StdMoviePS2.h
{
	TPlatformRenderMaterial::s_globalControlStates &= ~1;


	ClearHardwareDevice(TColor(0, 0, 0, 0), false, 1.0f, true);
}
inline void ResetGroups()
{
	s_alnCurMem = 0;
	s_curUnit = s_MaterialUnitPools;
	s_CurGroup = s_MaterialGroupPools;
	s_curSurface = s_SurfacePools;
	s_CurSurfaceList = s_SurfaceListPools;

	for (unsigned int i = 0; i < 16; ++i)
	{
		TMaterialSortCategory& category = mCategorys[i];
		category.m_NumGroups = 0;
		for (TMaterialSortGroup* group = category.m_ListHead; group; group = group->m_Next)
			group->Clear(category.m_bIsSortable != 0);
		category.m_ListHead = 0;
		category.m_ListTail = 0;
		categoryGroupMaterials[i].m_curMaterial = 0;
		categoryGroupMaterials[i].m_curTexture = 0;
		categoryGroupMaterials[i].m_curGroup = 0;
	}
}

void TMaterialSortManager::Init()
{
	s_curUnit = 0;
	s_CurGroup = 0;
	s_curSurface = 0;
	s_CurSurfaceList = 0;
	s_alnCurMem = 0;















	for (unsigned int i = 0; i < 16; ++i)
	{
		mCategorys[i].m_NumGroups = 0;
		mCategorys[i].m_ListHead = 0;
		mCategorys[i].m_ListTail = 0;

		mCategorys[i].m_bIsSortable = false;
		mCategorys[i].m_FuncPreProcess = 0;
		mCategorys[i].m_FuncPostProcess = 0;

		categoryRemapTbl[i] = 0;
	}


	mCategorys[0].m_FuncPreProcess = SetSkyBoxCategoryPreProcess; mCategorys[0].m_FuncPostProcess = SetSkyBoxCategoryPostProcess;


	s_MaterialUnitPools = new TMaterialSortUnit[1024];
	s_MaterialGroupPools = new TMaterialSortGroup[512];
	s_SurfaceListPools = new TMaterialSortGroupSurfaceList[512];
	s_SurfacePools = new TMaterialSortGroupSurface[1024];
	s_alnMemPools = new qwd128[4300];


	mCategorys[1].m_bIsSortable = true; categoryRemapTbl[1] = 0;
	mCategorys[2].m_bIsSortable = true; categoryRemapTbl[2] = 1;
	mCategorys[3].m_bIsSortable = true; categoryRemapTbl[3] = 2;
	mCategorys[6].m_bIsSortable = true; categoryRemapTbl[6] = 3;
	mCategorys[7].m_bIsSortable = true; categoryRemapTbl[7] = 4;

	ResetGroups();
}

static inline void RegisterGroup(PS2Surface* texture, unsigned int index, TMaterialSortGroup* group)
{
	TMaterialSortGroupSurfaceList*& list = GetMaterialSortGroupList(texture, index);
	if (!list)
	{
		list = GetSurfaceList();
		list->AddGroup(group);
	}
	else if (!list->Contain(group))
		list->AddGroup(group);
}

static inline void SetGroupTextures(TMaterialSortGroup* group, PS2Surface** textures, unsigned int numTextures, unsigned int category)
{
	group->m_NumTextures = numTextures;
	unsigned int index = categoryRemapTbl[category];
	for (unsigned int i = 0; i < numTextures; ++i)
	{
		group->m_Textures[i] = textures[i];
		RegisterGroup(textures[i], index, group);
	}
}

static inline unsigned int CompareTextures(TMaterialSortGroup* group, PS2Surface** textures, unsigned int numTextures)
{
	unsigned int count = 0;
	if (group->m_NumTextures < numTextures)
	{
		for (unsigned int i = 0; i < group->m_NumTextures; ++i)
		{
			for (unsigned int j = 0; j < numTextures; ++j)
			{
				if (group->m_Textures[i] == textures[j])
				{
					++count;
					break;
				}
			}
			if (!count) return 0;
		}
		return count == group->m_NumTextures ? 1 : 0;
	}
	for (unsigned int i = 0; i < numTextures; ++i)
	{
		for (unsigned int j = 0; j < group->m_NumTextures; ++j)
		{
			if (textures[i] == group->m_Textures[j])
			{
				++count;
				break;
			}
		}
		if (!count) return 0;
	}
	return count == numTextures ? 3 : 0;
}


































void TMaterialSortGroupSurfaceList::AddGroup(TMaterialSortGroup* group)
{
	TMaterialSortGroupSurface* surface = TMaterialSortManager::GetSurface();

	surface->m_Group = group;

	if (!m_Head)
	{
		m_Head = m_Tail = surface;
	}
	else
	{
		m_Tail->m_Next = surface;
		m_Tail = surface;
	}
}







inline void ResetMaterialCache()
{
	TPlatformRenderMaterial::s_lastMaterial.m_data = 0;
	TPlatformRenderMaterial::s_pLastTexture = 0;
	TPlatformRenderMaterial::s_lastProjTex.m_data = 0;
}


















void TMaterialSortManager::Render(bool fastRenderStateCaching)
{
	IRenderState::PrepareForRendering(fastRenderStateCaching);

	VUShaderManager::s_shaderManager.m_primType = (eVUPrimitiveType)1;

	for (unsigned int i = 0; i < 16; ++i)
	{
		if (mCategorys[i].m_bIsSortable) mCategorys[i].Combine();
	}

	for (unsigned int i = 0; i < 16; ++i)
	{

		ResetMaterialCache();

		mCategorys[i].Render();
	}







	ResetGroups();

	IRenderState::ExitRendering(fastRenderStateCaching);
	TSFXManager::s_bPostFrameFXEnabled = false;
}





TMaterialSortUnit* TMaterialSortManager::SetNotSortedMaterial(TMaterial* material, unsigned int category) // NONMATCHING: needs PS2Surface::m_desc in StdMoviePS2.h
{
	TMaterialSortGroup* group = categoryGroupMaterials[category].m_curGroup;
	TMaterial* pLastMaterialAdded = categoryGroupMaterials[category].m_curMaterial;
	PS2Surface* textureList[4];

	if (!group || s_bBreakGroup || pLastMaterialAdded != material || categoryGroupMaterials[category].m_curTexture != material->m_renderLayer.m_dLayer[0].m_texture)
	{

		bool bCreateNewGroup = !mCategorys[category].m_NumGroups;
		int numMaterialTextures = material->m_renderLayer.m_numTextures;



		if (numMaterialTextures)
		{
			for (int i = 0; i < numMaterialTextures; ++i)
			{
				textureList[i] = (PS2Surface*)material->m_renderLayer.m_dLayer[i].m_texture;







				PS2Surface* tex = textureList[i];
				if (GetSurfaceBufferSize(tex) > 352) bCreateNewGroup = true;
			}
		}
		else
		{
			textureList[0] = 0;
		}

		if (!bCreateNewGroup)
		{
			group = mCategorys[category].m_ListTail;


			if (group->m_NumTextures && group->m_Textures[0] && GetSurfaceBufferSize(group->m_Textures[0]) > 352)
				bCreateNewGroup = true;

			if (pLastMaterialAdded && !bCreateNewGroup)
			{

				if (material->m_category != pLastMaterialAdded->m_category && !material->m_category)
					bCreateNewGroup = true;
			}
		}

		if (bCreateNewGroup)
		{

			group = mCategorys[category].AddGroup(s_materialPassIdx, numMaterialTextures, textureList);
		}
		else
		{

			unsigned short numTexture = group->m_NumTextures;

			group = mCategorys[category].m_ListTail;
			if (!group->AddTextures(textureList, numMaterialTextures))
			{

				group->m_NumTextures = numTexture;

				group = mCategorys[category].AddGroup(s_materialPassIdx, numMaterialTextures, textureList);
			}
		}

		categoryGroupMaterials[category].m_curMaterial = material;
		categoryGroupMaterials[category].m_curGroup = group;
		categoryGroupMaterials[category].m_curTexture = textureList[0];
	}












	return group->GetUnit(material);
}


TMaterialSortUnit* TMaterialSortManager::SetMaterial() // NONMATCHING: needs PS2Surface::m_materialSortGroupList in StdMoviePS2.h
{
	using namespace PS2AttrCacheSystemAPI;
	TMaterial* material = s_curMaterial;
	unsigned int category = s_localRenderGroup;













	TMaterialDescriptor* pDescriptor = (TMaterialDescriptor*)material->m_renderLayer.m_descriptor;

	if (pDescriptor)
	{
		TPlatformMaterialDescriptor* descriptor = (TPlatformMaterialDescriptor*)pDescriptor->m_lowLevelHandle;
		if (descriptor->m_categoryRemap != -1)
			category = descriptor->m_categoryRemap;
	}

	if (material->m_flags & 1)
	{
		TMaterial* pModifiedMaterial = material;

		if (!category)
		{
			pModifiedMaterial->m_flags &= ~1;
		}

		else if (category == 2 || category == 1)
			category = 3;
		else if (category == 6)
			category = 7;
	}
	bool isSortable = mCategorys[category].m_bIsSortable != 0;


	unsigned int remapIndex = categoryRemapTbl[category];
	s_bBreakGroup = false;






	if ((s_currentProjectorCount ? s_projectorData : 0) && (material->m_flags & 2))
	{
		TMaterialSortGroup* group;


		if (!isSortable)
			group = categoryGroupMaterials[category].m_curGroup;
		else
		{
			TMaterialSortUnit* activeUnit = (TMaterialSortUnit*)material->m_materialSortInfo[remapIndex];
			group = activeUnit ? (TMaterialSortGroup*)activeUnit->m_group : 0;
		}




		if (group && group->m_PassIndex != s_materialPassIdx)
			group = 0;




		if (group)
		{
			int indexStart;
			int count;

			if (s_materialPassIdx)
			{
				indexStart = 1;
				count = material->m_renderLayer.m_numTextures - 1;
			}
			else
			{
				indexStart = material->m_renderLayer.m_numTextures - 1;
				count = 1;
			}

			int tmpCount = count;
			int containCount = 0;
			int curCnt = group->m_NumTextures;
			TMaterialRenderLayer::TLayer* pLayerStart = &material->m_renderLayer.m_dLayer[indexStart];
			TMaterialRenderLayer::TLayer* pLayer = pLayerStart;

			while (tmpCount--)
			{
				PS2Surface* texture = (PS2Surface*)pLayer->m_texture;
				PS2Surface** ppTextures = group->m_Textures;


				for (int i = 0; i < curCnt; ++i)
				{
					if (texture == *ppTextures)
					{
						++containCount;
						break;
					}
					++ppTextures;
				}
				++pLayer;
			}




			if (containCount < count)
			{
				if (curCnt + count > 4)
					s_bBreakGroup = true;
				else
				{

					PS2Surface** ppTextures = group->m_Textures + curCnt;

					for (int i = 0; i < count; ++i)
					{
						PS2Surface* surf = (PS2Surface*)pLayerStart->m_texture;
						*ppTextures++ = surf;

						if (surf)
							RegisterGroup(surf, remapIndex, group);














						++pLayerStart;
					}

					group->m_NumTextures += (unsigned short)count;
				}
			}
		}
	}



	if (!isSortable)
	{
		return SetNotSortedMaterial(material, category);
	}

	TMaterialSortUnit* activeUnit = (TMaterialSortUnit*)material->m_materialSortInfo[remapIndex];
	if (activeUnit && !s_bBreakGroup)
	{

		TMaterialSortGroup* group = (TMaterialSortGroup*)activeUnit->m_group;

		if (group->m_PassIndex == s_materialPassIdx)
			return group->AddUnit(activeUnit, material, category);
	}


	TMaterialSortGroupSurfaceList* list[4];
	unsigned int num = 0;
	unsigned int numTextures = material->m_renderLayer.m_numTextures;
	if (!numTextures)
	{
		TMaterialSortGroup* group = mCategorys[category].AddGroup(s_materialPassIdx, 0, 0);

		return group->GetOpaqueUnit(material, category);
	}

	PS2Surface* textureList[4];






	for (unsigned int i = 0; i < numTextures; ++i)
	{
		PS2Surface* surface = (PS2Surface*)material->m_renderLayer.m_dLayer[i].m_texture;

		if (surface && GetMaterialSortGroupList(surface, remapIndex))
			list[num++] = GetMaterialSortGroupList(surface, remapIndex);
		textureList[i] = surface;
	}

	if (!num)
	{
		TMaterialSortGroup* group = mCategorys[category].AddGroup(s_materialPassIdx, 0, 0);

		SetGroupTextures(group, textureList, numTextures, category);

		return group->GetOpaqueUnit(material, category);
	}










	if (numTextures == 1)
	{
		TMaterialSortGroup* group = list[0]->m_Head->m_Group;

		if (group->m_PassIndex == s_materialPassIdx)
			return group->GetOpaqueUnit(material, category);
	}


	for (unsigned int i = 0; i < num; ++i)
	{
		TMaterialSortGroupSurface* surface = list[i]->m_Head;

		while (surface)
		{
			TMaterialSortGroup* group = surface->m_Group;
			if (group->m_PassIndex == s_materialPassIdx)
			{
				unsigned int match = CompareTextures(group, textureList, numTextures);

				if (match >= 2)
				{
					return group->GetOpaqueUnit(material, category);
				}


				if (match == 1)
				{
					SetGroupTextures(group, textureList, numTextures, category);

					return surface->m_Group->GetOpaqueUnit(material, category);
				}
			}


			surface = surface->m_Next;
		}
	}


	TMaterialSortGroup* group = mCategorys[category].AddGroup(s_materialPassIdx, 0, 0);

	SetGroupTextures(group, textureList, numTextures, category);

	return group->GetOpaqueUnit(material, category);
}


TMaterialSortGroup* TMaterialSortCategory::AddGroup(unsigned int pass, int numTextures, PS2Surface** ppTextureList)
{
	TMaterialSortGroup* group = TMaterialSortManager::GetGroup();
	PS2Surface** ppSurface = group->m_Textures;
	int count = numTextures;


	while (count--)
	{
		*ppSurface++ = *ppTextureList++;
	}


	group->m_NumTextures = numTextures;
	group->m_NumUnits = 0;

	if (!m_NumGroups)
	{
		m_ListHead = m_ListTail = group;
	}
	else
	{
		m_ListTail->m_Next = group;
		m_ListTail = group;
	}

	++m_NumGroups;

	group->m_ListHead = group->m_ListTail = 0;
	group->m_Next = 0;
	group->m_PassIndex = pass;

	return group;
}

inline void TMaterialSortGroup::Render()
{
	if (m_NumTextures)
	{
		IRenderState::s_pMaterialStates->m_materialStates[0].m_texture.m_data = 0;
		IRenderState::s_pMaterialStates->m_materialStates[1].m_texture.m_data = 0;
		IRenderState::s_pMaterialStates->m_materialStates[2].m_texture.m_data = 0;
		IRenderState::s_pMaterialStates->m_materialStates[3].m_texture.m_data = 0;
		CacheTextureGroup(m_NumTextures, m_Textures);
	}
	TMaterialSortUnit* unit = m_ListHead;
	while (unit)
	{
		TMaterialSortUnit* next = unit->m_Next;
		if (unit->m_callRenderFunction)
			unit->m_callRenderFunction(unit);
		unit = next;
	}
}
void TMaterialSortCategory::Render() // NONMATCHING: needs PS2Surface::CacheTextureGroup in StdMoviePS2.h and next-unit prefetch
{
	TMaterialSortGroup* group;





	if (!m_NumGroups)
		return;

	if (m_FuncPreProcess)
		m_FuncPreProcess();





	for (unsigned int i = 0; i < 4; ++i)
	{
		group = m_ListHead;

		while (group)
		{
			if (group->m_PassIndex == i) group->Render();

			group = group->m_Next;
		}

	}

	if (m_FuncPostProcess)
		m_FuncPostProcess();
}




void TMaterialSortCategory::Combine()
{

	TMaterialSortGroup* cur_group = m_ListHead;


	while (cur_group)
	{
		TMaterialSortGroup* next = cur_group->m_Next;

		if (!next)
			break;
		if (cur_group->m_NumTextures + next->m_NumTextures <= 4)
		{

			cur_group->AddTextures(next->m_Textures, next->m_NumTextures);

			cur_group->m_ListTail->m_Next = next->m_ListHead;
			cur_group->m_ListTail = next->m_ListTail;
			cur_group->m_NumUnits += next->m_NumUnits;
			cur_group->m_Next = next->m_Next;

			--m_NumGroups;

			continue;
		}

		cur_group = next;



	}
}

bool TMaterialSortGroup::AddTextures(PS2Surface** textures, unsigned int numTextures)
{
	unsigned int num = m_NumTextures;



	for (unsigned int i = 0; i < numTextures; ++i)
	{
		bool Add = true;
		PS2Surface* curTexture = textures[i];

		for (unsigned int j = 0; j < num; ++j)
		{
			if (m_Textures[j] == curTexture)
			{
				Add = false;
				break;
			}
		}

		if (Add)
		{
			if (m_NumTextures >= 4) return false;
			m_Textures[m_NumTextures++] = curTexture;
		}
	}

	return true;
}

void TMaterialSortGroup::Clear(bool) // NONMATCHING: needs PS2Surface::m_materialSortGroupList in StdMoviePS2.h
{
	TMaterialSortUnit* unit = m_ListHead;

	for (unsigned int i = 0; i < m_NumTextures; ++i)
	{
		PS2Surface* texture = m_Textures[i];

		for (unsigned int j = 0; j < 5; ++j)
		{
			TMaterialSortGroupSurfaceList* pSortList = GetMaterialSortGroupList(texture, j);

			if (pSortList)
			{
				TMaterialSortGroupSurface* pHead = pSortList->m_Head;

				while (pHead)
				{
					pHead->m_Group = 0;
					pHead = pHead->m_Next;
				}

				pSortList->m_Head = 0;
				pSortList->m_Tail = 0;

				GetMaterialSortGroupList(texture, j) = 0;
			}
		}
	}

	while (unit)
	{
		if (unit->m_Material)
		{
			for (unsigned int j = 0; j < 5; ++j)
				unit->m_Material->m_materialSortInfo[j] = 0;
		}
		unit->m_callRenderFunction = 0;
		unit = unit->m_Next;
	}

	m_ListHead = m_ListTail = 0;
	m_NumTextures = m_NumUnits = 0;
	m_PassIndex = 0;
}
















































bool TMaterialSortGroupSurfaceList::Contain(TMaterialSortGroup* group)
{
	TMaterialSortGroupSurface* pSortSurface = m_Head;
	while (pSortSurface)
	{
		if (pSortSurface->m_Group == group) return true;


		if (pSortSurface->m_Next == pSortSurface)
			pSortSurface->m_Next = 0;

		pSortSurface = pSortSurface->m_Next;
	}

	return false;
}


















void TMaterialSortUnit::SetType(unsigned int type)
{
	m_callRenderFunction = TRenderImplementation::s_RenderData[type];

}


void TMaterialSortUnit::SetDescriptor(const TMaterial* pMaterial)
{
	TMaterialDescriptor* pDescriptor = (TMaterialDescriptor*)pMaterial->m_renderLayer.m_descriptor;


	if (pDescriptor)
	{
		unsigned int matFlags = pMaterial->m_flags & 0xe001;
		TPlatformMaterialDescriptor* pPS2Descriptor = (TPlatformMaterialDescriptor*)pDescriptor->m_lowLevelHandle;


		if (!matFlags)
		{

			m_curDescriptor = (TMaterialDescriptorData*)(pPS2Descriptor + 1);
		}
		else
		{

			int bloomToggle = 0;

			if (matFlags & 1)
			{
				bloomToggle = 1;

				pIFSBloom->bMaterialUsed = true;
			}

			unsigned int projFlags = matFlags & 0xe000;


			if (!projFlags)
			{

				m_curDescriptor = pPS2Descriptor->m_pDescData[bloomToggle][0];
			}
			else
			{
				TMaterial* pModifiedMaterial = (TMaterial*)pMaterial; // QUIRK: SetDescriptor consumes projector flags on its const input.



				if (projFlags != 0xe000)
				{
					m_curDescriptor = pPS2Descriptor->m_pDescData[bloomToggle][s_pProjectorData->m_projIndex];

					--pModifiedMaterial->m_renderLayer.m_numTextures;
				}
				else
				{

					m_curDescriptor = s_pProjectorData->m_pDescriptor;
				}

				pModifiedMaterial->m_flags &= ~0xe000;
			}
		}

	}
	else
		m_curDescriptor = 0;

	m_paletteIdx = s_curPalIndex;
}


TMaterialSortUnit* TMaterialSortGroup::GetOpaqueUnit(TMaterial* material, int category) // NONMATCHING: needs PS2Surface::m_desc in StdMoviePS2.h
{
	TMaterialSortUnit* unit = TMaterialSortManager::GetUnit();

	unit->m_Material = material;
	unit->m_texture = material->m_renderLayer.m_dLayer[0].m_texture;
	unit->m_group = this;
	unit->SetDescriptor(material);

	PS2Surface* tex = (PS2Surface*)unit->m_texture;

	if (tex && GetSurfaceBufferSize(tex) > 352)
	{

		IStandard->base.pAbort(*TString("Textures bigger than 256*256 encountered in opaque category, illegal!!!!"));
	}

	s_activeUnit = unit;

	unsigned int remapIndex = categoryRemapTbl[category];

	if (category > 0) material->m_materialSortInfo[remapIndex] = unit;













	if (!m_NumUnits)
	{
		m_ListHead = m_ListTail = unit;
	}
	else
	{
		m_ListTail->m_Next = unit;
		m_ListTail = unit;
	}

	++m_NumUnits;

	return unit;
}









































TMaterialSortUnit* TMaterialSortGroup::AddUnit(TMaterialSortUnit* activeUnit, TMaterial* material, int category)
{
	TMaterialSortUnit* unit;


	if (!activeUnit || activeUnit == m_ListTail)
	{
		unit = GetOpaqueUnit(material, category);
	}
	else
	{
		unit = TMaterialSortManager::GetUnit();

		unit->m_Material = material;
		unit->m_texture = material->m_renderLayer.m_dLayer[0].m_texture;
		unit->m_group = this;
		unit->SetDescriptor(material);

		s_activeUnit = unit;

		unsigned int remapIndex = categoryRemapTbl[category];

		if (category > 0) material->m_materialSortInfo[remapIndex] = unit;






		TMaterialSortUnit* next = activeUnit->m_Next;

		activeUnit->m_Next = unit;

		unit->m_Next = next;

		++m_NumUnits;
	}

	return unit;
}
