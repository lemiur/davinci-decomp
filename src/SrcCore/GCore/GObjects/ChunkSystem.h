#ifndef CHUNKSYSTEM_H
#define CHUNKSYSTEM_H
#include "IEntity.h"
#include "GMMeshSpec.h"

class TTrivialMesh;
class TTrivialMeshRenderManagedList;
class TMeshModelInterface;

namespace ChunkSystem
{
class TChunk;
class TChunkEntry;

class TCachedChunkMesh
{
public:
	signed char m_meshIndex;
	TTrivialMesh* m_pMesh;
	TGMMeshSpec m_meshSpec;
	int m_iSegment;

	TMeshModelInterface* GetMeshIF() const;
};

class TChunkMeshCache : public TArray<TCachedChunkMesh>
{
public:
	int Cache(const TGMMeshSpec& meshSpec, int iSegment);
};

class TChunkBucket
{
public:
	TChunkEntry* m_list;
	int m_meshHandle;
};

class TChunkRenderGroupManager
{
public:
	TChunkRenderGroupManager();
	void Add(TChunk* chunk);
	void Remove(TChunk* chunk);
	void Render(const TGRenderParams& params);

	TArray<TChunkBucket> m_buckets;
	TTrivialMeshRenderManagedList* m_trivialRenderList;
};

class TSpawningChunk
{
public:
	TChunk* m_inst;
};



























































class IChunkSystemManager : public IEntity
{
public:
	INSTANCE_RTTI(IChunkSystemManager, IEntity)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static IInstance* GetSingleton();
	IChunkSystemManager();
	virtual bool Init();
	virtual bool Render_Init(TRenderGameData* pData);
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	virtual void PostRender(const TGRenderParams& params);
	int CacheChunkMesh(const TGMMeshSpec& meshSpec, int iSegment);
	TSpawningChunk ChunkSpawnBegin();
	void ChunkSpawnEnd(TSpawningChunk& spawningChunk);

	TChunkMeshCache m_meshCache;
	TArray<TChunk*> m_activeChunks;
	unsigned char unk1F8[0x7228]; // m_chunkPool at +0x200, needs TChunk in ChunkSystemHelpers.h
	TChunkRenderGroupManager m_renderManager;
};
}
#endif
