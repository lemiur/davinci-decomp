// Line table: StdHashString.h, StdDynArray.hpp, StdDynArray.h
#include "SceneMeshModelInstance.h"

bool TMeshModel::s_baseLoadComplete;










































































































// UNWRITTEN: void TStreamingStub_Mesh::Initialize(TMeshModel* pSource, int iSegment)
// {
//   int i;
//   int i;
//   TSubMesh* pDst;
//   TMMesh* pSrc;
//   int j;
//   int j;
//   int iTextureIndex;










































































// }


// UNWRITTEN: void TStreamingStub_Mesh::Serialize(TArchive& archive)
// {
//   int i;























// }



TIDString TStreamingStub_Mesh::Mesh_Name(int iMesh) const
{
	return m_stringTable[m_dMesh[iMesh].m_name];
}



const char* TStreamingStub_Mesh::Mesh_NameCharPtr(int iMesh) const
{
	return m_stringTable[m_dMesh[iMesh].m_name];
}



int TStreamingStub_Mesh::Mesh_Polys(int iMesh) const
{
	return m_dMesh[iMesh].m_nTriangle;
}



int TStreamingStub_Mesh::Mesh_MatCount(int iMesh) const
{
	return m_dMesh[iMesh].m_nMaterial;
}


void TStreamingStub_Mesh::Mesh_BoundSphere(int iMesh, TVector& vector, float& radius) const
{

	vector = m_dMesh[iMesh].m_sphereCenter;
	radius = m_dMesh[iMesh].m_sphereRadius;
}











bool TStreamingStub_Mesh::Mesh_IsShadow(int iMesh) const
{
	return m_dMesh[iMesh].m_shadow;
}



bool TStreamingStub_Mesh::Mesh_Distortion(int iMesh) const
{
	return m_dMesh[iMesh].m_containsDistortionMaterial;
}






const char* TStreamingStub_Mesh::Mesh_TextureName(int iMesh, int iMaterial, const TMeshModel*) const // NONMATCHING: register choice in the TSubMesh index arithmetic (retail loads m_dMesh first into v1)
{
	return m_stringTable[m_dMesh[iMesh].m_textureNameFirstIndex + iMaterial];
}
















// UNWRITTEN: TMeshModel::TMeshModel()
// {
















// }



// UNWRITTEN: TMeshModel::~TMeshModel()
// {
//   int i;






















// }



// UNWRITTEN: void TMeshModel::_Stream_In(TArchive* pArchive, const TFileName* filename, TTrivialMemoryPool* pMemoryPool)
// {
//   TMMSHFile file;
//   int i;
//   int i;
//   int i;

































// }



// UNWRITTEN: void TMeshModel::_Stream_Out(bool unloadFromMemory)
// {
//   int i;
















// }




bool TMeshModel::Loaded() const
{
	return m_loaded ? (m_basis.m_associatedSegment < 0 || s_baseLoadComplete) : false;


}



// UNWRITTEN: TMeshModelInstance* TMeshModel::CreateRenderableData(unsigned int key, bool IsSimpleMesh) const
// {
//   TMeshModel* pThisMutable;
//   TSceneBoneAnimImp* pIAnim;









// }



















// UNWRITTEN: unsigned char TMeshModel::TexturesConstruct(const TString&, TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)(), bool (*callback_ReleaseTexture)(TETexture*))
// {
//   int m;
//   TMMesh* pMesh;















// }



void TMeshModel::TexturesRelease()
{
	if (m_pMeshes)


		for (int m = m_nMeshes - 1; m >= 0; m--)
		{
			if (TMMesh* pMesh = m_pMeshes[m])
			{
				if (pMesh) // QUIRK: retail tests the mesh pointer twice (branches at lines 498 and 500)
					pMesh->TexturesRelease();
			}
		}
}



// UNWRITTEN: void TMeshModel::MergeBoneAnim(TCBoneAnim* pTree, short idx, bool fHash)
// {























// }



// UNWRITTEN: void TMeshModel::MergeBoneAnimList(TCBoneAnim** dAnim, int nAnim)
// {
//   int i;
//   TCBoneAnim* pTree;
//   int i;
//   int i;


























// }



// UNWRITTEN: /* static, or a member that never reads this */ void* TMeshModel::SerializeInBanFile(const TFileName&, TArchive& archive)
// {
//   unsigned int version;
//   int size;
//   unsigned char* pBuffer;
//   TCBanFile* pBan;























// }



// UNWRITTEN: short TMeshModel::BindAdditionalBoneAnim(TCBoneAnim* pAnim, bool bCinematic)
// {
//   int i;
//   int nBoneAnims;
//   short index;



























// }


