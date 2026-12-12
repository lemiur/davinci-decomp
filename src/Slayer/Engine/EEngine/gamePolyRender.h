#ifndef GAMEPOLYRENDER_H
#define GAMEPOLYRENDER_H

#include "EGlobalPolyRenderer.h"
#include "StdGlobalMaterial.hpp"
#include "GameAPIRender.h"

class qwd128
{
public:
	union
	{
		u_long128 ul128;
		unsigned long long ul64[2];
		unsigned int ui32[4];
		float fl32[4];
		unsigned short ui16[8];
	};
};
class CurrentIMMVertex;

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
	qwd128 m_currentVertex[6];
	qwd128 m_streamData[16];

	PS2IMMVertex();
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
	unsigned int ValidateType(int flags);
	qwd128* BuildPackets(PS2IMMVertex* curVertex, unsigned int totalVerts, unsigned int primType, bool isTextured, bool isStaticStorage, bool bIsVtxLit);
}

namespace PS2AttrCacheSystemAPI
{
	TMaterialPassData* PreCacheVUData(unsigned int dataToLoad, const TMatrix4* pFXWorldMtx, float matrixScale, const TRLight* plights, unsigned int numLights,
		const TVector* pObjectCentre, const TMatrix4* pWorldMtxForScreen, unsigned int vuDataBase, const TRGBA* pAmbient, const TVector2* pUVBias);
}

class TMaterialSortUnit
{
public:
	unsigned char unk0[0x14]; // m_callRenderFunction, m_Material, m_curDescriptor, m_Next, m_texture
	void* m_Attributes;
	TMatrix4* m_MatrixArray;
	void* m_renderData;
	unsigned short m_passIndex;
	unsigned short m_paletteIdx;
	unsigned int m_iMaterial;
	void* m_mesh;
	void* m_group;

	void SetType(unsigned int type);
};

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
