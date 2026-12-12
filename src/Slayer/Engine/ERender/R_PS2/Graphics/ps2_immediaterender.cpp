// flags: -sdatathreshold 4
// EndRender accesses the eight-byte s_uvBias through HI16/LO16 and s_numMatrices through GP.
#include "gamePolyRender.h"
#include "ps2_immediaterender.h"
#include "ps2_renderMaterial.h"
struct TIMMPrimType
{
	unsigned short m_shaderPrim;
	short m_shaderOverride;
};
static TIMMPrimType ps2PrimTypes[] =
{
	{ 0xffff, -1 },
	{ 0, -1 },
	{ 1, -1 },
	{ 3, -1 },
	{ 4, 0 },
	{ 4, 1 },
	{ 4, 2 }
};
class TIMMUVBias
{
public:
	union
	{
		struct
		{
			float m_x;
			float m_y;
		};
		unsigned long m_data;
	};
};

namespace TIMMRenderManager
{
	TIMMUVBias s_uvBias;
	int s_numMatrices = 1;
	bool s_bScissorEnabled = true;
}
namespace TPS2IMMRenderManager
{
	int m_noKickCount;
	PS2IMM2DVertex m_immVertex;
}

static TMaterial s_ImmMaterial;
namespace TMaterialSortManager
{
	inline void SetAttributes(TMaterialSortUnit* unit, void* attributes, unsigned int passIndex)
	{
		unit->m_Attributes = attributes;
		unit->m_passIndex = passIndex;
	}
}




namespace TIMMRenderManager
{
	inline void Reset()
	{
		s_numMatrices = 1;
		s_bScissorEnabled = true;
	}
}



#include "ps2_immediatebuffer.h"
#include "ps2_attrcache.h"
bool TImmediate2DRenderer::BeginRender(int numVertices, int primType, bool)
{
	using namespace TMaterialSortManager;











	m_noKickCount = 0;

	qwd128* pVertexData = TPlatformPolyRender::Build2DPackets(&m_immVertex, numVertices, ps2PrimTypes[primType].m_shaderPrim);






	TMaterialSortManager::SetMaterial();
	if (s_activeUnit) s_activeUnit->SetType(6);
	if (s_activeUnit) SetAttributes(s_activeUnit, 0, s_materialPassIdx);
	if (s_activeUnit) s_activeUnit->m_MatrixArray = 0;
	if (s_activeUnit) s_activeUnit->m_renderData = pVertexData;


	return true;

}








void TImmediate2DRenderer::SetMaterial(void* texture, int renderFlags, unsigned int category)
{



	TPolyRenderer_Implement::SetMaterial(&s_ImmMaterial, texture, renderFlags);

	TMaterialSortManager::SetMaterial(&s_ImmMaterial, category);
}
#include "StdCollide.h"
#include "StdMathMatrix.h"

namespace TIMMRenderManager
{
	unsigned int m_numImmVertsCount;

	inline bool VertexLimitExceeded(unsigned int count, unsigned int extra)
	{
		if (m_numImmVertsCount + count >= 2500 + extra)
			return true;
		m_numImmVertsCount += count;
		return false;
	}
}







void TImmediate2DRenderer::EndRender() { }



