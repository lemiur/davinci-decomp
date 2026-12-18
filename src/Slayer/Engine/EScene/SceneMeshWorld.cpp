// Line table: stdGlobalWeatherGrid.h, StdDynArray.h, EMClasses.h, StdSimple.h, StdDynArray.hpp, StdGlobal3DTypes.h, StdPlacementNew.h, MeshRenderData_PS2.h
#include "GameAPIScene.h"
#include "EGInterface.h"
#include "StdOctTree.h"
#include "SceneMeshWorld.h"
#include "StdGlobalMaterial.hpp"
#include "ps2_renderimplementation.h"
TWeatherGrid* TMeshWorld::pWeatherGrid;
TMeshWorld* TMeshWorld::s_pGlobalInstance;
#include "StdTrivialMemoryPool.h"
#include "EMClasses.h"








































































// UNWRITTEN: TMeshLightInfo::~TMeshLightInfo()
// {

// }
// UNWRITTEN: /* static */ void TMeshLightInfo::Serialize(TArchive& archive, TMeshLightInstanceRef& ref, bool applyDeferredLoad)
// {
//   int dummy;
//   int iSegment;
//   char streamSegmentMemCat[64];
//   TMeshLightInfo* pInfo;
//   unsigned int size;







































































// }




// UNWRITTEN: TArchive& operator<<(TArchive& archive, TLegacyMeshLightInfo*& info)
// {
//   char streamSegmentMemCat[64];























































// }




TMeshWorld::TMeshWorld()
{
	TPlatformRenderData::s_pWorld = this;
	pBsp = 0;
	fogScale = 0.0f;
	iSegmentCount = 0;
	dWireColor[0].Set(1.0f, 1.0f, 1.0f, 1.0f);
	dWireColor[1].Set(1.0f, 1.0f, 0.0f, 0.0f);
	dWireColor[2].Set(1.0f, 0.0f, 1.0f, 0.0f);
	dWireColor[3].Set(1.0f, 0.0f, 0.0f, 1.0f);
	dWireColor[4].Set(1.0f, 0.5f, 0.5f, 0.5f);

	if (gI && gI->pScene)
		gI->pScene->forceUpdate = true;

	s_pGlobalInstance = this;
	m_bObjectsVisibleInSector = false;

	m_collisionRegistrationRender = -1;

	m_filePositionStartOctree = 0;

	iSkyboxSector = -1;

	pWeatherGrid = 0;
}
// UNWRITTEN: TMeshWorld::~TMeshWorld()
// {
//   int i;
//   int i;














// }

// UNWRITTEN: void TMeshWorld::_Stream_In(int iSegment, TArchive* pArchive, TTrivialMemoryPool* pMemoryPool, bool packReadMode, unsigned int category)
// {
//   int i;
//   int i;
//   int j;
//   int j;
//   int i;

























































// }

