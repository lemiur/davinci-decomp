// Line table: RenderInterface.h, StdDynArray.hpp, StdSequenceOptimizers.hpp
#include "EMClasses.h"
#include "EGInterface.h"
#include "StdSimple.h"
bool (*s_callback_ReleaseTexture)(TETexture*);
#include "GameAPIScene.h"

#include "_Legacy_Data.h"
















































































unsigned char TMMesh::TexturesConstruct(TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)(), bool (*callback_ReleaseTexture)(TETexture*))
{
	if (m_buffersLocked)
		return 1;

	if (IStandard->base.pIF->bSlayEd)
		return 1;


	m_buffersLocked = 1;
	ConvertIndicesToHandles(callback_GetTexture, callback_GetDefaultTexture);
	s_callback_ReleaseTexture = callback_ReleaseTexture;

	return 1;
}


void TMMesh::TexturesRelease()
{
	for (int i = 0; i < m_materialManager.m_dTexture.Length(); i++)
	{
		if (i < m_materialManager.m_strTextures.m_dString.Length())
		{
			if (s_callback_ReleaseTexture)
				s_callback_ReleaseTexture(m_materialManager.m_dTextureToUnlock[i]);
			else
				IStandard->base.pIF->pRes->Unlock(m_materialManager.m_dTextureToUnlock[i]);
		}
		else
			IStandard->base.pIF->pRender->Mipmap_Destroy(m_materialManager.m_dTexture[i]);
	}

	m_buffersLocked = 0;
}





































unsigned char TMMesh::RequiresPolygonEmissionData(TMModel* pFullModel)
{
	if (bParticleChannel)
		return 1;

	if (!bShadowMesh)
		return 0;


	for (int i = 0; i < pFullModel->dMeshes.Length(); i++)
		if (pFullModel->dMeshes[i]->bParticleChannel && pFullModel->dMeshes[i] != this)
			return 0;
	return 1;

}



void TMMesh::StripData()
{
	if (!RequiresPolygonEmissionData(m_pModel))
	{

		bDataStripped = 1;
	}




}

































































void TMMesh::ComputeTangentVectorFromVertices(TMVertex& v1, TMVertex& v2, TMVertex& v3, TVector& tangent)
{
	TVector vector1; TVector vector2;
	float du1; float du2;
	TVector normal;
	TVector binormal;
	normal = (TVector)v1.m_normal + (TVector)v2.m_normal + (TVector)v3.m_normal;
	normal.Normalize();

	vector1 = v3.position - v2.position;
	vector2 = v1.position - v2.position;

	du1 = v3.uv.x - v2.uv.x;
	du2 = v1.uv.x - v2.uv.x;

	binormal = vector1 * du2 - vector2 * du1;
	binormal.Normalize();

	tangent = Cross(binormal, normal);
	tangent.Normalize();
}










unsigned char TMMesh::CheckDrawPrimitiveCalls()
{ TMSlayerShaderMaterial* pMaterial;
	for (int mat = 0; mat < materialList.Length(); mat++)
	{
		pMaterial = materialList[mat];

		for (int grp = 0; grp < pMaterial->dGroupList.Length(); grp++)
		{


			if (pMaterial->dGroupList[grp]->dTriStrips.Length() > 1)
				return 1;
		}
	}

	return 0;
}


































































































void TMMesh::ComputeTriWeights() { }
































































unsigned char TMMesh::GetRandomEmission(bool weightByArea, TVector& modelSpacePosition, TVector& modelSpaceNormal, unsigned int& numWeights, unsigned int& idBone1, unsigned int& idBone2, float& weight1, float& weight2) const
{


















































































































	const TArray<TEmissionData>& emissionData = m_dEmissionData[0];
	int count = emissionData.Length();

	if (count <= 0) return 0;

	int idx = rand() % count;
	const TEmissionData& emission = emissionData[idx];
	unsigned int w;

	modelSpacePosition.x = emission.m_pos_x * 0.125f; modelSpacePosition.y = emission.m_pos_y * 0.125f; modelSpacePosition.z = emission.m_pos_z * 0.125f;
	modelSpaceNormal.x = emission.m_nrm_x * (1.0f / 15.0f); modelSpaceNormal.y = emission.m_nrm_y * (1.0f / 15.0f); modelSpaceNormal.z = emission.m_nrm_z * (1.0f / 15.0f);

	if (emission.m_numWeights) { idBone1 = emission.m_boneIdx0; weight1 = (1.0f / 255.0f) * emission.m_boneWgt0; idBone2 = emission.m_boneIdx1; weight2 = 1.0f - weight1; w = emission.m_numWeights; } else w = 0; numWeights = w;



	return 1;
}













































































































































