bool TImmediate3DRenderer::BeginRender(TMatrix4* matrix, int numVertices, int primType, bool, float frameAlpha, TMeshAttributes* attr)
{
	using namespace TMaterialSortManager;
	if (TImmediateBuffer::sActiveHandle < 0)
	{
		unsigned int extra = TImmediateBuffer::sBackupBuffer ? (TImmediateBuffer::sBackupBuffer->m_bufferSize - 8) / 4 : 0;

		if (TIMMRenderManager::VertexLimitExceeded(numVertices, extra))

			return false;
	}

	using namespace TPS2IMMRenderManager;
	g_pSPRMem->m_id = 0;
	m_rawVertex = *reinterpret_cast<PS2RAWVertex*>(&g_pSPRMem->m_data);






	TIMMPrimType& primData = ps2PrimTypes[primType];

	unsigned int lowLevelPrimType = primData.m_shaderPrim;

	m_noKickCount = 0;







	qwd128* pVertexData = TPlatformRawRender::BuildPackets(&m_rawVertex, numVertices, lowLevelPrimType, s_curMaterial->m_renderLayer.m_dLayer[0].m_texture != 0, attr != 0);

	int matrixCnt = 0;
	do
	{
		TPolyRenderer_RenderAttribute* polyRenderAttr = static_cast<TPolyRenderer_RenderAttribute*>(AllocateAligned(sizeof(TPolyRenderer_RenderAttribute)));

		polyRenderAttr->m_PrimType = lowLevelPrimType;
		polyRenderAttr->m_particleShader = primData.m_shaderOverride;
		polyRenderAttr->m_bEnableScissoring = TIMMRenderManager::s_bScissorEnabled;
		polyRenderAttr->m_tintColour.data = 0x007f7f7f;

		if (attr)
		{

			polyRenderAttr->m_numLight = attr->m_nLights;
			polyRenderAttr->m_ambient = attr->m_ambient;
			polyRenderAttr->m_ambient.a *= frameAlpha;
			polyRenderAttr->m_pShaderData = attr->m_pShaderData;
		}
		else
		{
			polyRenderAttr->m_numLight = 0;
			polyRenderAttr->m_ambient = TRGBA(frameAlpha, 0.0f, 0.0f, 0.0f);

			if (lowLevelPrimType != 4)
				polyRenderAttr->m_pShaderData = PS2AttrCacheSystemAPI::PreCacheVUData(0x80000000, matrix, 1.0f, 0, 0, 0, matrix, 478, 0, 0);
			else
			{
				TMaterialPassData* pPassData = static_cast<TMaterialPassData*>(AllocateAligned(sizeof(TMaterialPassData)));

				pPassData->m_pVUData = PS2AttrCacheSystemAPI::PreCacheParticleVUData(matrix, true);

				polyRenderAttr->m_pShaderData = pPassData;
				polyRenderAttr->m_PrimType = 1;
			}
		}



		TMaterialSortManager::SetMaterial();
		if (s_activeUnit) s_activeUnit->SetType(5);
		if (s_activeUnit) SetAttributes(s_activeUnit, polyRenderAttr, s_materialPassIdx);
		if (s_activeUnit) s_activeUnit->m_MatrixArray = matrix;
		if (s_activeUnit) s_activeUnit->m_renderData = pVertexData;



		++matrixCnt;
		++matrix;
	} while (matrixCnt < TIMMRenderManager::s_numMatrices);

	return true;

}




void* TImmediate3DRenderer::GetTextureSurface(void* texture, int frameNum)
{
	if (!texture)
		return 0;
	void* texHandle;
	TETexture* pTex = static_cast<TETexture*>(texture);

	if (frameNum >= 0 && pTex->dAnimatedFrames.Length() > 0)
	{
		texHandle = pTex->dAnimatedFrames[frameNum];
	}
	else
	{
		texHandle = pTex->mipmap;
	}

	return texHandle;
}

void TImmediate3DRenderer::SetMaterial(void* texture, int renderFlags, unsigned int category)
{

	TMaterial* material;

	if (category == 2) material = &TPlatformRenderMaterial::m_dynamicMaterialPool[TPlatformRenderMaterial::m_dynamicMaterialCount++];
	else material = &s_ImmMaterial;

	TPolyRenderer_Implement::SetMaterial(material, texture, renderFlags);

	TMaterialSortManager::SetMaterial(material, category);
}


void TImmediate3DRenderer::AssignMaterial(TMaterial* pMaterial, unsigned int category)
{
	TMaterialSortManager::SetMaterial(pMaterial, category);
}
#include "EGInterface.h"
#include "RenderInterface.h"
TMaterial* TImmediate3DRenderer::CreateMaterial(void* texture, int renderFlags) // NONMATCHING: needs TIF_Render_Implement inheritance for pRender in StdMoviePS2.h
{
	TMaterial* material = new TMaterial;

	material->m_ambient.a = 1;
	material->m_flags = 0;

	bool clamp = false;




	if (texture)
	{
		material->m_renderLayer.m_numTextures = 1;
		material->m_renderLayer.m_dLayer[0].m_texture = texture;
		clamp = (renderFlags & 0x2000) ? 1 : 0;
	}
	else
	{

		material->m_renderLayer.m_numTextures = 0;
		material->m_renderLayer.m_dLayer[0].m_texture = 0;
	}


	bool ZRead = !(renderFlags & 0x100);
	bool ZWrite = !(renderFlags & 0x200);
	bool addBlend = (renderFlags & 0x400) ? 1 : 0;

	if (renderFlags & 0x800)
		material->m_flags |= 0x20;

	if (renderFlags & 0x4000)
		material->m_flags |= 1;

	material->m_renderLayer.m_descriptor = gI->pRender->GetDefaultDescriptor(addBlend, ZWrite, ZRead, clamp, true);

	return material;
}
#include "ps2_dmamanager.h"