void TMeshWorld::_Stream_Out(int iSegment, bool emulationMode) // NONMATCHING: as in TStreamableWorldMesh::Delete, retail calls TArray<TPortal*>::~TArray out of line inside the inlined ~TMMeshSector; ours inlines it (596 bytes, retail 540)
{
	for (int i = 0; i < dSector.Length(); i++)
	{
		if (dSector[i].m_iSegment == iSegment)
		{
			dSector[i].m_presentlyInMemory = false;
			if (emulationMode)
			{
				dSector[i].m_pSector->TexturesRelease();
				ClearAndDelete(dSector[i].m_pSector->dPortal);
				ClearAndDelete(dSector[i].m_pSector->dPortalReflection);
				delete dSector[i].m_pSector;
				dSector[i].m_pSector = 0;
			}
		}
	}
	for (int i = 0; i < dSolid.Length(); i++)
	{
		if (dSolid[i].m_iSegment == iSegment)
		{
			dSolid[i].m_presentlyInMemory = false;
			if (emulationMode)
			{
				dSolid[i].m_pSolid->TexturesRelease();
				delete dSolid[i].m_pSolid;
				dSolid[i].m_pSolid = 0;
			}
		}
	}

	for (int i = 0; i < m_dMeshLightRef.Length(); i++)
	{
		if (m_dMeshLightRef[i].m_segment == iSegment && m_dMeshLightRef[i].m_pInfo)
		{
			m_dMeshLightRef[i].m_presentlyInMemory = false;
			if (emulationMode)
			{
				TPlatformRenderData::ReleaseMeshLight(m_dMeshLightRef[i].m_pInfo);
				delete m_dMeshLightRef[i].m_pInfo;
				m_dMeshLightRef[i].m_pInfo = 0;
			}
		}
	}
}
void TMeshWorld::_Stream_PartialLoad(TStreamableWorldMesh& item, TArchive& archive, TTrivialMemoryPool* pMemoryPool, bool packReadMode)
{
	if (item.m_null)
		return;



	if (!packReadMode)




		archive.SeekPosition(item.m_archivePos);

	if (item.m_sector)
	{
		if (pMemoryPool)
		{
			IStandard->base.m_pMemoryPool = pMemoryPool;
			IStandard->base.m_pMemoryPool->BeginAsset("Scenery&Lightmaps", true);
		}
		archive << item.m_pSector;
		if (pMemoryPool)
		{
			IStandard->base.m_pMemoryPool->EndAsset();
			IStandard->base.m_pMemoryPool = 0;
		}




		item.m_pSector->TexturesConstruct(0, 0, 0);
		TMMesh::s_pTrivialMemoryPoolForLightmaps = 0;
	}
	else
	{
		if (pMemoryPool)
		{
			IStandard->base.m_pMemoryPool = pMemoryPool;
			IStandard->base.m_pMemoryPool->BeginAsset("Scenery&Lightmaps", true);
		}
		archive << item.m_pSolid;
		if (pMemoryPool)
		{
			IStandard->base.m_pMemoryPool->EndAsset();
			IStandard->base.m_pMemoryPool = 0;
		}



		item.m_pSolid->TexturesConstruct(0, 0, 0);
		TMMesh::s_pTrivialMemoryPoolForLightmaps = 0;
	}
}






















































void TMeshWorld::EnablePortal(int id, bool enabled)
{
	if (enabled)
	{
		int index = m_dDisabledPortalHandle.Idx(id);
		if (index != -1)
			m_dDisabledPortalHandle.Remove(index);
	}
	else
	{
		if (!m_dDisabledPortalHandle.Contains(id))
			m_dDisabledPortalHandle.Add(id);
	}
}


void TMeshWorld::Animate(float) const { }



void TMeshWorld::UpdateRenderableList() { }
void TMeshWorld::RegisterGlobalCollisionInstance(int index, unsigned int registration)
{
	if (m_dCollisionRegistrationOfType.Length() == 0)
	{
		m_dCollisionRegistrationOfType.SetLength(dCollision.Length(), 0);
		m_dCollisionRegistrationGhosted.SetLength(dCollision.Length(), 0);
		for (int i = 0; i < m_dCollisionRegistrationOfType.Length(); i++)
		{
			m_dCollisionRegistrationOfType[i] = 0;
			m_dCollisionRegistrationGhosted[i] = 0;
		}
	}

	if (index >= 0 && index < m_dCollisionRegistrationOfType.Length())
		m_dCollisionRegistrationOfType[index] = registration;
}
void TMeshWorld::RegisterGlobalCollisionInstance_Ghost(int index, bool ghosted)
{
	if (index >= 0 && index < m_dCollisionRegistrationOfType.Length())
		m_dCollisionRegistrationGhosted[index] = ghosted;
}



void TMeshWorld::RegisterGlobalCollisionDisplayParams(unsigned int registration) { m_collisionRegistrationRender = registration; }










































































































































// UNWRITTEN: void TMeshWorld::TexturesConstruct(const TString&, TETexture* (*callback_GetTexture)(const TFileName&), TETexture* (*callback_GetDefaultTexture)(), bool (*callback_ReleaseTexture)(TETexture*))
// {
//   int pass;
//   int i;
//   int i;
//   char buffer[32];

























































// }
void TMeshWorld::TexturesRelease()
{
	for (int i = 0; i < dSector.Length(); i++)
	{
		if (dSector[i].m_pSector)
			dSector[i].m_pSector->TexturesRelease();
	}
	for (int i = 0; i < dSolid.Length(); i++)
	{
		if (dSolid[i].m_pSolid)
			dSolid[i].m_pSolid->TexturesRelease();
	}
}
























































