#ifndef TSTATICMANAGER_H
#define TSTATICMANAGER_H

#include "StdHash.h"
#include "TStrippedStaticData.h"
#include "GMMeshSpec.h"
class TTrivialMeshRenderManagedList;

class TStaticManager
{
public:
	class TMeshRepresentation
	{
	public:
		TMeshRepresentation(int meshID, TGMMeshSpec* pSpec);
		~TMeshRepresentation();
		TGMMesh* AllocateNonTrivialMesh(const TStrippedStaticData* pObject);
		TTrivialMesh* AllocateTrivialMesh(const TStrippedStaticData* pObject);
		int m_textureVariationIndex;
		int m_managedMeshID;
		TGMMeshSpec* m_pSpec;
		TGMMesh* m_pNonTrivialMesh;
		TTrivialMesh* m_pTrivialMesh;
		bool m_lockout;
	};
	class TTrivialMeshRenderInfo
	{
	public:
		static int s_maxMatrixNum;
		static int s_numTotalGroups;
		static TTrivialMeshRenderManagedList* s_pTrivialMeshRenderList;
		static void InitScratchPads();
		void SetTrivialMesh(TTrivialMesh* pMesh);
		void SetTrivialMeshData(int idx, TStrippedStaticData* pStaticData);
		TRGBA m_debugColor;
		int m_meshID;
		int m_numRenderedInGroup;
		TTrivialMesh* m_pGroupMesh;
		TArray<TStrippedStaticData*> m_dStaticObjects;
		TTrivialMeshRenderInfo(int numToInit, int meshID);
		~TTrivialMeshRenderInfo();
		int Render(bool alphaMode, bool isFinalSector, float fTimeElapsed) const;
	};

	class TSectorRenderList
	{
	public:
		static TArray<TOctTreeDataInterface*> s_dWorkData;
		TSectorRenderList(int sectorID);
		~TSectorRenderList();
		void Render(bool alphaMode, bool isFinalSector, float fTimeElapsed);
		void SortByDrawPriority(TStaticManager* mgr);
		int PreprocessRenderList(TArray<TStrippedStaticData*>* dAlphaObjects, int iSector);
		void RenderTrivialMeshes(bool alphaMode, bool isFinalSector, float fTimeElapsed);
		void RenderNonTrivialMeshes(bool alphaMode, bool isFinalSector, float fTimeElapsed);
		int m_numTrivialRendered;
		int m_numNonTrivialRendered;
		int m_numObjectsInSector;
		TOctTreeNode* m_pVisbilityOctTree;
		int m_sectorID;
		TArray<TTrivialMeshRenderInfo*> m_dTrivialMeshGroups;
		TArray<TStrippedStaticData*> m_dNonTrivialMeshes;

		void AddNonTrivialMesh(TStrippedStaticData* pNonTrivialMesh);
		void AddTrivialMeshGroup(TTrivialMeshRenderInfo* pRenderGroup);
	};

	TArray<TStrippedStaticData_Serialized> m_dHandledStaticInitDataSerialized;
	TArray<TStrippedStaticData> m_dHandledStaticInitData;
	TArray<TGMMeshSpec> m_dManagedMeshSpecs;
	THash<int>* m_pExportTimeMeshDuplicateRemovalTable;
	THash<TSectorRenderList*>* m_pRenderSectors;
	TArray<TStrippedStaticData*>* m_pActiveSectorAlphaObjs;
	TArray<TMeshRepresentation*>* m_pMeshes;

	TStaticManager();
	virtual ~TStaticManager();
	void Prop_Serialize(TScriptDef* pDef);
	bool Render(int sectorID, bool alphaMode, bool isFinalSector, float fTimeElapsed);
	bool Init(IObject* pEngineCallback);
	TGMMesh* CreateNonTrivialMesh(TStrippedStaticData* pObject);
	TTrivialMesh* CreateTrivialMesh(TStrippedStaticData* pObject);
	TTrivialMeshRenderInfo* BuildTrivialMeshGroup(const TArray<TStrippedStaticData*>& trivialMeshObjects);
	bool BuildSectorList(int beginIndex, int endIndex);
	void CleanupRenderLists();
};

#endif