static unsigned int s_PS2PrimType[] = { 3, 4, 6, 1, 4 };

enum
{
	ParticlePrimitive = 4,
	TriangleStripPrimitive = 1,
	VifStcycl = 0x01000000,
	VifStmod = 0x05000000,
	VifMscnt = 0x17000000,
	VifStmask = 0x20000000,
	VifStcol = 0x31000000,
	UnpackMaskedV4 = 0x7c00c000,
	UnpackV4 = 0x6c008000,
	UnpackV2 = 0x64008000,
	DmaRet = 0x6000,
	AcceleratedUncached = 0x30000000
};

static inline unsigned int VertexBlockSize(unsigned int count, unsigned int stride)
{
	return ((count * stride + 63) & ~15) >> 4;
}






void TImmediate3DRenderer::EndRender()
{
	TIMMRenderManager::s_uvBias.m_data = 0;
	TIMMRenderManager::Reset();

}














































































































































void PS2RAWVertex::NextBlock()
{
	if (m_numTotalVertsToGo)
	{
		--m_numBlocks;

		m_pBaseAddress += m_blockSizeBytes;

		if (m_vtxStripBreakCount)
		{
			u_long128* pDst = reinterpret_cast<u_long128*>(m_pBaseAddress);
			u_long128* pSrc = reinterpret_cast<u_long128*>(m_pCurrentAddress) - 8;


			if (m_stride != 64)
			{
				pDst[0] = pSrc[2];
				pDst[1] = pSrc[3];
				pDst[2] = pSrc[4];
				pDst[3] = pSrc[5];
				pDst[4] = pSrc[6];
				pDst[5] = pSrc[7];
				m_pCurrentAddress = reinterpret_cast<unsigned char*>(pDst + 6);
			}
			else
			{
				pDst[0] = pSrc[0];
				pDst[1] = pSrc[1];
				pDst[2] = pSrc[2];
				pDst[3] = pSrc[3];
				pDst[4] = pSrc[4];
				pDst[5] = pSrc[5];
				pDst[6] = pSrc[6];
				pDst[7] = pSrc[7];
				m_pCurrentAddress = reinterpret_cast<unsigned char*>(pDst + 8);
			}
		}
		else
			m_pCurrentAddress = m_pBaseAddress;

		if (!m_numBlocks)
		{

			m_numVertsToGoThisBlock = m_vertsLastPacket - m_vtxStripBreakCount;
		}
		else
		{

			m_numVertsToGoThisBlock = m_numVertsThisBlock;
		}
	}
}






static unsigned int s_vertexPerPacket[5];



void TPlatformRawRender::Init()
{
	unsigned int useVertsPerPacket, vtxCntMin, vtxCntMultiple, i = 0;
	for (; i < 5; ++i)
	{
		useVertsPerPacket = 63;
		switch (i)
		{


		case 1:
			vtxCntMin = 3;
			vtxCntMultiple = 1;
			break;

		case 3:
			vtxCntMin = 2;
			vtxCntMultiple = 2;
			break;

		default:
		case 0:
			vtxCntMin = 3;
			vtxCntMultiple = 3;
			break;

		case 2:
			vtxCntMin = 2;
			vtxCntMultiple = 2;
			break;

		case 4:
			vtxCntMin = 1;
			vtxCntMultiple = 1;
			useVertsPerPacket = 66;
			break;
		}



		s_vertexPerPacket[i] = PacketVertexCount(useVertsPerPacket, vtxCntMin, vtxCntMultiple);
	}


	s_vertexPerPacket[4] /= 4;
}