void TMMesh::ComputeTangentVectors()
{
	TMSlayerShaderMaterial* pMaterial;
	int mat;
	TMGroup* pGroup;
	int grp;
	TVector tangent;
	TVector* dVertexTangent;
	int i;
	unsigned short i1;
	unsigned short i2;
	unsigned short i3;
	TMTriStrip* pStrip;
	int str;
	unsigned short idx;
	unsigned short pidx;
	unsigned short ppidx;
	int nverts;



	for (mat = 0; mat < materialList.Length(); mat++)
	{
		pMaterial = materialList[mat];
		if (!pMaterial->vertexGroup.dVertex.Length()) continue;


		nverts = pMaterial->vertexGroup.nTotalVertex; dVertexTangent = new TVector[nverts];
		for (i = 0; i < pMaterial->vertexGroup.nTotalVertex; i++)
			dVertexTangent[i].Set(0.0f, 0.0f, 0.0f);



		for (grp = 0; grp < pMaterial->dGroupList.Length(); grp++)
		{
			pGroup = pMaterial->dGroupList[grp];

			for (i = 0; i < pGroup->dTriIndices.Length() / 3; i++)
			{
				i1 = pGroup->dTriIndices[i * 3];
				i2 = pGroup->dTriIndices[i * 3 + 1];
				i3 = pGroup->dTriIndices[i * 3 + 2];




				ComputeTangentVectorFromVertices(pMaterial->vertexGroup.dVertex[i1], pMaterial->vertexGroup.dVertex[i2], pMaterial->vertexGroup.dVertex[i3], tangent);


				dVertexTangent[i1] += tangent;
				dVertexTangent[i2] += tangent;
				dVertexTangent[i3] += tangent;
			}


			for (str = 0; str < pGroup->dTriStrips.Length(); str++)
			{
				pStrip = pGroup->dTriStrips[str];

				ppidx = pStrip->dVertexList[0];
				pidx = pStrip->dVertexList[1];
				for (i = 2; i < pStrip->dVertexList.Length(); i++)
				{
					idx = pStrip->dVertexList[i];

					if ((i & 1) == 0)
						ComputeTangentVectorFromVertices(pMaterial->vertexGroup.dVertex[ppidx], pMaterial->vertexGroup.dVertex[pidx], pMaterial->vertexGroup.dVertex[idx], tangent);
					else
						ComputeTangentVectorFromVertices(pMaterial->vertexGroup.dVertex[idx], pMaterial->vertexGroup.dVertex[pidx], pMaterial->vertexGroup.dVertex[ppidx], tangent);

					dVertexTangent[idx] += tangent;
					dVertexTangent[pidx] += tangent;
					dVertexTangent[ppidx] += tangent;

					ppidx = pidx;
					pidx = idx;
				}
			}
		}

		for (i = 0; i < pMaterial->vertexGroup.nTotalVertex; i++)
			pMaterial->vertexGroup.dVertex[i].bump_tangent = TRFNormal(dVertexTangent[i]);

		delete[] dVertexTangent;
	}
}





// Not recorded: the remap step GlobalVertsToLocalVerts repeats for every index (each one compiles to a single line row).
static inline void RemapVertex(unsigned short& index, int* dRemap, const TMeshVertexGroup& src, TMeshVertexGroup& dst)
{
	if (dRemap[index] == -1)
	{
		if (src.dVertexRigid.Length())
			dRemap[index] = dst.dVertexRigid.Add(src.dVertexRigid[index]);
		else
		{
			dRemap[index] = dst.dVertex.Add(src.dVertex[index]);
			if (src.dBoneAssoc.Length())
				dst.dBoneAssoc.Add(src.dBoneAssoc[index]);
		}
	}
	index = dRemap[index];
}

