// MeshRenderData_PS2.cpp -- the PS2 platform render-data implementation.

#include "MeshRenderData.h"
#include "MeshRenderData_PS2.h"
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
















































// UNWRITTEN: /* static */ void TPlatformRenderData::PS2_Render(const TMaterial& material, const TMeshAttributes* pAttributes, bool, const TMMesh* pMesh, int iMaterial, bool bSectorMesh, bool)
// {
//   unsigned int category;
//   TMaterialDescriptor* pDescriptor;
//   int opaqueRemap;
//   void* unitMesh;
//   unsigned int meshType;
//   int numPasses;
//   void* textures[4];
//   unsigned short numTextures;
//   TMaterial* pModifiedMaterial;
//   TProjectorPassData* pProjPass;
//   TLayer* pLayer;
//   int i;
//   int passIndex;
//   unsigned short numTextures;
//   int textureIndex;
//   TLayer* pLayer;
//   int i;
//   TMaterial* pMaterial;
//   void* curDescriptor;
//   unsigned int oldFlags;
//   int numTextures;


































































































































































































































// }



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