TSplitNodeOctTreeExportData* TOctTreeVisibilityMap::FindNode(unsigned int materialID, unsigned int segmentID) const
{
	TNodeTable* pTbl = m_dMaterialTable[materialID];

	return segmentID < pTbl->m_nNodes ? pTbl->m_dNodes[segmentID] : 0;
}


















































void TMeshWorld::InitializeProjectorLightingManager()
{
	for (unsigned int i = 0; i < dSector.Length(); i++)
	{
		TStreamableWorldMesh& sectorMesh = dSector[i];
		if (sectorMesh.m_pSector && !sectorMesh.m_pSector->m_ProjectorLighting)
		{
			sectorMesh.m_pSector->m_ProjectorLighting = new unsigned int[sectorMesh.m_pSector->m_dMaterial.Length() + 1];
			sectorMesh.m_pSector->m_staticProjectorLighting = new unsigned int[sectorMesh.m_pSector->m_dMaterial.Length() + 1];
			if (sectorMesh.m_pSector->m_ProjectorLighting)
			{
				for (unsigned int j = 0; j < sectorMesh.m_pSector->m_dMaterial.Length(); j++)
				{
					sectorMesh.m_pSector->m_ProjectorLighting[j] = 0;
					sectorMesh.m_pSector->m_staticProjectorLighting[j] = 0;
				}

				sectorMesh.m_pSector->m_ProjectorLightingVersion = 0;
			}
		}
	}
}




















// UNWRITTEN: unsigned char TMeshWorld::InitializeOctTreeVisibilityLookup()
// {
//   TArray dArray;
//   TOctTreeAcceptAllNodesFilter allNodesFilter;
//   unsigned int i;
//   TOctTreeVisibilityMap* pMap;
//   unsigned int nodeIdx;
//   TSplitNodeOctTreeExportData* pThisObjectData;




































// }




















// UNWRITTEN: unsigned char TSceneMeshWorldVisibilityProcessor::ProcessNode(const TOctTreeNode* pNode, TOctTreeQueryFilter::EOctFilterResult filterResult)
// {
//   TMMeshSector* pSectorMesh;
//   unsigned char bAreMaterialsVisible;
//   unsigned char visibilityFlag;
//   unsigned int projectorMask;
//   unsigned int sProjectorMask;
//   TVector s;
//   unsigned int i;
//   unsigned int i;
//   TSplitNodeOctTreeExportData* pSplitNode;
































































// }



// UNWRITTEN: unsigned char TMeshWorld::ComputeSectorMaterialVisibility(int iCameraSector)
// {
//   TSceneMeshWorldVisibilityProcessor filter;
















// }























// UNWRITTEN: void TMeshWorld::ResetContextVisibleMaterials()
// {
//   unsigned int i;
//   int iThisSector;










// }

void TMeshWorld::ResetVisiblityOnOctNode(TOctTreeNode* pNode, int iSector)
{
	if (!pNode)
		return;

	if (pNode->m_numObjects && pNode->m_dObjects)
	{
		for (unsigned int i = 0; i < pNode->m_dObjects->Length(); i++)
		{
			TSplitNodeOctTreeExportData* pThisMat = static_cast<TSplitNodeOctTreeExportData*>((*pNode->m_dObjects)[i]);
			pThisMat->m_visiblityFlag = true;
			if (dSector[iSector].m_pSector)
				dSector[iSector].m_pSector->m_dMaterial[pThisMat->m_materialID].m_bIsVisible = false;
		}
	}
	for (unsigned int i = 0; i < TOctTreeNode::NUM_CHILDREN; i++)
	{
		if (pNode->m_children[i])
			ResetVisiblityOnOctNode(pNode->m_children[i], iSector);
	}
}







bool TMeshWorld::MaterialsVisible() const
{
	return m_dOctTreeNodes.Length() > 0 ? m_bObjectsVisibleInSector : true;


}





TBoundBox* TMeshWorld::GetSectorBounds(int iSectorID) const
{
	TBoundBox* pBounds = 0;
	if (m_dOctTreeNodes.Length() > 0)
	{
		if (iSectorID >= 0 && iSectorID < m_dOctTreeNodes.Length())
		{
			if (m_dOctTreeNodes[iSectorID])
				pBounds = &m_dOctTreeNodes[iSectorID]->m_cubeBound;
		}
	}
	return pBounds;
}

