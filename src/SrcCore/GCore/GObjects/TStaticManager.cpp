#include "TStaticManager.h"
#include "GO.h"
#include "IObject.h"
// flags: -inline auto,deferred,level=8,bottomup
// BuildTrivialMeshGroup expands CreateTrivialMesh, which is defined later (003f1d54).
#include "StdSimple.h"
#include "EGInterface.h"
#include "GameAPIScene.h"
#include "InstanceManager.h"
// Bottom-up inlining preserves the CleanupRenderLists call in the destructor (003f2380).






































TStaticManager::TStaticManager()
	: m_pExportTimeMeshDuplicateRemovalTable(0),
	  m_pRenderSectors(0),
	  m_pActiveSectorAlphaObjs(0),
	  m_pMeshes(0)
{

	m_dHandledStaticInitData.SetAllocLength(512);
}




TStaticManager::~TStaticManager() // NONMATCHING: ClearAndDelete remains out of line for the mesh array
{
	CleanupRenderLists();
	if (m_pMeshes) ClearAndDelete(*m_pMeshes);

	if (m_pRenderSectors)
		delete m_pRenderSectors;

	if (m_pMeshes)
		delete m_pMeshes;

	if (m_pExportTimeMeshDuplicateRemovalTable)
		delete m_pExportTimeMeshDuplicateRemovalTable;

	if (m_pActiveSectorAlphaObjs)
		delete m_pActiveSectorAlphaObjs;
}




void TStaticManager::CleanupRenderLists() // NONMATCHING: hash traversal calls end and iterator comparisons instead of inlining
{
	if (m_pRenderSectors)
	{

		THash<TSectorRenderList*>::iterator i = m_pRenderSectors->begin();

		for (; i != m_pRenderSectors->end(); ++i)
			delete i.second();

		m_pRenderSectors->Clear();
	}
}




































bool TStaticManager::BuildSectorList(int beginIndex, int endIndex)
{

	int sectorID = m_dHandledStaticInitData[beginIndex].m_sectorID;

	IStandard->base.pIF->pRes->BeginStreamSegment(TGO::Lookup_SectorToSegment(sectorID));


	bool status = false;
	if (!m_pRenderSectors->Contains(sectorID))
	{

		TSectorRenderList* pSectorList = new TSectorRenderList(sectorID);



		int currentHandledMeshID = m_dHandledStaticInitData[beginIndex].m_managedMeshID;
		TArray<TStrippedStaticData*> trivialMeshObjects;

		for (int i = beginIndex; i < endIndex;)
		{
			if (m_dHandledStaticInitData[i].m_managedMeshID == currentHandledMeshID)
			{

				if (m_dHandledStaticInitData[i].CanBeTrivialMeshRendered())
					trivialMeshObjects.Add(&m_dHandledStaticInitData[i]);
				else
					pSectorList->AddNonTrivialMesh(&m_dHandledStaticInitData[i]);
				++i;
			}
			else
			{

				if (trivialMeshObjects.Length() > 0)
				{

					pSectorList->AddTrivialMeshGroup(BuildTrivialMeshGroup(trivialMeshObjects));
				}



				currentHandledMeshID = m_dHandledStaticInitData[i].m_managedMeshID;
				trivialMeshObjects.Clear();
			}
		}
		if (trivialMeshObjects.Length() > 0)
		{

			pSectorList->AddTrivialMeshGroup(BuildTrivialMeshGroup(trivialMeshObjects));
		}







		m_pRenderSectors->Insert(sectorID, pSectorList);

		status = true;
	}

	IStandard->base.pIF->pRes->EndStreamSegment();
	return status;
}








TStaticManager::TTrivialMeshRenderInfo* TStaticManager::BuildTrivialMeshGroup(const TArray<TStrippedStaticData*>& trivialMeshObjects)
{
	int managedMeshID = trivialMeshObjects[0]->m_managedMeshID;


	TTrivialMeshRenderInfo* pThisMeshTrivialList = new TTrivialMeshRenderInfo(trivialMeshObjects.Length(), managedMeshID);


	pThisMeshTrivialList->SetTrivialMesh(CreateTrivialMesh(trivialMeshObjects[0]));


	for (int j = 0; j < trivialMeshObjects.Length(); ++j)
		pThisMeshTrivialList->SetTrivialMeshData(j, trivialMeshObjects[j]);

	return pThisMeshTrivialList;
}




TTrivialMesh* TStaticManager::CreateTrivialMesh(TStrippedStaticData* pObject)
{
	TTrivialMesh* pDst = (*m_pMeshes)[pObject->m_managedMeshID]->AllocateTrivialMesh(pObject);
	return pDst;
}






TGMMesh* TStaticManager::CreateNonTrivialMesh(TStrippedStaticData* pObject)
{
	return (*m_pMeshes)[pObject->m_managedMeshID]->AllocateNonTrivialMesh(pObject);
}




