#ifndef GAMEPOLYRENDER_H
#define GAMEPOLYRENDER_H

#include "EGlobalPolyRenderer.h"
#include "StdGlobalMaterial.hpp"
#include "GameAPIRender.h"
#include "ps2_vu0.h"

class CurrentIMMVertex
{
public:
	float m_x;
	float m_y;
	float m_z;
	int m_bNoKick;
	float m_s;
	float m_t;
	float pad1; // DWARF: pad1 at +0x18
	float pad2; // DWARF: pad2 at +0x1c
	float m_colComponent[4];
} __attribute__((aligned(16)));

class PS2IMMStream
{
public:
	qwd128 m_headerData[3];
	unsigned char* m_pBaseAddress;
	unsigned char* m_pCurrentAddress;
	short m_numQWordsToTransfer;
	unsigned char m_numLastPacketQWordsToTransfer;
	unsigned char m_stride;
};

class TPolyRenderer_MeshAttributes
{
public:
	TRGBA m_ambient;
	TRLight* m_pLights;
	int m_numLight;
	TColor m_TintColor;
};

class PS2IMMVertex
{
public:
	unsigned int m_streamsEdited;
	qwd128* m_pBlockStart;
	short m_lastIndex;
	short m_blockSizeBytes;
	short m_numVertsToGoThisBlock;
	unsigned char m_vertsPerPacket;
	unsigned char m_vertsLastPacket;
	short m_numVertsThisBlock;
	short m_numTotalVertsToGo;
	short m_numVertices;
	unsigned char m_vtxStripBreakCount;
	unsigned char m_numBlocks;
	unsigned char m_numWholeBlocksToGo;
	bool m_bVtxCacheInvalid;
	CurrentIMMVertex* m_pQueryVertex;
	CurrentIMMVertex m_currentVertex[2];
	PS2IMMStream m_streamData[4];

	PS2IMMVertex();
	bool FindBlock(int index, int& blockNum, int& blockIndex);
	void SetVertex(int vtxIndex);
	void NextVertex();
};



class TPolyRenderer_Implement
{
public:
	struct SlowDeleteItem
	{
		qwd128* m_pBuff;
		unsigned char m_counter;

	};

	static TArray<SlowDeleteItem> s_dSlowDelete;

	virtual ~TPolyRenderer_Implement();
	PS2IMMVertex m_curVertex;
	qwd128* m_pVertexData;
	TMaterial m_material;
	unsigned char m_primType;
	bool m_recording;
	int m_flags;
	short m_textureFrame;
	short m_nVerts;
	short m_noKickCount;
	unsigned short m_groupHint;
	short m_nLights;
	TVector2 m_uvBias;
	TRLight m_dLights[4];

	TPolyRenderer_Implement();
	void Render(bool wireframe, const TMatrix4* pWorldMtx, const TPolyRenderer_MeshAttributes* pMeshAttributes);
	void SetMaterialDescriptor(void* hDescriptor);
	static unsigned short GetGroupCategory(EnumPolyRendererGroup groupHint);
	static void SetMaterial(TMaterial* material, void* texture, int flag);
	void BeginRecording(int numberOfVertices, int renderFlags, void* texture, int, EnumPolyRendererGroup groupHint);

	void ReleaseVertexData()
	{
		if (m_pVertexData)
		{
			if (m_flags & TPolyRenderer_StripData::STATIC_STORAGE)
				{
				SlowDeleteItem item;
				item.m_pBuff = m_pVertexData;
				item.m_counter = 2;
				s_dSlowDelete.Add(item);
			}
			m_pVertexData = 0;
		}
	}
};

class TMaterialPassData;
class TPolyRenderer_RenderAttribute
{
public:
	TRGBA m_ambient;
	unsigned char m_numLight;
	unsigned char m_PrimType;
	bool m_bEnableScissoring;
	signed char m_particleShader;
	TColor m_tintColour;
	TMaterialPassData* m_pShaderData;
};

namespace TPlatformPolyRender
{
	void Init();
	unsigned int ValidateType(int renderFlags);
	qwd128* BuildPackets(PS2IMMVertex* curVertex, unsigned int totalVerts, unsigned int primType, bool isTextured, bool isStaticStorage, bool bIsVtxLit);
}

namespace PS2AttrCacheSystemAPI
{
	TMaterialPassData* PreCacheVUData(unsigned int dataToLoad, const TMatrix4* pFXWorldMtx, float matrixScale, const TRLight* plights, unsigned int numLights,
		const TVector* pObjectCentre, const TMatrix4* pWorldMtxForScreen, unsigned int vuDataBase, const TRGBA* pAmbient, const TVector2* pUVBias);
}

#include "ps2_materialsort.h"
namespace TMaterialSortManager
{








	inline void* AllocateAligned(int size)
	{
		qwd128* pData = s_alnMemPools + s_alnCurMem;
		s_alnCurMem += (size + 15) / 16;
		return pData;
	}

	inline void StartMaterial(TMaterial* material, unsigned short group)
	{
		SetMaterial(material, group);




		SetMaterial();
	}
}

#endif
