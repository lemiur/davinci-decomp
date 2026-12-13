// MeshRenderData.cpp -- the platform render-data dispatch shared by the mesh renderers.

#include "MeshRenderData.h"

namespace TPlatformRenderData
{
	int s_platform;





























































































































































































































































































































































































int IsNoSortMaterial(TMMesh* pMesh, TArray<TMaterial*>* dMaterialOverride) // NONMATCHING: the first path's return-0 tail-merges with the final return; retail keeps two exits
{
	if (dMaterialOverride && dMaterialOverride->Length())
	{


		for (int i = 0; i < dMaterialOverride->Length(); i++)
		{


			if (((*dMaterialOverride)[i] ? (*dMaterialOverride)[i]->m_flags : pMesh->m_dMaterial[i].m_flags) & 0x1000)
			{
				return 1;
			}

		}
		return 0;
	}


	int nMaterials = pMesh->m_dMaterial.Length();

	for (int i = 0; i < nMaterials; i++)
	{


		if (pMesh->m_dMaterial[i].m_flags & 0x1000)
		{
			return 1;
		}

	}

	return 0;
}


// UNWRITTEN: /* static */ unsigned char TPlatformRenderData::GetPS2DataUploadFlags(const TMMesh* pMesh, TArray<TMaterial*>* dMaterialOverride, TEMMeshInst* pScan, unsigned int materialVisibility, unsigned char* sectorMaterialTest)
// {
//   unsigned char dataToLoad;
//   TMMesh* pThisMesh;
//   int iEndIndex;
//   int i;
//   TMaterialDescriptor* pDescriptor;
//   TPlatformMaterialDescriptor* pPS2Descriptor;
//   int iEndIndex;
//   int i;
//   TMaterialDescriptor* pDescriptor;
//   TPlatformMaterialDescriptor* pPS2Descriptor;
//   TArray s_dEmptyMaterial;
//   signed char @18716;



















































































// }




// UNWRITTEN: /* static */ void TPlatformRenderData::Generic_Render(const TMMesh* pMesh, TArray<TMaterial*>* dMaterialOverride, const TMeshAttributes* pAttributes, bool wireframe, unsigned int materialVisibility, int partialRenderData, bool bSectorMesh, unsigned char* sectorMaterialTest)
// {
//   unsigned char firstMaterial;
//   int i;
//   int iStartIndex;
//   int iEndIndex;
//   int i;




































































































































// }



void InitializeRenderableData(void* handle, bool)
{
	if (s_platform == 0) s_platform = 2;

	switch (s_platform)
	{
	case 1:
		break;

	case 2:
		// The PS2 renderer allocates its render groups on the first bind.

		PS2_InitializeRenderableData(handle);
		break;
	}


}


void UninitializeRenderableData(void* handle)
{
	if (s_platform == 0) s_platform = 2;

	switch (s_platform)
	{
	case 1:
		break;

	case 2:
		// The PS2 renderer frees its render groups here.

		PS2_UninitializeRenderableData(handle);
		break;
	}


}


void Serialize(TArchive& archive, void*& handle)
{
	if (s_platform == 0) s_platform = 2;

	if (archive.version >= 0x9000d)
	{
		bool valid = handle != 0;
		archive << valid;
		if (!valid) return;
	}

	switch (s_platform)
	{
	case 1:
		break;

	case 2:
		// The PS2 renderer keeps its render-group array behind the handle.

		PS2_Serialize(archive, handle);
		break;
	}


}


void Delete(void*& handle)
{
	if (s_platform == 0) s_platform = 2;

	switch (s_platform)
	{
	case 1:
		break;

	case 2:
		// PS2_Delete frees the render groups, then the group array.

		PS2_Delete(handle);
		break;
	}


}



// UNWRITTEN: /* static */ void TPlatformRenderData::GenerateDescriptor(TMaterialDescriptor& dst, EMaterialType type)
// {













// }

































































































void* BindMeshLight(int id, const TMMesh* pMesh, int iMaterial, TColor& ambientIfFail)
{
	return PS2_BindMeshLight(id, pMesh, iMaterial, ambientIfFail);
}









void ReleaseMeshLight(TMeshLightInfo*) { }

int TriangleCount(const TMaterial& material)
{
	return PS2_TriangleCount(material);
}






















unsigned char DescriptorTypeInAlphaGroup(EMaterialType type)
{
	switch (type)
	{
	case R_MATERIAL_OPAQUE_SINGLETEXTURE:
	case R_MATERIAL_SPECULAR_REFLECTIVE_TEXTURE:
	case R_MATERIAL_OPAQUE_DUALTEXTURE:
	case R_MATERIAL_SCALE_DUALTEXTURE:
	case R_MATERIAL_COLORLIGHTMAP:
	case R_MATERIAL_MONOLIGHTMAP:
	case R_MATERIAL_BUMPMAP:
	case R_MATERIAL_COLORLIGHTMAP_DUALTEXTURE:
	case R_MATERIAL_ALPHA_GLOW:
	case R_MATERIAL_ENVIRONMENTAL_REFLECTIVE_TEXTURE:
	case R_MATERIAL_OPAQUE_SINGLETEXTURE_UNLIT:
		return 0;

	case R_MATERIAL_BLEND_SINGLETEXTURE:
	case R_MATERIAL_ADD_SINGLETEXTURE:
	case R_MATERIAL_BLEND_SINGLETEXTURE_UNLIT:
	case R_MATERIAL_ADD_SINGLETEXTURE_UNLIT:
	case R_MATERIAL_SPECULAR_REFLECTIVE_TRANSLUCENT_TEXTURE:
	case R_MATERIAL_ENVIRONMENTAL_REFLECTIVE_TRANSLUCENT_TEXTURE:
	case R_MATERIAL_SCREEN_DISTORT_UVS:
	case R_MATERIAL_SCREEN_DISTORT_NORMALS:
	case R_MATERIAL_SCREEN_DISTORT_HEATHAZE:
	case R_MATERIAL_BLEND_OPAQUE_SINGLETEXTURE:
	case R_MATERIAL_BLEND_OPAQUE_SINGLETEXTURE_UNLIT:
		return 1;

	case R_MATERIAL_PROJECTIVE:
	default: break;
	}
	return 0;
}







void RenderCachedScreenDistortionMeshes() { }







void RenderCachedHeatHazeMeshes() { }










int __Util_BinarySearch(TArray<TMeshLightInstanceRef>& dRef, int handle)
{
	int iLeft = 0, iRight = dRef.Length() - 1;
	if (dRef[iLeft].m_handle
		== handle)
		return 0;
	if (dRef[iRight].m_handle == handle)
		return iRight;


	for (;;)
	{
		int iMid = (iLeft + iRight) >> 1;
		if (iMid == iLeft)
			return -1;

		if (dRef[iMid].m_handle < handle)
		{
			iLeft = iMid;
		}
		else if (handle < dRef[iMid].m_handle)
		{
			iRight = iMid;
		}
		else
			return iMid;
	}






}
}