bool TStaticManager::Init(IObject* pEngineCallback) // NONMATCHING: sector allocation and iteration
{


























































	m_dHandledStaticInitData.SetLength(m_dHandledStaticInitDataSerialized.Length());
	for (int i = 0; i < m_dHandledStaticInitDataSerialized.Length(); ++i)
		m_dHandledStaticInitData[i].Set(&m_dHandledStaticInitDataSerialized[i]);
	m_dHandledStaticInitDataSerialized.Reset();






	m_pMeshes = new TArray<TMeshRepresentation*>;
	m_pMeshes->SetAllocLength(m_dManagedMeshSpecs.Length());
	for (int i = 0; i < m_dManagedMeshSpecs.Length(); ++i)
		m_pMeshes->Add(new TMeshRepresentation(i, &m_dManagedMeshSpecs[i]));


	for (int i = m_dHandledStaticInitData.Length() - 1; i >= 0; --i)
	{

		int iSegment = TGO::Lookup_SectorToSegment(m_dHandledStaticInitData[i].m_sectorID);
		if (m_dHandledStaticInitData[i].m_dontSegment)
			iSegment = -1;

		IStandard->base.pIF->pRes->BeginStreamSegment(iSegment);
		if (!m_dHandledStaticInitData[i].Init(this, pEngineCallback))
		{
			m_dHandledStaticInitData.Remove(i);
		}
		IStandard->base.pIF->pRes->EndStreamSegment();
	}
















































	m_pRenderSectors = new THash<TSectorRenderList*>(101);
	int numSectorsBuilt = 0;
	int beginSectorIndex = 0;

	int i = 0;


	if (m_dHandledStaticInitData.Length())
	{

		int currentSectorID = m_dHandledStaticInitData[0].m_sectorID;

		for (; i < m_dHandledStaticInitData.Length(); ++i)
		{
			if (currentSectorID != m_dHandledStaticInitData[i].m_sectorID)
			{

				BuildSectorList(beginSectorIndex, i);
				numSectorsBuilt++;

				beginSectorIndex = i;
				currentSectorID = m_dHandledStaticInitData[i].m_sectorID;
			}
		}
	}
	if (beginSectorIndex != i)
	{
		BuildSectorList(beginSectorIndex, i);
		numSectorsBuilt++;
	}
	if (numSectorsBuilt > 0)
	{

		int maxObjectsInSector = 0;
		for (THash<TSectorRenderList*>::iterator iter = m_pRenderSectors->begin(); iter != m_pRenderSectors->end(); ++iter)
		{
			int count = iter.second()->m_numObjectsInSector;
			if (maxObjectsInSector < count)
				maxObjectsInSector = count;
		}

		for (THash<TSectorRenderList*>::iterator iter = m_pRenderSectors->begin(); iter != m_pRenderSectors->end(); ++iter)
			iter.second()->SortByDrawPriority(this);


		m_pActiveSectorAlphaObjs = new TArray<TStrippedStaticData*>;
		m_pActiveSectorAlphaObjs->SetAllocLength(maxObjectsInSector);
		for (int i = 0; i < maxObjectsInSector; ++i)
			m_pActiveSectorAlphaObjs->Add(0);

		TTrivialMeshRenderInfo::InitScratchPads();
		return true;
	}

	for (int i = 0; i < m_pMeshes->Length(); ++i)
		(*m_pMeshes)[i]->m_lockout = true;

	return false;
}





static int L_Cmp_Distance(TStrippedStaticData* const* p1, TStrippedStaticData* const* p2)
{
	float cameraZ = TGO::GetCamera()->Mtx_GetWorld().rl.z;
	float distance1 = MAbs(cameraZ - (*p1)->m_worldMat.rl.z);
	float distance2 = MAbs(cameraZ - (*p2)->m_worldMat.rl.z);
	if (distance1 < distance2)
		return 1;
	else
		return distance1 == distance2 ? 0 : -1;


}

bool TStaticManager::Render(int sectorID, bool alphaMode, bool isFinalSector, float fTimeElapsed)
{

	TSectorRenderList* pSectorList = m_pRenderSectors->Find(sectorID);
	if (!pSectorList)
		return false;



	int iSegment = TGO::Lookup_SectorToSegment(sectorID);
	IStandard->base.pIF->pRes->BeginStreamSegment(iSegment);

	bool bRetVal = false;
	if (!alphaMode)
	{

		if (pSectorList->PreprocessRenderList(m_pActiveSectorAlphaObjs, sectorID) > 0)
		{

			pSectorList->Render(alphaMode, isFinalSector, fTimeElapsed);
			bRetVal = true;
		}
	}
	else
	{

		if (m_pActiveSectorAlphaObjs->Length() > 0)
		{

			if (m_pActiveSectorAlphaObjs->Length() > 1)
				m_pActiveSectorAlphaObjs->Sort(L_Cmp_Distance);


			for (int i = 0; i < m_pActiveSectorAlphaObjs->Length(); ++i)
				(*m_pActiveSectorAlphaObjs)[i]->Render(alphaMode, isFinalSector, fTimeElapsed);
		}
	}

	IStandard->base.pIF->pRes->EndStreamSegment();
	return bRetVal;
}




























































void TStaticManager::Prop_Serialize(TScriptDef* pDef)
{
	pDef->_fl_Prop_AddGrpList("MGR_StrippedStaticsList", m_dHandledStaticInitDataSerialized, 10000, 6, __FILE__, __LINE__);
	pDef->Prop_AddMeshList("MGR_ManagedMeshData", 0, m_dManagedMeshSpecs, 10000, 6);
}
