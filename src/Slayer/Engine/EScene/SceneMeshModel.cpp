// Line table: StdHashString.h, StdDynArray.hpp, StdDynArray.h
#include "SceneMeshModelInstance.h"
#include <algorithm>
#include "ESMModelStaticInst.h"
#include "EGInterface.h"
bool TMeshModel::s_baseLoadComplete;
#include "EMBoneName.h"
#include "EMClasses.h"






































































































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


void TStreamingStub_Mesh::Serialize(TArchive& archive)
{
	archive << m_modelTransformIsIdentity;
	if (!m_modelTransformIsIdentity)
	{
		if (archive.IsReading())
			m_pModelTransform = new TMatrix4;
		m_pModelTransform->Serialize(archive);
	}
	archive << m_associatedSegment;
	archive << m_hasAlphaChannel;
	archive << m_hasAlphaDescriptors;
	archive << m_nMesh;
	archive << m_nBone;
	archive << m_stringTable;

	if (archive.IsReading())
	{
		m_dMesh = new TSubMesh[m_nMesh];
		m_rebindedMaterials = false;
	}

	for (int i = 0; i < m_nMesh; i++)
	{
		archive.Serialize(&m_dMesh[i], sizeof(TSubMesh));
	}
}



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
















TMeshModel::TMeshModel()
{




	m_hAppData = 0;
	m_pSkinned = 0;

	m_loaded = true;

	m_nMeshes = 0;
	m_pMeshes = 0;

	m_hasBoneAnimBindings = false;

	m_pFileName = 0;
	m_pNameOnly = 0;
}



TMeshModel::~TMeshModel() // NONMATCHING: retail inlines ~THashAllocator, which StdHashString.h:65 defines without inline (shared header; matches with it)
{
	if (m_pMeshes)
		for (int i = m_nMeshes - 1; i >= 0; i--)
			delete m_pMeshes[i];


	if (m_pSkinned)
	{
		delete m_pSkinned->m_pAnimHash;

		delete m_pSkinned->m_pAnimHashNode;

		delete[] (unsigned char*)m_pSkinned->m_pBanFile;

		ClearAndDelete(m_pSkinned->m_dSkeletonMappingRawData);

		ClearAndDelete(m_pSkinned->m_dBone);

		delete m_pSkinned->m_pFacialBoneList;

		delete m_pSkinned;
	}

	TMeshModelInstance::TemplateWasDeleted(this);
}



void TMeshModel::_Stream_In(TArchive* pArchive, const TFileName* filename, TTrivialMemoryPool* pMemoryPool)
{
	m_loaded = true;

	if (pArchive)
	{

		TMMSHFile file;

		IStandard->base.m_pMemoryPool = pMemoryPool;
		file.Serialize(*pArchive);
		IStandard->base.m_pMemoryPool = 0;

		if (file.ModelList.Length() == 1)
		{
			for (int i = 0; i < m_nMeshes; i++)
				m_pMeshes = &file.ModelList[0]->dMeshes[0];
		}
		else
		{
			for (int i = 1; i < file.ModelList.Length(); i++)
			{
				file.ModelList[0]->dMeshes.Add(file.ModelList[i]->dMeshes[0]);
				file.ModelList[i]->dMeshes.Remove(0);
			}

			m_pMeshes = &file.ModelList[0]->dMeshes[0];
		}


		for (int i = 0; i < m_nMeshes; i++)
		{
			m_pMeshes[i]->m_pModel->filename = *filename;
			m_pMeshes[i]->TexturesConstruct(0, 0, 0);
		}

		m_pFileName = &m_pMeshes[0]->m_pModel->filename;
		m_pNameOnly = m_pFileName->GetFile();
	}
}



void TMeshModel::_Stream_Out(bool unloadFromMemory)
{	int nBones = m_basis.m_nBone; // the count is held across the name lookup (no row of its own); the debug info does not record it
	if (nBones > 1)
		IStandard->base.pAbort(TString("You are attempting to 'stream' a skinned mesh (filename %s, bone count = %d), and this will break the streaming system!  Make sure this mesh is marked to _not_ stream", Name(), nBones).GetBufPtr());
	m_loaded = false;

	m_basis.m_rebindedMaterials = false;

	if (unloadFromMemory)
	{

		for (int i = m_nMeshes - 1; i >= 0; i--)
		{

			delete m_pMeshes[i];
		}
		m_pMeshes = 0;
		m_pFileName = 0;
	}
}




bool TMeshModel::Loaded() const
{
	return m_loaded ? (m_basis.m_associatedSegment < 0 || s_baseLoadComplete) : false;


}



