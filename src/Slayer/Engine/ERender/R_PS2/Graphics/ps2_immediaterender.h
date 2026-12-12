#ifndef PS2_IMMEDIATERENDER_H
#define PS2_IMMEDIATERENDER_H

class TMatrix4;
class TMaterial;
class TMeshAttributes;
class qwd128;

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
	unsigned char unk14[0x3c]; // m_headerData and alignment
	unsigned char* m_pBaseAddress;
	unsigned char* m_pCurrentAddress;
	short m_numQWordsToTransfer;
	unsigned char m_numLastPacketQWordsToTransfer;
	unsigned char m_stride;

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
	void AssignMaterial(TMaterial* pMaterial, unsigned int flags);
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
	using TPS2IMMRenderManager::m_immVertex;
	using TPS2IMMRenderManager::m_noKickCount;
	bool BeginRender(int numVertices, int primType, bool);
	void EndRender();
	inline void SetColor(const TColor& color)
	{
		m_immVertex.m_currentVertex.m_color[0] = color.data >> 16;
		m_immVertex.m_currentVertex.m_color[1] = color.data >> 8;
		m_immVertex.m_currentVertex.m_color[2] = color.data;
		m_immVertex.m_currentVertex.m_color[3] = color.data >> 24;
	}
	inline void SetPosition(int x, int y, int z)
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
#endif