// UNWRITTEN: void TMeshWorld::QuerySectorRenderInfo(int iCameraSector, TArray<TSectorStatus*>& dInfo, const TRenderMatrix& matrix, TSectorStatus* pInitialState) const
// {
//   int i;
//   int j;
//   TSectorStatus* pDst;
//   int i;
//   int nRenderable;
//   int i;

























































// }

TSectorStatus* TMeshWorld::QueryReflectionVisible(TSectorStatus* pSector, TReflectionInfo* pRefInfo, const TRenderMatrix& matrix) const
{
	return TPortalize::GetReflectionPortalStatus(pSector, pRefInfo, matrix);
}
// UNWRITTEN: void TMeshWorld::SetSectorRenderInfo(TContextViewInfo&, TSectorStatus* pState)
// {
//   TRectangle useRectangle;
//   int x1;
//   int x2;



























// }


// UNWRITTEN: /* static, or a member that never reads this */ void TMeshWorld::SetFogMode(const TFogMode*)
// {

























// }





void TMeshWorld::SetFogScale(float scale) { fogScale = scale; }
























































































































































































































































































































































































































void TMeshWorld::Render_CollisionInfo(const TRenderMatrix&, unsigned int) const { }



TArchive& operator<<(TArchive& archive, TMMeshSector*& pSector)
{
	if (archive.IsReading())
		pSector = new TMMeshSector;

	archive << *pSector;

	archive << pSector->dPortal;
	archive << pSector->dPortalReflection;

	if (archive.version >= 0x9000e)
	{
		archive << pSector->m_nOpaqueMaterial;
	}
	else
		pSector->m_nOpaqueMaterial = pSector->m_dMaterial.Length();

	if (archive.IsReading())

		pSector->CombineLikePortals();


	return archive;
}




// UNWRITTEN: void TMMeshSector::CombineLikePortals()
// {
//   TArray dDstPortal;
//   TArray dCandidate;
//   TPortal* pBasis;
//   int i;
//   TVector dot_axis1;
//   TVector dot_axis2;
//   TBoundBox box;
//   int i;
//   TVector delta;
//   TPlane& plane;
//   TPlane planed0;
//   TVector2 directionMin;
//   TVector2 directionMax;
//   int i;
//   TPortal* pCand;
//   int j;
//   float val_x;
//   float val_y;
//   TVector src[4];
//   TPlane newPlane;
//   TVector tmp;
































































































// }



void TStreamableWorldMesh::Delete() // NONMATCHING: retail calls TArray<TPortal*>::~TArray out of line inside the inlined ~TMMeshSector; ours inlines it. CodeWarrior gives that shape once a big inline body has used up the function's inlining budget (the TMMeshSector constructor got it from the visible TMMesh constructor); what used it here is not found
{
	delete m_pSolid;
	delete m_pSector;
}


// UNWRITTEN: TArchive& operator<<(TArchive& archive, TStreamableWorldMesh& mesh)
// {
//   char buffer[32];
//   char trackMesh[12];












































































































// }



// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMeshWorld*& pMesh)
// {
//   int i;
//   int n;
//   int i;
//   TArray _dMeshLight;
//   TArray _dMeshLightEstimate;
//   int i;
//   TLegacyMeshLightInfo* pSrc;
//   unsigned int size;
//   int i;
//   int j;
//   TMeshLightInstanceRef temp;
//   TArray dSector;
//   TArray dSolid;
//   int count;
//   int i;
//   unsigned char present;
//   TStreamableWorldMesh dst;
//   int i;
//   int i;
//   int i;
//   int i;
//   unsigned int numOctrees;
//   unsigned int i;
//   TOctTreeNode* pThisSectorOctree;
//   unsigned int numSectors;
//   unsigned int i;
//   short iSectorID;
//   TSectorPrimCount* pSectorPrimInfo;
//   unsigned int numOctrees;
//   unsigned int i;
//   unsigned int numSectors;
//   unsigned int i;
//   short iSectorID;
//   int i;
//   int i;




































































































































































































































// }
















TMeshWorld_File::~TMeshWorld_File()
{
	delete pGeometryMaker;
}


// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMeshWorld_File*& pFile)
// {
//   unsigned char valid;

































// }




// UNWRITTEN: TArchive& operator<<(TArchive& archive, TSectorPrimCount*& pInfo)
// {
//   unsigned int numMaterials;
//   unsigned int j;
//   short iPrimCount;
//   unsigned int numMaterials;
//   unsigned int j;


















// }
