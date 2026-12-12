#include "ChunkSystem.h"
#include "InstanceManager.h"
#include "GO.h"

namespace ChunkSystem
{




























TMeshModelInterface* TCachedChunkMesh::GetMeshIF() const
{
	return TGORender::TrivialMesh_GetMeshIF(*m_pMesh);
}

// UNWRITTEN: int ChunkSystem::TChunkMeshCache::Cache(const TGMMeshSpec& meshSpec, int iSegment)
// {
//   int handle;
//   TString path;
//   unsigned char status;
//   TMeshModelInterface* pIF;
//   signed char meshIndex;






















// }


































// UNWRITTEN: void ChunkSystem::TChunkRenderGroupManager::Add(ChunkSystem::TChunk* chunk)
// {
//   unsigned char found;
//   TChunkEntry* entry;
//   TChunkBucket* bucket;




























// }

// UNWRITTEN: void ChunkSystem::TChunkRenderGroupManager::Remove(ChunkSystem::TChunk* chunk)
// {
//   TChunkLightSet* lightSet;
//   TChunkEntry* prev;
//   TChunkEntry* entry;




















// }









// UNWRITTEN: void ChunkSystem::TChunkRenderGroupManager::Render(const TGRenderParams&)
// {
//   IChunkSystemManager* manager;
//   int i;
//   TChunkBucket* bucket;
//   TCachedChunkMesh* mesh;
//   TChunkEntry* entry;
//   TRGBA color;
//   TVector centroid;
//   int j;
//   TChunk* chunk;
//   TMatrix4 world;
//   float rcp;
//   TChunkLightSet* pSet;
//   TLightDescriptor* dSrcLight[4];
//   TRGBA ambient;
//   short nLight;
//   int j;
//   TRLight dLightOutput[4];
//   signed char @21120;
























































































// }

IMPLEMENT_SINGLETON(IChunkSystemManager, IEntity)
// UNWRITTEN: ChunkSystem::IChunkSystemManager::IChunkSystemManager()
// {



// }


bool IChunkSystemManager::Init()
{
	return IEntity::Init();
}



bool IChunkSystemManager::Render_Init(TRenderGameData* pData)
{
	if (!IEntity::Render_Init(pData))
		return false;

	pData->OrFlags(2);
	return true;
}

// UNWRITTEN: void ChunkSystem::IChunkSystemManager::Tick(const TGTickParams& params)
// {
//   int i;
//   TChunk* chunk;














// }





void IChunkSystemManager::Render(const TGRenderParams& params)
{
	m_renderManager.Render(params);
}





























































void IChunkSystemManager::PostRender(const TGRenderParams&) { }

int IChunkSystemManager::CacheChunkMesh(const TGMMeshSpec& meshSpec, int iSegment)
{
	return m_meshCache.Cache(meshSpec, iSegment);
}

// UNWRITTEN: TSpawningChunk ChunkSystem::IChunkSystemManager::ChunkSpawnBegin()
// {
//   TChunk* spawnedChunk;
//   TChunk* chunk;
















// }

// UNWRITTEN: void ChunkSystem::IChunkSystemManager::ChunkSpawnEnd(ChunkSystem::TSpawningChunk& spawningChunk)
// {
//   TChunk* chunk;







// }
}