TMeshModelInstance* TMeshModel::CreateRenderableData(unsigned int key, bool IsSimpleMesh) const
{
	TMeshModel* pThisMutable = const_cast<TMeshModel*>(this);

	TMeshModelInstance* pInstance; if (IsSimpleMesh) pInstance = new TMeshModelInstance(pThisMutable); else if (m_basis.m_nBone > 1) pInstance = new TMeshAnimModelInstance(pThisMutable); else pInstance = new TESMModelStaticInst(pThisMutable); pInstance->SetBaseMesh(0); // one recorded row for the whole creation
	if (m_basis.m_nBone > 1)
	{
		TSceneBoneAnimImp* pIAnim = static_cast<TSceneBoneAnimImp*>(gI->pBoneAnim);
		if (pIAnim && key)
			pIAnim->AddModel(key, pThisMutable, static_cast<TMeshAnimModelInstance*>(pInstance));
	}

	return pInstance;
}



















bool TMeshModel::TexturesConstruct(const TString&, TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)(), bool (*callback_ReleaseTexture)(TETexture*))
{
	if (!m_pMeshes)
		return true;


	if (m_pSkinned)
		InitFacialBoneList();

	for (int m = 0; m < m_nMeshes; m++)
	{
		if (TMMesh* pMesh = m_pMeshes[m])
		{
			pMesh->TexturesConstruct(callback_GetTexture, callback_GetDefaultTexture, callback_ReleaseTexture);
			if (!pMesh->bShadowMesh)
				pMesh->StripData();
		}
	}
	return true;
}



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



void TMeshModel::MergeBoneAnim(TCBoneAnim* pTree, short idx, bool fHash)
{

	m_pSkinned->dBoneAnims[idx] = pTree;

	if (!pTree) return;


	if (m_pSkinned->m_pAnimHash && fHash)


		m_pSkinned->m_pAnimHash->Insert(pTree->name, idx);



	if (m_pSkinned->m_dBone.Length() > 1)
	{
		TMBoneName::s_pErrorAnim = pTree->name;
		BindNewAnim(pTree);
		TMBoneName::s_pErrorAnim = 0;
	}




}



void TMeshModel::MergeBoneAnimList(TCBoneAnim** dAnim, int nAnim)
{

	if (m_pSkinned->m_dBone.Length() > 1)
	{
		if (m_pSkinned->m_pAnimHash)
		{
			for (int i = 0; i < nAnim; i++)
			{
				TCBoneAnim* pTree = dAnim[i];
				m_pSkinned->dBoneAnims[i] = pTree;
				if (!pTree) continue;


				m_pSkinned->m_pAnimHash->Insert(pTree->name, i);
			}
		}

		for (int i = 0; i < nAnim; i++)
		{

			m_pSkinned->dBoneAnims[i] = dAnim[i];
			BindNewAnim(dAnim[i]);
		}

		return;
	}


	for (int i = 0; i < nAnim; i++)
		MergeBoneAnim(dAnim[i], i, true);

}



/* static */ void* TMeshModel::SerializeInBanFile(const TFileName&, TArchive& archive)
{
	unsigned int version = 0;
	archive << version;


	if (version < Version_GetTech())
		return 0;


	int size = 0;
	archive << size;


	unsigned char* pBuffer = new unsigned char[size];

	TCBanFile* pBan = (TCBanFile*)pBuffer;
	pBan->version = version;
	pBan->size = size;




	archive.Serialize(pBuffer + 8, size - 8); // the rest of the file after the version and size words




	return pBan;
}



short TMeshModel::BindAdditionalBoneAnim(TCBoneAnim* pAnim, bool bCinematic)
{



	for (int i = 0; i < m_pSkinned->dBoneAnims.Length(); i++)
		if (m_pSkinned->dBoneAnims[i] == pAnim)
			return i;

	int nBoneAnims = m_pSkinned->dBoneAnims.Length() + 1;
	m_hasBoneAnimBindings = true;

	short index = m_pSkinned->dBoneAnims.Length();


	m_pSkinned->dBoneAnims.SetLength(nBoneAnims, 0);
	m_pSkinned->dBoneAnims[nBoneAnims - 1] = 0;


	SetAllowableNumAnims(nBoneAnims, false);


	MergeBoneAnim(pAnim, index, false);


	m_pSkinned->dBoundBoneAnims.SetLength(nBoneAnims, 0);
	m_pSkinned->dBoundBoneAnims[index] = 0;


	m_pSkinned->dBoundBoneAnims[index] = TCBoundBoneAnim::BindAnim(index, pAnim, *this, bCinematic, 0.0f, false);

	return index;
}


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


void TMeshModel::SetAllowableNumAnims(int count, bool fHash) // NONMATCHING: retail inlines THashString(bool, THashAllocator*), which StdHashString.h:111 defines without inline (shared header; matches with it)
{





	if (!gI->bSlayEd && fHash)
	{
		m_pSkinned->m_pAnimHashNode = new THashAllocator<short>(count);
		m_pSkinned->m_pAnimHash = new THashString<short, 83>(false, m_pSkinned->m_pAnimHashNode);
	}
}