void TMMesh::GlobalVertsToLocalVerts(TMeshVertexGroup& src) // NONMATCHING: retail reloads s_dLegacyMaterial[i] (and materialList[i]) for the nTotalVertex store on lines 918 and 954, ours keeps the pointer: 8 bytes short
{


	if (s_dLegacyMaterial.Length())
	{
		int* dRemap = new int[src.nTotalVertex];
		for (int i = 0; i < s_dLegacyMaterial.Length(); i++)
		{
			TArray<TVector2> dUV;


			for (int j = 0; j < src.nTotalVertex; j++)
				dRemap[j] = -1;

			for (int j = 0; j < s_dLegacyMaterial[i]->dGroupList.Length(); j++)
			{
				TMGroup* pGroup = s_dLegacyMaterial[i]->dGroupList[j];
				for (int k = 0; k < pGroup->dTriIndices.Length(); k++)
					RemapVertex(pGroup->dTriIndices[k], dRemap, src, s_dLegacyMaterial[i]->vertexGroup);

				for (int k = 0; k < pGroup->dTriStrips.Length(); k++)
				{
					TMTriStrip* pStrip = pGroup->dTriStrips[k];
					for (int l = 0; l < pStrip->dVertexList.Length(); l++)
						RemapVertex(pStrip->dVertexList[l], dRemap, src, s_dLegacyMaterial[i]->vertexGroup);
				}
			}

			if (dUV.Length()) // QUIRK: dUV is never populated; this branch is dead and dSecondaryUV is always cleared
			{
				s_dLegacyMaterial[i]->vertexGroup.dSecondaryUV = new TVector2[dUV.Length()];
				MemCpy(s_dLegacyMaterial[i]->vertexGroup.dSecondaryUV, dUV.Data(), dUV.Length() * sizeof(TVector2));
			}
			else
				s_dLegacyMaterial[i]->vertexGroup.dSecondaryUV = 0;

			s_dLegacyMaterial[i]->vertexGroup.nTotalVertex = s_dLegacyMaterial[i]->vertexGroup.dVertexRigid.Length() < s_dLegacyMaterial[i]->vertexGroup.dVertex.Length() ? s_dLegacyMaterial[i]->vertexGroup.dVertex.Length() : s_dLegacyMaterial[i]->vertexGroup.dVertexRigid.Length();
		}
	}
	else
	{
		int* dRemap = new int[src.nTotalVertex];
		for (int i = 0; i < materialList.Length(); i++)
		{
			TArray<TVector2> dUV;


			for (int j = 0; j < src.nTotalVertex; j++)
				dRemap[j] = -1;

			for (int j = 0; j < materialList[i]->dGroupList.Length(); j++)
			{
				TMGroup* pGroup = materialList[i]->dGroupList[j];
				for (int k = 0; k < pGroup->dTriIndices.Length(); k++)
					RemapVertex(pGroup->dTriIndices[k], dRemap, src, materialList[i]->vertexGroup);

				for (int k = 0; k < pGroup->dTriStrips.Length(); k++)
				{
					TMTriStrip* pStrip = pGroup->dTriStrips[k];
					for (int l = 0; l < pStrip->dVertexList.Length(); l++)
						RemapVertex(pStrip->dVertexList[l], dRemap, src, materialList[i]->vertexGroup);
				}
			}

			if (dUV.Length())
			{
				materialList[i]->vertexGroup.dSecondaryUV = new TVector2[dUV.Length()];
				MemCpy(materialList[i]->vertexGroup.dSecondaryUV, dUV.Data(), dUV.Length() * sizeof(TVector2));
			}
			else
				materialList[i]->vertexGroup.dSecondaryUV = 0;

			materialList[i]->vertexGroup.nTotalVertex = materialList[i]->vertexGroup.dVertexRigid.Length() < materialList[i]->vertexGroup.dVertex.Length() ? materialList[i]->vertexGroup.dVertex.Length() : materialList[i]->vertexGroup.dVertexRigid.Length();
		}
	}
}



// UNWRITTEN: void TMMesh::ConvertIndicesToHandles(TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)())
// {
//   TArray& dDesc;
//   void* desc[128];
//   int i;
//   int i;
//   int idx;
//   TMaterialDescriptor* descptor;
//   TMaterialDescriptor* newDesc;
//   int i;
//   TETexture* pTexture;
//   char pString[256];
//   int len;
//   int idx;
//   char* pScan;
//   char* pTarget;
//   int scan;
//   TFileName fn;
//   int i;
//   void* handle;
//   TTrivialMemoryPool* pSave;
//   int i;
//   TMaterial& mat;
//   int j;
//   int idx;
//   int iTexIndex;
//   TArray dFullPaths;
//   signed char @19831;
























































































































































































// }