qwd128* TPlatformRawRender::BuildPackets(PS2RAWVertex* curVertex, unsigned int totalVerts, unsigned int primType, bool isTextured, bool bIsVtxLit) // NONMATCHING: unresolved PS2 break intrinsic in GetBuffer and IncreaseBuffer, packet loop scheduling
{
	qwd128* pVertexData;
	qwd128* pDMAData;
	DmaRefClass* dmaTagPtr;
	unsigned int colStreamFlag;
	int vtxStride;
	int theBlockNum, theBlockIndex;

	curVertex->m_numTotalVertsToGo = totalVerts;
	curVertex->m_numVertices = totalVerts;
	curVertex->m_vertsPerPacket = s_vertexPerPacket[primType];
	curVertex->m_vtxStripBreakCount = 0;







	if (totalVerts >= curVertex->m_vertsPerPacket)
	{


		curVertex->m_vertsLastPacket = curVertex->m_vertsPerPacket;
		if (primType == TriangleStripPrimitive)
		{

			curVertex->m_vtxStripBreakCount = 2;
		}
	}
	
	else
	{
		curVertex->m_vertsPerPacket = totalVerts;
		curVertex->m_vertsLastPacket = totalVerts;
	}






	vtxStride = 4;
	colStreamFlag = 0;
	if (primType != ParticlePrimitive)
	{
		if (!bIsVtxLit)
		{
			colStreamFlag = 0x8000;
			vtxStride = 3;
		}
	}
	else
	{
		vtxStride = 2;
	}



	curVertex->m_pBaseAddress = 0;


	curVertex->m_pCurrentAddress = 0;
	curVertex->m_stride = vtxStride * 16;

	curVertex->m_headerData[0].ui32[0] = VifStcycl | vtxStride | (vtxStride << 8);
	curVertex->m_headerData[0].ui32[1] = VifStcol;
	curVertex->m_headerData[0].ui32[2] = 3;
	curVertex->m_headerData[0].ui32[3] = 0;

	curVertex->m_headerData[1].ui32[0] = 0;
	curVertex->m_headerData[1].ui32[1] = 0;
	curVertex->m_headerData[1].ui32[2] = VifStmod;
	curVertex->m_headerData[1].ui32[3] = VifStmask;

	if (primType != ParticlePrimitive)
	{
		curVertex->m_headerData[2].ui32[0] = 0x80;
		curVertex->m_headerData[2].ui32[1] = 0;
		curVertex->m_headerData[2].ui32[2] = 0;
	}
	else
		curVertex->m_headerData[2].ul128 = 0;
	int totalDMADataSize;
	int completeVertsDMABlockSize = 0;
	int remainderVertsDMABlockSize = 0;
	int remainingVerts = totalVerts;


	int numQWordsThisStream = VertexBlockSize(curVertex->m_vertsPerPacket, curVertex->m_stride);
	curVertex->m_numQWordsToTransfer = numQWordsThisStream;


	if (remainingVerts >= curVertex->m_vertsPerPacket)
	{






		theBlockNum = (remainingVerts - curVertex->m_vertsPerPacket) / (curVertex->m_vertsPerPacket - curVertex->m_vtxStripBreakCount);
		remainingVerts -= curVertex->m_vertsPerPacket + theBlockNum * (curVertex->m_vertsPerPacket - curVertex->m_vtxStripBreakCount);
		remainingVerts += curVertex->m_vtxStripBreakCount;
		++theBlockNum;
	}
	else
		theBlockNum = 0;

	completeVertsDMABlockSize += numQWordsThisStream;

	if (remainingVerts != curVertex->m_vtxStripBreakCount)
	{
		numQWordsThisStream = VertexBlockSize(remainingVerts, curVertex->m_stride);
		curVertex->m_numLastPacketQWordsToTransfer = numQWordsThisStream;

		remainderVertsDMABlockSize += numQWordsThisStream;
	}
	else
		curVertex->m_numLastPacketQWordsToTransfer = curVertex->m_numQWordsToTransfer;

	qwd128 tailBlockData[3];
	int blockTailSize;





	tailBlockData[0].ui32[0] = VifStmod;
	tailBlockData[0].ui32[1] = VifStcycl | 0x101;
	tailBlockData[0].ui32[2] = UnpackV4 | (1 << 16);

	if (primType != ParticlePrimitive)
	{

		unsigned int gifHeader = s_PS2PrimType[primType] | 0x48;

		if (isTextured)
			gifHeader |= 0x10;

		qwd128 gifTag;
		gifTag.ul64[0] = (3UL << 60) | ((unsigned long)gifHeader << 47) | (1UL << 46) | 0x8000;

		tailBlockData[0].ui32[3] = gifTag.ui32[0];
		tailBlockData[1].ui32[0] = gifTag.ui32[1];

		tailBlockData[1].ui32[3] = VifMscnt;

		blockTailSize = 2;

		curVertex->m_headerData[2].ui32[3] = UnpackMaskedV4 | (curVertex->m_vertsPerPacket * vtxStride << 16) | 1;
	}
	else
	{
		tailBlockData[0].ui32[3] = 0;
		tailBlockData[1].ul128 = 0;
		tailBlockData[1].fl32[1] = 1.0f;
		tailBlockData[1].ui32[3] = UnpackV2 | (1 << 16) | 1;

		tailBlockData[2].ul128 = 0;
		tailBlockData[2].ui32[3] = VifMscnt;

		blockTailSize = 3;

		curVertex->m_headerData[2].ui32[3] = UnpackMaskedV4 | (curVertex->m_vertsPerPacket * vtxStride << 16) | 2;
	}




	completeVertsDMABlockSize += blockTailSize;
	totalDMADataSize = completeVertsDMABlockSize * theBlockNum;
	int totalNumBlocks = theBlockNum;

	if (remainingVerts != curVertex->m_vtxStripBreakCount)
	{
		remainderVertsDMABlockSize += blockTailSize;

		curVertex->m_vertsLastPacket = remainingVerts;

		totalDMADataSize += remainderVertsDMABlockSize;
		++totalNumBlocks;
	}




	unsigned int baseAddress = (unsigned int)TImmediateBuffer::GetBuffer(totalDMADataSize + 4);
	pDMAData = (qwd128*)(((baseAddress + 127) & ~127) | AcceleratedUncached);



	curVertex->m_blockSizeBytes = completeVertsDMABlockSize * 16;
	curVertex->m_numVertsToGoThisBlock = curVertex->m_vertsPerPacket;
	curVertex->m_numVertsThisBlock = curVertex->m_vertsPerPacket - curVertex->m_vtxStripBreakCount;




	dmaTagPtr = (DmaRefClass*)pDMAData;

	dmaTagPtr->qwc = 0;
	dmaTagPtr->cmd = DmaRet;
	dmaTagPtr->addr = 0;
	dmaTagPtr->vifInst0 = 0x6001004e;
	dmaTagPtr->vifInst1 = 0;

	qwd128* vifTagPtr = pDMAData + 1;
	vifTagPtr[0].ui32[0] = VifStmask;
	vifTagPtr[0].ui32[1] = 0xfffffffc;
	vifTagPtr[0].ui32[2] = 0x70010011;
	vifTagPtr[0].ui32[3] = 0;

	vifTagPtr[1].ui32[0] = 0;
	vifTagPtr[1].ui32[1] = VifStmask;

	vifTagPtr[1].ui32[2] = 0xfffffff0;
	vifTagPtr[1].ui32[3] = 0x7401003b;

	vifTagPtr[2].ul64[0] = TIMMRenderManager::s_uvBias.m_data;
	vifTagPtr[2].ul64[1] = 0;


	pVertexData = vifTagPtr + 3;

	curVertex->m_numBlocks = totalNumBlocks - 1;
	curVertex->m_pBlockStart = pVertexData;



	for (theBlockIndex = 0; theBlockIndex < totalNumBlocks; ++theBlockIndex)
	{
		pVertexData = curVertex->BuildBlock(pVertexData, theBlockIndex, tailBlockData, vtxStride, primType, colStreamFlag);
	}







	dmaTagPtr->qwc = pVertexData - vifTagPtr;
	unsigned int endAddress = (unsigned int)pVertexData & ~AcceleratedUncached;
	TImmediateBuffer::IncreaseBuffer((((endAddress - baseAddress + 127) & ~127) + 16) >> 4, 0);


	TPS2IMMRenderManager::m_noKickCount = 0;

	return (qwd128*)((unsigned int)pDMAData & ~AcceleratedUncached);
}