// UNWRITTEN: void TMeshModel::BindBoneAnims(int nBoneAnims, TCBoneAnim** pAnims, TCBanFile* pBanFile)
// {
//   TResourceManager* pResMan;
//   int i;
//   int i;
//   unsigned short i;
//   TString animName;
//   TFileName fileName;
















































// }
































void TMeshModel::InitFromMeshData(TMMesh** pMeshes, int nMeshes, bool skinned)
{
	m_nMeshes = nMeshes;
	m_pMeshes = pMeshes;


	if (skinned)
	{
		m_pSkinned = new TSkinnedData;
		TCBone::DefineFromBaseMesh(this, m_pMeshes[0], 0, m_pSkinned->m_dBone, m4Identity);
	}

	if (m_pSkinned)
	{
		m_pSkinned->m_BoneNames.Reserve(m_pSkinned->m_dBone.Length());
		for (int i = 0, end = m_pSkinned->m_dBone.Length(); i != end; i++)
			m_pSkinned->m_BoneNames.Add(m_pSkinned->m_dBone[i]->pNodeName);
	}





















}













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























/* static */ TMeshModel* TMeshModel::CreateFromStub(TArchive& archive, const TFileName&, const char* pNameOnly)
{
	TMeshModel* pModel = new TMeshModel;
	pModel->m_pFileName = 0;
	pModel->m_pNameOnly = pNameOnly;
	pModel->m_basis.Serialize(archive);

	pModel->InitFromMeshData(0, pModel->m_basis.m_nMesh, false);
	pModel->m_loaded = false;
	return pModel;
}



TMeshModel* TMeshModel::Create(TArchive& archive, const TFileName& filename, int iSegment) // NONMATCHING: retail holds the model count's address in s3 for the first test (one extra instruction); 141/153 aligned
{

	TMMSHFile meshFile;
	meshFile.Serialize(archive);




	TMeshModel* pModel = new TMeshModel; // not recorded in the debug info





	if (meshFile.ModelList[0]->bUseRigidVertexLists && meshFile.ModelList.Length() > 1)
	{
		meshFile.ModelList[0]->dMeshes.SetLength(meshFile.ModelList.Length(), 0);
		for (int i = 1; i < meshFile.ModelList.Length(); i++)
		{
			meshFile.ModelList[0]->dMeshes[i] = meshFile.ModelList[i]->dMeshes[0];
			meshFile.ModelList[i]->dMeshes.Remove(0);
		}
	}




	pModel->m_pFileName = &meshFile.ModelList[0]->filename;
	pModel->m_pNameOnly = pModel->m_pFileName->GetFile();

	for (int i = 0; i < meshFile.ModelList.Length(); i++)
		meshFile.ModelList[i]->filename = filename;

	pModel->InitFromMeshData(&meshFile.ModelList[0]->dMeshes[0], meshFile.ModelList[0]->dMeshes.Length(), meshFile.ModelList[0]->dBones.Length() > 1);

	pModel->m_basis.Initialize(pModel, iSegment);
	return pModel;
}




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

bool TMeshModel::QueryBoneIndex(const TIDString& pName, short& index) const // NONMATCHING: register choice: retail loads the bone count into v1, ours into v0
{
	TArray<TIDString>& dBoneNames = m_pSkinned->m_BoneNames;

	TIDString* pFound = std::find(dBoneNames.Begin(), dBoneNames.End(), pName);
	if (dBoneNames.End() == pFound)
	{
		index = -1;
		return false;
	}


	index = pFound - dBoneNames.Begin();
	return true;

}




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


void TMeshModel::ClearBoneAnims() // NONMATCHING: retail inlines ~THashAllocator, which StdHashString.h:65 defines without inline (shared header; matches with it)
{

	m_pSkinned->dBoneAnims.Clear();

	m_hasBoneAnimBindings = false;

	m_pSkinned->dBoundBoneAnims.Clear();

	delete[] (unsigned char*)m_pSkinned->m_pBanFile;
	m_pSkinned->m_pBanFile = 0;


	ClearAndDelete(m_pSkinned->m_dBone);


	if (m_pSkinned->m_pFacialBoneList)
	{
		delete m_pSkinned->m_pFacialBoneList;
		m_pSkinned->m_pFacialBoneList = 0;
	}


	delete m_pSkinned->m_pAnimHash;
	m_pSkinned->m_pAnimHash = 0;
	delete m_pSkinned->m_pAnimHashNode;
	m_pSkinned->m_pAnimHashNode = 0;

}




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