// UNWRITTEN: TCBanFile* TMeshModel::PreBindBoneAnims(int nBoneAnims, TCBoneAnim** pAnims, const TArray<const char*>& dPackages, int nNames, const char** pNames, const TArray<const char*>* dOverloadDir, float verticalOffset, bool forceBindZero)
// {
//   TFileName fileName;
//   unsigned char packReadMode;
//   TCBanFile* pBanFile;
//   unsigned char meshOutdated;
//   unsigned char outdated;
//   int i;
//   TString animName;
//   int delta;
//   TArray dAllAnim;
//   TArray dAnimNames;
//   TArray dNoMatch;
//   TString message;
//   int j;
//   TArray dBound;
//   short i;
//   TCBoneAnim* pAnim;
//   TCBoundBoneAnim* pBound;
//   int j;
//   TString animName;
//   TFileWrite fileOut;
//   TArchiveWriteFile archive;
//   TCBanFile* pNewBan;
//   int i;
//   TCBanFile* pReturn;







































































































































































































// }


// UNWRITTEN: void TMeshModel::SetAllowableNumAnims(int count, bool fHash)
// {










// }


// UNWRITTEN: void TMeshModel::BindBoneAnims(int nBoneAnims, TCBoneAnim** pAnims, TCBanFile* pBanFile)
// {
//   TResourceManager* pResMan;
//   int i;
//   int i;
//   unsigned short i;
//   TString animName;
//   TFileName fileName;
















































// }
































// UNWRITTEN: void TMeshModel::InitFromMeshData(TMMesh** pMeshes, int nMeshes, bool skinned)
// {
//   int i;
//   int end;



































// }













// UNWRITTEN: void TMeshModel::InitFacialBoneList()
// {
//   int i;
//   int end;
//   TIDString& nodeName;
//   TFacialBoneGroup* endFacialBones;
//   TFacialBoneGroup* p;
//   TFacialBoneGroup facialBones[60];
//   signed char @21374;




































































































































// }























// UNWRITTEN: /* static, or a member that never reads this */ TMeshModel* TMeshModel::CreateFromStub(TArchive& archive, const TFileName&, const char* pNameOnly)
// {








// }



// UNWRITTEN: /* static */ TMeshModel* TMeshModel::Create(TArchive& archive, const TFileName& filename, int iSegment)
// {
//   TMMSHFile meshFile;
//   int i;
//   int i;

































// }




bool TMeshModel::UsesBones() const
{
	return m_basis.m_nBone > 1;
}





int TMeshModel::QueryMeshCount() const { return m_basis.m_nMesh; }






TMMesh* TMeshModel::QueryMesh(int idx) const
{
	return m_pMeshes[idx];
}

















int TMeshModel::QueryBoneCount() const { return m_basis.m_nBone; }




TCBone* TMeshModel::QueryBone(int idx) const
{
	return m_pSkinned->m_dBone[idx];
}

// UNWRITTEN: unsigned char TMeshModel::QueryBoneIndex(const TIDString& pName, short& index) const
// {













// }




TFacialAnimationBoneList* TMeshModel::QueryFacialBoneList()
{
	return m_pSkinned->m_pFacialBoneList;
}




// UNWRITTEN: unsigned char TMeshModel::QueryAnimIndex(const char* pName, short& index) const
// {









// }



int TMeshModel::QueryBoneAnimCount() const
{
	return m_pSkinned->dBoneAnims.Length();
}



TCBoneAnim* TMeshModel::QueryBoneAnim(int idx) const
{
	return m_pSkinned->dBoneAnims[idx];
}


// UNWRITTEN: void TMeshModel::ClearBoneAnims()
// {


























// }




TCBoundBoneAnim* TMeshModel::QueryBoundBoneAnim(int idx) const
{
	return m_pSkinned->dBoundBoneAnims[idx];
}




void TMeshModel::SetBANFile(TCBanFile* pFile)
{
	m_pSkinned->m_pBanFile = pFile;
}



bool TMeshModel::QueryLocalBoundingBox(int iMesh, TBoundBox& box) const
{
	box.m_vMin = m_basis.m_dMesh[iMesh].m_boundBoxMin;
	box.m_vMax = m_basis.m_dMesh[iMesh].m_boundBoxMax;
	return true;
}


bool TMeshModel::QueryLocalBoundingSphere(int iMesh, TVector& center, float& radius) const
{
	center = m_basis.m_dMesh[iMesh].m_sphereCenter;
	radius = m_basis.m_dMesh[iMesh].m_sphereRadius;
	return true;
}






























// UNWRITTEN: void TMeshModel::BindNewAnim(TCBoneAnim* pAnim)
// {
//   unsigned char tempArray[512];
//   unsigned short animBone;
//   short index;




















// }
