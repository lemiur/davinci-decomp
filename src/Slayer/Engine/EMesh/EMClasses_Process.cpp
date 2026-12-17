// Line table: RenderInterface.h, StdDynArray.hpp, StdSequenceOptimizers.hpp
#include "EMClasses.h"






















































































// UNWRITTEN: unsigned char TMMesh::TexturesConstruct(TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)(), bool (*callback_ReleaseTexture)(TETexture*))
// {












// }


// UNWRITTEN: void TMMesh::TexturesRelease()
// {
//   int i;













// }





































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
































































// UNWRITTEN: /* static */ void TMMesh::ComputeTangentVectorFromVertices(TMVertex& v1, TMVertex& v2, TMVertex& v3, TVector& tangent)
// {
//   TVector vector1;
//   TVector vector2;
//   float du1;
//   float du2;
//   TVector normal;
//   TVector binormal;













// }










unsigned char TMMesh::CheckDrawPrimitiveCalls() // NONMATCHING: register colouring only, 21/30 words, same 120 B/CFG/lines: retail colours mat=t0, pMaterial=t1 and emits the nItem>=2 compare as slti at,v0,2 (blt temp); ours colours mat=t1, pMaterial=t0 and slti v0,v0,2; permuter unavailable
{ TMSlayerShaderMaterial* pMaterial;
	for (int mat = 0; mat < materialList.Length(); mat++)
	{
		pMaterial = materialList[mat];

		for (int grp = 0; grp < pMaterial->dGroupList.Length(); grp++)
		{


			if (2 <= pMaterial->dGroupList[grp]->dTriStrips.Length())
				return 1;
		}
	}

	return 0;
}


































































































void TMMesh::ComputeTriWeights() { }
// UNWRITTEN: /* static */ void TMMesh::ComputeTriWeights() { }
































































// UNWRITTEN: unsigned char TMMesh::GetRandomEmission(bool, TVector& modelSpacePosition, TVector& modelSpaceNormal, unsigned int& numWeights, unsigned int& idBone1, unsigned int& idBone2, float& weight1, float& weight2) const
// {
//   TArray& emissionData;
//   int idx;

































































































































// }













































































































































































// UNWRITTEN: void TMMesh::ComputeTangentVectors()
// {
//   TMSlayerShaderMaterial* pMaterial;
//   int mat;
//   TMGroup* pGroup;
//   int grp;
//   TVector tangent;
//   TVector* dVertexTangent;
//   int i;
//   unsigned short i1;
//   unsigned short i2;
//   unsigned short i3;
//   TMTriStrip* pStrip;
//   int str;
//   unsigned short idx;
//   unsigned short pidx;
//   unsigned short ppidx;
//   int nverts;



































































// }






















// UNWRITTEN: void TMMesh::GlobalVertsToLocalVerts(TMeshVertexGroup& src)
// {
//   int* dRemap;
//   int i;
//   TArray dUV;
//   int j;
//   int j;
//   TMGroup* pGroup;
//   int k;
//   int k;
//   TMTriStrip* pStrip;
//   int l;
//   int* dRemap;
//   int i;
//   TArray dUV;
//   int j;
//   int j;
//   TMGroup* pGroup;
//   int k;
//   int k;
//   TMTriStrip* pStrip;
//   int l;






















































// }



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
