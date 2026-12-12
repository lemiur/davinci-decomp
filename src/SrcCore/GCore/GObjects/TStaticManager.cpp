#include "TStaticManager.h"















































TStaticManager::TStaticManager()
	: m_pExportTimeMeshDuplicateRemovalTable(0),
	  m_pRenderSectors(0),
	  m_pActiveSectorAlphaObjs(0),
	  m_pMeshes(0)
{

	m_dHandledStaticInitData.SetAllocLength(512);
}




// UNWRITTEN: TStaticManager::~TStaticManager()
// {














// }




// UNWRITTEN: void TStaticManager::CleanupRenderLists()
// {










// }




































// UNWRITTEN: unsigned char TStaticManager::BuildSectorList(int beginIndex, int endIndex)
// {
//   int sectorID;
//   unsigned char status;
//   TSectorRenderList* pSectorList;
//   int currentHandledMeshID;
//   TArray trivialMeshObjects;
//   int i;
























































// }








// UNWRITTEN: TTrivialMeshRenderInfo* TStaticManager::BuildTrivialMeshGroup(const TArray<TStrippedStaticData*>& trivialMeshObjects)
// {
//   int managedMeshID;
//   TTrivialMeshRenderInfo* pThisMeshTrivialList;
//   int j;










// }




TTrivialMesh* TStaticManager::CreateTrivialMesh(TStrippedStaticData* pObject)
{
	TTrivialMesh* pDst = (*m_pMeshes)[pObject->m_managedMeshID]->AllocateTrivialMesh(pObject);
	return pDst;
}






TGMMesh* TStaticManager::CreateNonTrivialMesh(TStrippedStaticData* pObject)
{
	return (*m_pMeshes)[pObject->m_managedMeshID]->AllocateNonTrivialMesh(pObject);
}




// UNWRITTEN: unsigned char TStaticManager::Init(IObject* pEngineCallback)
// {
//   int i;
//   int i;
//   int i;
//   int iSegment;
//   int numSectorsBuilt;
//   int beginSectorIndex;
//   int i;
//   int currentSectorID;
//   int maxObjectsInSector;
//   int i;
//   int i;























































































































































































// }





// UNWRITTEN: int L_Cmp_Distance(TStrippedStaticData* const* p1, TStrippedStaticData* const* p2)
// {
//   float cameraZ;








// }

// UNWRITTEN: unsigned char TStaticManager::Render(int sectorID, bool alphaMode, bool isFinalSector, float fTimeElapsed)
// {
//   int iSegment;
//   unsigned char bRetVal;
//   int i;



































// }




























































// UNWRITTEN: void TStaticManager::Prop_Serialize(TScriptDef* pDef)
// {


// }
