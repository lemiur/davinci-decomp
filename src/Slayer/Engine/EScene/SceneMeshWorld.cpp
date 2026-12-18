// Line table: stdGlobalWeatherGrid.h, StdDynArray.h, EMClasses.h, StdSimple.h, StdDynArray.hpp, StdGlobal3DTypes.h, StdPlacementNew.h, MeshRenderData_PS2.h
#include "GameAPIScene.h"
#include "EGInterface.h"
#include "StdOctTree.h"
#include "SceneMeshWorld.h"
#include "StdGlobalMaterial.hpp"













































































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




// UNWRITTEN: TMeshWorld::TMeshWorld()
// {























// }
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

// UNWRITTEN: void TMeshWorld::_Stream_Out(int iSegment, bool emulationMode)
// {
//   int i;
//   int i;
//   int i;







































// }
// UNWRITTEN: void TMeshWorld::_Stream_PartialLoad(TStreamableWorldMesh& item, TArchive& archive, TTrivialMemoryPool* pMemoryPool, bool packReadMode)
// {



















































// }






















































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
// UNWRITTEN: void TMeshWorld::RegisterGlobalCollisionInstance(int index, unsigned int registration)
// {
//   int i;












// }
// UNWRITTEN: void TMeshWorld::RegisterGlobalCollisionInstance_Ghost(int index, bool ghosted)
// {


// }



// UNWRITTEN: void TMeshWorld::RegisterGlobalCollisionDisplayParams(unsigned int registration) { }










































































































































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
























































// UNWRITTEN: TSplitNodeOctTreeExportData* TOctTreeVisibilityMap::FindNode(unsigned int materialID, unsigned int segmentID) const
// {
//   TNodeTable* pTbl;


// }


















































// UNWRITTEN: void TMeshWorld::InitializeProjectorLightingManager()
// {
//   unsigned int i;
//   TStreamableWorldMesh& sectorMesh;
//   unsigned int j;
















// }




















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

// UNWRITTEN: void TMeshWorld::ResetVisiblityOnOctNode(TOctTreeNode* pNode, int iSector)
// {
//   unsigned int i;
//   TSplitNodeOctTreeExportData* pThisMat;
//   unsigned int i;















// }







bool TMeshWorld::MaterialsVisible() const // NONMATCHING: retail returns the flag byte as is; GameAPIScene.h declares m_bObjectsVisibleInSector unsigned char (likely bool), so ours normalises it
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

// UNWRITTEN: TSectorStatus* TMeshWorld::QueryReflectionVisible(TSectorStatus* pSector, TReflectionInfo* pRefInfo, const TRenderMatrix& matrix) const
// {

// }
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



// UNWRITTEN: TArchive& operator<<(TArchive& archive, TMMeshSector*& pSector)
// {





















// }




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



// UNWRITTEN: void TStreamableWorldMesh::Delete()
// {


// }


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
