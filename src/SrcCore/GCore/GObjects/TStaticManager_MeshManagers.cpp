#include "TStaticManager.h"



















































// UNWRITTEN: unsigned char L_ModifyTextureName(const TString& filePath, TString& textureName, const char*)
// {
//   TString fullPath;







// }




















// UNWRITTEN: TStaticManager::TTrivialMeshRenderInfo::TTrivialMeshRenderInfo(int numToInit, int meshID)
// {
//   int i;













// }

















// UNWRITTEN: /* static */ void TStaticManager::TTrivialMeshRenderInfo::InitScratchPads()
// {


// }





















// UNWRITTEN: void TStaticManager::TTrivialMeshRenderInfo::SetTrivialMesh(TTrivialMesh* pMesh) { }





// UNWRITTEN: void TStaticManager::TTrivialMeshRenderInfo::SetTrivialMeshData(int idx, TStrippedStaticData* pStaticData)
// {

// }




// UNWRITTEN: int TStaticManager::TTrivialMeshRenderInfo::Render(bool alphaMode, bool, float) const
// {
//   int zBias;
//   int i;
//   TStrippedStaticData* obj;
//   TRGBA& ambient;














































// }


































// UNWRITTEN: TStaticManager::TSectorRenderList::TSectorRenderList(int sectorID)
// {









// }













// UNWRITTEN: TStaticManager::TSectorRenderList::~TSectorRenderList()
// {
//   int i;
//   TTrivialMeshRenderInfo* pThisTrivialMeshInfo;











// }

// UNWRITTEN: void TStaticManager::TSectorRenderList::SortByDrawPriority(TStaticManager* mgr)
// {
//   int i;
//   TTrivialMeshRenderInfo* group;
//   TArray drawGroups;
//   int savedPriority;
//   int j;
//   TStrippedStaticData* obj;
//   unsigned char added;
//   int k;
//   TArray newGroup;
//   int i;





































// }





void TStaticManager::TSectorRenderList::AddNonTrivialMesh(TStrippedStaticData* pNonTrivialMesh)
{

	m_dNonTrivialMeshes.Add(pNonTrivialMesh);
	m_numObjectsInSector++;
}




void TStaticManager::TSectorRenderList::AddTrivialMeshGroup(TTrivialMeshRenderInfo* pRenderGroup)
{

	m_dTrivialMeshGroups.Add(pRenderGroup);
	m_numObjectsInSector += pRenderGroup->m_dStaticObjects.Length();
}




// UNWRITTEN: void TStaticManager::TSectorRenderList::Render(bool alphaMode, bool isFinalSector, float fTimeElapsed)
// {











// }









// UNWRITTEN: int TStaticManager::TSectorRenderList::PreprocessRenderList(TArray<TStrippedStaticData*>* dAlphaObjects, int iSector)
// {
//   int numRenderable;
//   TSceneOctreeVisibilityFilter fHandler;
//   unsigned char bObjsVisible;
//   int i;
//   TStrippedStaticData* pObj;
//   int i;
//   int i;
//   int j;












































































// }
















































































































































































TStaticManager::TMeshRepresentation::TMeshRepresentation(int meshID, TGMMeshSpec* pSpec)
	: m_textureVariationIndex(0),
	  m_managedMeshID(meshID),
	  m_pSpec(pSpec),
	  m_pNonTrivialMesh(0),
	  m_pTrivialMesh(0),
	  m_lockout(false)
{

}




// UNWRITTEN: TStaticManager::TMeshRepresentation::~TMeshRepresentation()
// {
//   TTrivialMesh* pScan;
//   TTrivialMesh* pNext;
//   TGMMesh* pScan;
//   TGMMesh* pNext;



















// }




// UNWRITTEN: TTrivialMesh* TStaticManager::TMeshRepresentation::AllocateTrivialMesh(const TStrippedStaticData* pObject)
// {
//   int segment;
//   TTrivialMesh* pScan;
//   TString strFilePath;
//   unsigned char(*)(...)* pTextureVariationCallBack;

































// }



// UNWRITTEN: TGMMesh* TStaticManager::TMeshRepresentation::AllocateNonTrivialMesh(const TStrippedStaticData* pObject)
// {
//   int segment;
//   TGMMesh* pScan;
//   unsigned char bStatus;
//   TGMMeshSpec spec;













































// }
