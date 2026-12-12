#include "TStaticManager.h"
#include "StdTrivialMesh.h"
#include "GO.h"

int TStaticManager::TTrivialMeshRenderInfo::s_maxMatrixNum;
int TStaticManager::TTrivialMeshRenderInfo::s_numTotalGroups;
TTrivialMeshRenderManagedList* TStaticManager::TTrivialMeshRenderInfo::s_pTrivialMeshRenderList;
TArray<TOctTreeDataInterface*> TStaticManager::TSectorRenderList::s_dWorkData;
#include "EGInterface.h"
#include "GameAPIScene.h"
#include "StdSimple.h"
static const char* s_pTextureExt;

inline void TStaticManager::TSectorRenderList::RenderTrivialMeshes(bool alphaMode, bool isFinalSector, float fTimeElapsed)
{
	m_numTrivialRendered = 0;
	for (int i = 0; i < m_dTrivialMeshGroups.Length(); ++i)
		m_numTrivialRendered += m_dTrivialMeshGroups[i]->Render(alphaMode, isFinalSector, fTimeElapsed);
}

inline void TStaticManager::TSectorRenderList::RenderNonTrivialMeshes(bool alphaMode, bool isFinalSector, float fTimeElapsed)
{
	m_numNonTrivialRendered = 0;
	for (int i = 0; i < m_dNonTrivialMeshes.Length(); ++i)
		if (m_dNonTrivialMeshes[i]->Render(alphaMode, isFinalSector, fTimeElapsed))
			m_numNonTrivialRendered++;
}

























static bool L_ModifyTextureName(const TString& filePath, TString& textureName, const char*)
{
	if (!s_pTextureExt)
		return false;

	TString fullPath("%s%s%s", *filePath, *textureName, s_pTextureExt);
	if (IStandard->base.pIF->pRes->QueryResourceExists(fullPath, 0))
		textureName.Append(TString("%s", s_pTextureExt));

	return true;
}




















TStaticManager::TTrivialMeshRenderInfo::TTrivialMeshRenderInfo(int numToInit, int meshID)
	: m_meshID(meshID),
	  m_numRenderedInGroup(0),
	  m_pGroupMesh(0)
{

	m_dStaticObjects.SetAllocLength(numToInit);
	for (int i = 0; i < numToInit; i++)
		m_dStaticObjects.Add(0);

	m_debugColor.Set(0.5f, TGO::Rand(1), TGO::Rand(1), TGO::Rand(1));

	if (numToInit > s_maxMatrixNum)
		s_maxMatrixNum = numToInit;

	s_numTotalGroups++;
}


TStaticManager::TTrivialMeshRenderInfo::~TTrivialMeshRenderInfo()
{
	m_dStaticObjects.Clear();
	m_pGroupMesh = 0;
	s_numTotalGroups--;
	if (s_numTotalGroups <= 0 && s_pTrivialMeshRenderList)
	{
		delete s_pTrivialMeshRenderList;
		s_pTrivialMeshRenderList = 0;
	}
}




void TStaticManager::TTrivialMeshRenderInfo::InitScratchPads()
{

	s_pTrivialMeshRenderList = new TTrivialMeshRenderManagedList(s_maxMatrixNum, TTrivialMeshRenderList::PerMatrixAmbient | TTrivialMeshRenderList::StaticLighting, false, false);
}





















void TStaticManager::TTrivialMeshRenderInfo::SetTrivialMesh(TTrivialMesh* pMesh) { m_pGroupMesh = pMesh; }





void TStaticManager::TTrivialMeshRenderInfo::SetTrivialMeshData(int idx, TStrippedStaticData* pStaticData)
{
	m_dStaticObjects[idx] = pStaticData;
}




// UNWRITTEN: int TStaticManager::TTrivialMeshRenderInfo::Render(bool alphaMode, bool, float) const
// {
//   int zBias;
//   int i;
//   TStrippedStaticData* obj;
//   TRGBA& ambient;














































// }


































TStaticManager::TSectorRenderList::TSectorRenderList(int sectorID)
	: m_numTrivialRendered(0),
	  m_numNonTrivialRendered(0),
	  m_numObjectsInSector(0),
	  m_pVisbilityOctTree(0),
	  m_sectorID(sectorID)
{

	m_dNonTrivialMeshes.SetAllocLength(150);
	m_dTrivialMeshGroups.SetAllocLength(150);
	s_dWorkData.SetAllocLength(150);
}













TStaticManager::TSectorRenderList::~TSectorRenderList()
{

	m_dNonTrivialMeshes.Clear();


	for (int i = 0; i < m_dTrivialMeshGroups.Length(); ++i)
	{
		TTrivialMeshRenderInfo* pThisTrivialMeshInfo = m_dTrivialMeshGroups[i];
		delete pThisTrivialMeshInfo;
	}
	m_dTrivialMeshGroups.Clear();

	if (m_pVisbilityOctTree)
		delete m_pVisbilityOctTree;
}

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




void TStaticManager::TSectorRenderList::Render(bool alphaMode, bool isFinalSector, float fTimeElapsed)
{



	RenderTrivialMeshes(alphaMode, isFinalSector, fTimeElapsed);



	RenderNonTrivialMeshes(alphaMode, isFinalSector, fTimeElapsed);



}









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
