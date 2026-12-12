#ifndef PS2_IMMEDIATERENDER_H
#define PS2_IMMEDIATERENDER_H

class TMatrix4;
class TMaterial;
class TMeshAttributes;
#include "ps2_vu0.h"

class PS2RAWVertex
{
public:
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
	qwd128 m_headerData[3];
	unsigned char* m_pBaseAddress;
	unsigned char* m_pCurrentAddress;
	short m_numQWordsToTransfer;
	unsigned char m_numLastPacketQWordsToTransfer;
	unsigned char m_stride;

	void NextBlock();
	qwd128* BuildBlock(qwd128* data, int index, const qwd128* tail, int stride, unsigned int primType, unsigned int colStreamFlag)
	{
		qwd128* last;
		if (m_numBlocks && index == m_numBlocks)
		{
			m_headerData[2].ui32[3] = (m_headerData[2].ui32[3] & 0xff00ffff) | (m_vertsLastPacket * stride << 16);
			last = data + m_numLastPacketQWordsToTransfer - 1;
		}
		else
			last = data + m_numQWordsToTransfer - 1;

		last[0].ul128 = 0;
		last[1].ul128 = 0;
		data[0] = m_headerData[0];
		data[1] = m_headerData[1];
		data[2] = m_headerData[2];
		if (!m_pBaseAddress)
		{
			m_pBaseAddress = (unsigned char*)(data + 3);
			m_pCurrentAddress = m_pBaseAddress;
		}

		data = last + 1;
		unsigned int count = index == m_numBlocks ? m_vertsLastPacket : m_vertsPerPacket;
		data[0] = tail[0];
		data[1] = tail[1];
		if (primType != 4)
		{
			data[0].ui32[3] |= count;
			data[1].ui32[1] = (count << 4) | stride;
			data[1].ui32[2] = colStreamFlag;
			return data + 2;
		}
		data[2] = tail[2];
		data[0].ui32[3] = (count << 2) | 0x8000;
		data[1].ui32[0] = count;
		return data + 3;
	}
	void Advance()
	{
		--m_numTotalVertsToGo;
		if (--m_numVertsToGoThisBlock)
			m_pCurrentAddress += m_stride;
		else if (m_numTotalVertsToGo)
		{
			--m_numBlocks;
			m_pBaseAddress += m_blockSizeBytes;
			m_pCurrentAddress = m_pBaseAddress;
			m_numVertsToGoThisBlock = m_numBlocks ? m_vertsLastPacket : m_numVertsThisBlock;
		}
	}
};

namespace TPS2IMMRenderManager
{
	extern PS2RAWVertex& m_rawVertex;
}

namespace TImmediate3DRenderer
{
	void AssignMaterial(TMaterial* pMaterial, unsigned int category);
	void* GetTextureSurface(void* texture, int frameNum);
	void SetMaterial(void* texture, int renderFlags, unsigned int category);
	TMaterial* CreateMaterial(void* texture, int renderFlags);
	bool BeginRender(TMatrix4* matrix, int numVertices, int primType, bool, float frameAlpha, TMeshAttributes* attr);
	void EndRender();
}


class TCurrent2DIMMVertex
{
public:
	int m_x __attribute__((aligned(16)));
	int m_y, m_z;
	int m_bNoKick;
	float m_s, m_t;
	unsigned char m_color[4];
};

class PS2IMM2DVertex
{
public:
	static float m_pixelOffsetU, m_pixelOffsetV;
	static int m_pixelOffsetX, m_pixelOffsetY;
	int m_vertsPerPacket;
	int m_numVertsToGoThisBlock;
	int m_numVertsThisBlock;
	int m_numTotalVertsToGo;
	int m_numVertices;
	int m_vtxStripBreakCount;
	int m_isTextured;
	qwd128* m_currentVertBuf;
	TCurrent2DIMMVertex m_currentVertex;

	void NextVertex();
};

namespace TPS2IMMRenderManager
{
	extern int m_noKickCount;
	extern PS2IMM2DVertex m_immVertex;
}

namespace TImmediate2DRenderer
{
	void SetMaterial(void* texture, int renderFlags, unsigned int category);
	using TPS2IMMRenderManager::m_immVertex;
	using TPS2IMMRenderManager::m_noKickCount;
	bool BeginRender(int numVertices, int primType, bool);
	void EndRender();
	inline void SetColor(const TColor& color)
	{
		m_immVertex.m_currentVertex.m_color[0] = color.r;
		m_immVertex.m_currentVertex.m_color[1] = color.g;
		m_immVertex.m_currentVertex.m_color[2] = color.b;
		m_immVertex.m_currentVertex.m_color[3] = color.a;
	}
	inline void SetPosition(float x, float y, int z)
	{
		m_immVertex.m_currentVertex.m_x = x;
		m_immVertex.m_currentVertex.m_y = y;
		m_immVertex.m_currentVertex.m_z = z;
	}
	inline void SetUV(float s, float t)
	{
		m_immVertex.m_currentVertex.m_s = s;
		m_immVertex.m_currentVertex.m_t = t;
	}
	inline void NextVertex()
	{
		if (m_noKickCount)
		{
			--m_noKickCount;
			m_immVertex.m_currentVertex.m_bNoKick = 1;
		}
		m_immVertex.NextVertex();
	}
}
namespace TPlatformPolyRender
{
	qwd128* Build2DPackets(PS2IMM2DVertex* curVertex, unsigned int totalVerts, unsigned int primType);
}

namespace TPlatformRawRender
{
	void Init();
	qwd128* BuildPackets(PS2RAWVertex* curVertex, unsigned int totalVerts, unsigned int primType, bool isTextured, bool bIsVtxLit);
}

namespace TIMMRenderManager
{
	extern unsigned int m_numImmVertsCount;
}

static inline unsigned int PacketVertexCount(unsigned int capacity, unsigned int minimum, unsigned int multiple)
{
	int primitives = (capacity - minimum) / multiple + 1;
	return minimum + (primitives - 1) * multiple;
}

#endif
