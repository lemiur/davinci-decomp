#ifndef MESHRENDERDATA_PS2_H
#define MESHRENDERDATA_PS2_H

#include "StdDynArray.h"
#include "MeshRenderData.h"
#include "GameAPIScene.h"
#include "sifdev.h"
#include "stdMemory.h"

class TArchive;

union BlockData
{
	struct TBlock // invented: the block view has no recorded name
	{
		union
		{
			int m_dataOffset;
			void* m_dataPointer;
		};
		int m_dataSizeQWords;
	} m_block;
	unsigned long m_data;
};

class DMABlockTable
{
public:
	int m_numBlocks;
	BlockData* m_pBlockData;
	void SetPointers(void* dataAddress);
	~DMABlockTable() { if (m_pBlockData) { delete[] m_pBlockData; m_pBlockData = 0; } }
};

// A block table is a block count followed by that many DMA block descriptors;
// the stored addresses are relative to the block data and are rebased by
// SetPointers once the owning render group knows where its data was read to.
//
// The archive operator writes the count and, when reading, allocates the
// descriptor array before serializing it.
//
// The version thresholds below are the archive revisions that introduced each
// field group; older archives leave the newer fields at their defaults.
//
//
//
//
//
//
//
//
//





















TArchive& operator <<(TArchive& archive, DMABlockTable*& pBlock)
{

	archive << pBlock->m_numBlocks;

	if (archive.IsReading())
	{
		pBlock->m_pBlockData = new BlockData[pBlock->m_numBlocks];
	}

	archive.Serialize(pBlock->m_pBlockData, pBlock->m_numBlocks * sizeof(BlockData));

	return archive;
}

void DMABlockTable::SetPointers(void* dataAddress)
{

	unsigned char* startData = (unsigned char*)dataAddress;

	for (unsigned int i = 0; i < (unsigned int)m_numBlocks; i++)
	{
		m_pBlockData[i].m_block.m_dataPointer = startData + (unsigned int)m_pBlockData[i].m_block.m_dataPointer;


		if ((unsigned int)m_pBlockData[i].m_block.m_dataPointer & 0xf)
		{
			scePrintf("Pointer is not aligned\n");
		}

	}

}
class TPS2ColorStreamTable
{
public:
	DMABlockTable* m_colorTables;
	int m_colorPackSize;
	void* m_colorHndle;
	TPS2ColorStreamTable();
};

class TPS2RenderGroup
{
public:
	TArray<unsigned short> dBoneIndices;
	int dmaPacketSize;
	void* hndIndex;
	int m_flags;
	int m_TableSize;
	DMABlockTable* m_vtxTables;
	TPS2ColorStreamTable* m_colorStream;
	TPS2RenderGroup();
	~TPS2RenderGroup();
};

TArchive& operator <<(TArchive& archive, TPS2RenderGroup*& pGroup);

inline TArchive& operator <<(TArchive& archive, TPS2RenderGroup*& pGroup)
{
	if (archive.IsReading())
		pGroup = new TPS2RenderGroup;

	if (archive.version >= 0x90030)
		archive << pGroup->m_flags;

	if (archive.version >= 0x48007)
	{
		archive << pGroup->dBoneIndices;
		archive << pGroup->dmaPacketSize;
		if (archive.IsReading())
			pGroup->hndIndex = new char[pGroup->dmaPacketSize];
		archive.Serialize(pGroup->hndIndex, pGroup->dmaPacketSize);
	}

	if (archive.version >= 0x9000c)
	{
		archive << pGroup->m_TableSize;
		if (pGroup->m_TableSize)
		{
			if (archive.IsReading())
				pGroup->m_vtxTables = new DMABlockTable;
			archive << pGroup->m_vtxTables;
			if (archive.IsReading() && pGroup->m_vtxTables)
				pGroup->m_vtxTables->SetPointers(pGroup->hndIndex);
		}
	}
	return archive;
}

// invented: the debug info records no name for this inlined free helper
inline void FreeRenderGroupArray(TArray<TPS2RenderGroup*>* pArray)
{
	for (int i = 0; i < pArray->Length(); i++)
		delete (*pArray)[i];
	pArray->Reset();
	delete pArray;
}

TPS2RenderGroup::TPS2RenderGroup()
{
	dmaPacketSize = 0;
	m_TableSize = 0;
	m_colorStream = 0;
	m_vtxTables = 0;
	m_flags = 0;
}

TPS2RenderGroup::~TPS2RenderGroup()
{
	if (hndIndex)
	{
		CDMAMemManager::DeferredDelete(hndIndex);
		hndIndex = 0;
	}

	if (m_vtxTables)
	{
		delete m_vtxTables;
		m_vtxTables = 0;
	}

}

#endif
