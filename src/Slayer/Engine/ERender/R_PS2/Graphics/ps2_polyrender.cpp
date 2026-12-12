#include "gamePolyRender.h"
#include "ps2_immediaterender.h"

static qwd128 s_vertexCompressionScales[3];
static qwd128 s_vertexDecompressionScales[4];
static unsigned int s_vertexPerPacket[5];

float PS2IMM2DVertex::m_pixelOffsetU;
float PS2IMM2DVertex::m_pixelOffsetV;
int PS2IMM2DVertex::m_pixelOffsetX;
int PS2IMM2DVertex::m_pixelOffsetY;

#include "ps2_attrcache.h"
#include "StdCollide.h"
#include "StdMathMatrix.h"
#include "EGInterface.h"
#include "RenderInterface.h"
#include "ps2_immediatebuffer.h"
#include "ps2_dmamanager.h"
#include "ps2lib_viewport.h"














static unsigned int s_PS2PrimType[] = { 3, 4, 6, 1, 3 };

static inline int StreamSize(int count, int stride)
{
	return ((count * stride + 40 + 15) & ~15) >> 4;
}

static inline void InitStream(PS2IMMStream& stream, unsigned int unpack, int count)
{
	stream.m_pBaseAddress = 0;
	stream.m_pCurrentAddress = 0;
	stream.m_headerData[2].ui32[1] = unpack | (count << 16);
	stream.m_numQWordsToTransfer = StreamSize(count, stream.m_stride);
}

static inline qwd128* BuildVertexBlocks(PS2IMMVertex* curVertex, unsigned int streamUsedFlags, unsigned int colStreamFlag, qwd128* tailBlockData)
{
	qwd128* pVertexData = curVertex->m_pBlockStart;
	for (int block = 0; block <= curVertex->m_numBlocks; ++block)
	{
		PS2IMMStream* pStream = curVertex->m_streamData;
		for (int streamNum = 0; streamNum < 4; ++streamNum, ++pStream)
		{
			if (!(streamUsedFlags & (1 << streamNum)))
				continue;

			int count = pStream->m_numQWordsToTransfer;
			if (curVertex->m_numBlocks && block == curVertex->m_numBlocks)
			{
				pStream->m_headerData[2].ui32[1] &= 0xff00ffff;
				pStream->m_headerData[2].ui32[1] |= curVertex->m_vertsLastPacket << 16;
				count = pStream->m_numLastPacketQWordsToTransfer;
			}
			pVertexData[count - 1].ul128 = 0;
			pVertexData[count].ul128 = 0;
			pVertexData[0] = pStream->m_headerData[0];
			pVertexData[1] = pStream->m_headerData[1];
			pVertexData[2] = pStream->m_headerData[2];

			if (!pStream->m_pBaseAddress)
			{
				pStream->m_pBaseAddress = (unsigned char*)pVertexData + 40;
				pStream->m_pCurrentAddress = pStream->m_pBaseAddress;
			}
			pVertexData += count;
		}

		unsigned int numVerts = block == curVertex->m_numBlocks ? curVertex->m_vertsLastPacket : curVertex->m_vertsPerPacket;
		pVertexData[0] = tailBlockData[0];
		pVertexData[1] = tailBlockData[1];
		pVertexData[0].ui32[3] |= numVerts;
		pVertexData[1].ui32[1] = (numVerts << 4) | 4;
		pVertexData[1].ui32[2] = colStreamFlag;
		pVertexData += 2;
	}
	return pVertexData;
}




























inline bool PS2IMMVertex::FindBlock(int index, int& blockNum, int& blockIndex)
{
	if (index >= m_vertsPerPacket)
	{
		int vertsPerBlock = m_vertsPerPacket - m_vtxStripBreakCount;
		int wholeBlocks = (index - m_vertsPerPacket) / vertsPerBlock;
		blockIndex = index + m_vtxStripBreakCount - (m_vertsPerPacket + wholeBlocks * vertsPerBlock);
		blockNum = wholeBlocks + 1;
		return true;
	}
	blockNum = 0;
	blockIndex = index;
	return false;
}






































void PS2IMMVertex::SetVertex(int vtxIndex)
{
	int blockNum, blockIndex;

	if (m_streamsEdited)
	{

		NextVertex();
	}

	m_numTotalVertsToGo = m_numVertices - vtxIndex;




	qwd128* pBlockStart = m_pBlockStart;



	if (FindBlock(vtxIndex, blockNum, blockIndex))
	{


		pBlockStart += blockNum * m_blockSizeBytes / sizeof(qwd128);


		m_numWholeBlocksToGo = m_numBlocks - blockNum;

		if (blockNum == m_numBlocks)
		{
			m_numVertsToGoThisBlock = m_vertsLastPacket - blockIndex;


			for (int streamNum = 0; streamNum < 4; ++streamNum)
			{

				if (m_streamData[streamNum].m_pBaseAddress)
				{
					unsigned char* pBaseAddress = (unsigned char*)pBlockStart + 40;

					m_streamData[streamNum].m_pBaseAddress = pBaseAddress;
					m_streamData[streamNum].m_pCurrentAddress = pBaseAddress + blockIndex * m_streamData[streamNum].m_stride;

					pBlockStart += m_streamData[streamNum].m_numLastPacketQWordsToTransfer;
				}
			}

			return;
		}



		m_numVertsToGoThisBlock = m_vertsPerPacket - blockIndex;

	}
	else
	{

		m_numWholeBlocksToGo = m_numBlocks;
		m_numVertsToGoThisBlock = m_vertsPerPacket - vtxIndex;
	}


	for (int streamNum = 0; streamNum < 4; ++streamNum)
	{

		if (m_streamData[streamNum].m_pBaseAddress)
		{
			unsigned char* pBaseAddress = (unsigned char*)pBlockStart + 40;

			m_streamData[streamNum].m_pBaseAddress = pBaseAddress;
			m_streamData[streamNum].m_pCurrentAddress = pBaseAddress + blockIndex * m_streamData[streamNum].m_stride;

			pBlockStart += m_streamData[streamNum].m_numQWordsToTransfer;
		}
	}
}





































































































void PS2IMMVertex::NextVertex() // NONMATCHING: VU0 packing operands and block rollover scheduling
{
	--m_numVertsToGoThisBlock;
	--m_numTotalVertsToGo;

	m_pQueryVertex = m_currentVertex;
	m_bVtxCacheInvalid = true;

	unsigned char** position = &m_streamData[0].m_pCurrentAddress;
	unsigned char** uv = &m_streamData[1].m_pCurrentAddress;
	unsigned char** color = &m_streamData[3].m_pCurrentAddress;
	CurrentIMMVertex* vertex = m_currentVertex;
	qwd128* scales = s_vertexCompressionScales;
	unsigned int* edited = &m_streamsEdited;

	asm
	{
		.set noreorder
		lqc2 vf4, 0(scales)
		lqc2 vf1, 0(vertex)
		lqc2 vf2, 16(vertex)
		lqc2 vf3, 32(vertex)
		lqc2 vf5, 16(scales)
		vmulx.xyz vf1, vf1, vf4x
		vmuly.xy vf2, vf2, vf4y
		vmulax.xyzw ACC, vf3, vf5x
		vmaddw.xyzw vf3, vf5, vf1w
		pnor t6, zero, zero
		vaddz.xyz vf1, vf1, vf4z
		vaddz.xy vf2, vf2, vf4z
		vftoi0.xyzw vf10, vf3
		dsll t6, t6, 1
		vmaxx.xyzw vf1, vf1, vf0x
		vmaxx.xyzw vf2, vf2, vf0x
		qmfc2 t0, vf10
		dsrl t5, t0, 24
		pexew t1, t0
		vminiw.xyzw vf1, vf1, vf4w
		vminiw.xyzw vf2, vf2, vf4w
		dsll t1, t1, 16
		or t1, t1, t5
		lw t7, 0(edited)
		or t5, t1, t0
		vftoi0.xyzw vf1, vf1
		vftoi0.xyzw vf2, vf2
		pexeh t0, t0
		pexcw t0, t0
		lw t1, 0(color)
		dsrl t0, t0, 8
		or t0, t0, t5
		addi t1, t1, 4
		andi t5, t7, 8
		qmfc2 t3, vf1
		qmfc2 t4, vf2
		beq t5, zero, skipColor
		nop
		sw t0, -4(t1)
	skipColor:
		sw t1, 0(color)

		lw t5, 12(vertex)
		pand t4, t4, t6
		lw t1, 0(uv)
		or t4, t4, t5
		addi t1, t1, 4
		pexch t0, t4
		andi t5, t7, 2
		sw t1, 0(uv)
		andi t7, t7, 1
		beq t5, zero, skipUV
		nop
		sw t0, -4(t1)
	skipUV:
		pexeh t4, t3

		lw t1, 0(position)
		beq t7, zero, skipPosition
		pexew t5, t3
		sh t3, 0(t1)
		sh t4, 2(t1)
		sh t5, 4(t1)
	skipPosition:
		addi t1, t1, 6
		sw t1, 0(position)
	}






	if (m_numTotalVertsToGo)
	{
		if (!m_numVertsToGoThisBlock)
		{
			--m_numWholeBlocksToGo;

			if (!m_numWholeBlocksToGo)
			{

				unsigned char* pBaseAddress = m_streamData[0].m_pBaseAddress + m_blockSizeBytes;


				for (int streamID = 0; streamID < 4; ++streamID)
				{
					if (m_streamData[streamID].m_pBaseAddress)
					{
						m_streamData[streamID].m_pBaseAddress = pBaseAddress;

						if (m_vtxStripBreakCount)
						{

							int shortCnt = (2 * m_streamData[streamID].m_stride) / sizeof(unsigned short);
							unsigned short* pSrc = (unsigned short*)m_streamData[streamID].m_pCurrentAddress - shortCnt;
							unsigned short* pDest = (unsigned short*)m_streamData[streamID].m_pBaseAddress;

							while (shortCnt--)
							{
								*pDest++ = *pSrc++;
							}

							m_streamData[streamID].m_pCurrentAddress = (unsigned char*)pDest;
						}
						else
							m_streamData[streamID].m_pCurrentAddress = m_streamData[streamID].m_pBaseAddress;

						pBaseAddress += m_streamData[streamID].m_numLastPacketQWordsToTransfer * sizeof(qwd128);
					}
				}

				m_numVertsToGoThisBlock = m_vertsLastPacket - m_vtxStripBreakCount;
			}
			else
			{
				m_numVertsToGoThisBlock = m_numVertsThisBlock;


				for (int streamID = 0; streamID < 4; ++streamID)
				{
					if (m_streamData[streamID].m_pBaseAddress)
					{
						m_streamData[streamID].m_pBaseAddress += m_blockSizeBytes;

						if (m_vtxStripBreakCount)
						{

							int shortCnt = (2 * m_streamData[streamID].m_stride) / sizeof(unsigned short);
							unsigned short* pSrc = (unsigned short*)m_streamData[streamID].m_pCurrentAddress - shortCnt;
							unsigned short* pDest = (unsigned short*)m_streamData[streamID].m_pBaseAddress;

							while (shortCnt--)
							{
								*pDest++ = *pSrc++;
							}

							m_streamData[streamID].m_pCurrentAddress = (unsigned char*)pDest;
						}
						else
							m_streamData[streamID].m_pCurrentAddress = m_streamData[streamID].m_pBaseAddress;
					}
				}
			}
		}
	}





































































	m_currentVertex[0].m_bNoKick = 0;
	m_streamsEdited = 0;
}





































































































































































void PS2IMM2DVertex::NextVertex()
{
	--m_numVertsToGoThisBlock;
	--m_numTotalVertsToGo;

	qwd128* vifData = m_currentVertBuf;

	if (!m_isTextured)
	{
		vifData[0].ui32[0] = m_currentVertex.m_color[0];
		vifData[0].ui32[1] = m_currentVertex.m_color[1];
		vifData[0].ui32[2] = m_currentVertex.m_color[2];
	}
	else
	{
		vifData[0].ui32[0] = m_currentVertex.m_color[0] >> 1;
		vifData[0].ui32[1] = m_currentVertex.m_color[1] >> 1;
		vifData[0].ui32[2] = m_currentVertex.m_color[2] >> 1;
	}

	vifData[0].ui32[3] = m_currentVertex.m_color[3] >> 1;

	vifData[1].fl32[0] = m_currentVertex.m_s + m_pixelOffsetU;
	vifData[1].fl32[1] = m_currentVertex.m_t + m_pixelOffsetV;
	vifData[1].fl32[2] = 1.0f;
	vifData[1].ui32[3] = 0;

	vifData[2].ui32[0] = m_pixelOffsetX + (m_currentVertex.m_x << 4);
	vifData[2].ui32[1] = m_pixelOffsetY + (m_currentVertex.m_y << 4);
	vifData[2].ui32[2] = m_currentVertex.m_z;

	if (m_currentVertex.m_bNoKick) vifData[2].ui32[3] = 0x8000;
	else vifData[2].ui32[3] = 0;

	m_currentVertBuf += 3;


	if (m_numTotalVertsToGo)
	{
		if (!m_numVertsToGoThisBlock)
		{
			if (m_numTotalVertsToGo < m_vertsPerPacket)
			{
				m_numVertsToGoThisBlock = m_numTotalVertsToGo;
			}
			else

				m_numVertsToGoThisBlock = m_numVertsThisBlock;


			m_currentVertBuf += 2;




			qwd128* ADCData = m_currentVertBuf;
			qwd128* lastVifData = vifData - 6;


			for (unsigned int i = 0; i < m_vtxStripBreakCount; ++i)
			{
				ADCData[i * 3] = lastVifData[i * 3];
				ADCData[i * 3 + 1] = lastVifData[i * 3 + 1];
				ADCData[i * 3 + 2] = lastVifData[i * 3 + 2];
				ADCData[i * 3 + 2].ui32[3] = 0x8000;
			}

			m_currentVertBuf += 3 * m_vtxStripBreakCount;
		}
	}

	m_currentVertex.m_bNoKick = 0;
}
void TPlatformPolyRender::Init() // NONMATCHING: division result uses a separate register and an extra delay nop
{
	unsigned int vtxCntMin;
	unsigned int vtxCntMultiple;
	s_vertexCompressionScales[0].fl32[0] = 1.0f;
	s_vertexCompressionScales[0].fl32[1] = 4096.0f;
	s_vertexCompressionScales[0].fl32[2] = 32768.0f;
	s_vertexCompressionScales[0].fl32[3] = (float)(unsigned short)0xffff;
	s_vertexCompressionScales[1].fl32[0] = 128.0f / 255.0f;
	s_vertexCompressionScales[1].fl32[3] = 0.5f;

	s_vertexDecompressionScales[0].fl32[0] = 1.0f;
	s_vertexDecompressionScales[0].fl32[1] = -32768.0f;
	s_vertexDecompressionScales[0].fl32[2] = -32768.0f;
	s_vertexDecompressionScales[0].fl32[3] = 1.0f / 4096.0f;
	s_vertexDecompressionScales[1].ui32[0] = 0;
	s_vertexDecompressionScales[1].ui32[1] = 255;
	s_vertexDecompressionScales[1].ui32[2] = 0;
	s_vertexDecompressionScales[1].ui32[3] = 255;
	s_vertexDecompressionScales[2].ui32[0] = 255;
	s_vertexDecompressionScales[2].ui32[1] = 0;
	s_vertexDecompressionScales[2].ui32[2] = 255;
	s_vertexDecompressionScales[2].ui32[3] = 0;
	s_vertexDecompressionScales[3].ui32[0] = 0x3fff0000;




	for (unsigned int i = 0; i < 4; ++i)
	{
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
		}



		s_vertexPerPacket[i] = PacketVertexCount(66, vtxCntMin, vtxCntMultiple);
	}

	TPlatformRawRender::Init();
}












unsigned int TPlatformPolyRender::ValidateType(int renderFlags)
{
	unsigned int primType = 0;

	switch (renderFlags & 0xff000000)
	{
	case 0x01000000:
		primType = 0;
		break;
	case 0x07000000:
		primType = 1;
		break;
	case 0x02000000:
		primType = 3;
		break;
	case 0x04000000:
		primType = 2;
		break;
	default:
		break;
	}


	return primType;
}



qwd128* TPlatformPolyRender::BuildPackets(PS2IMMVertex* curVertex, unsigned int totalVerts, unsigned int primType, bool isTextured, bool isStaticStorage, bool bIsVtxLit) // NONMATCHING: needs PS2 debug break intrinsic in immediate buffer and stream loop scheduling
{
	qwd128* pVertexData;
	qwd128* pDMAData;
	DmaRefClass* dmaTagPtr;
	unsigned int colStreamFlag;
	unsigned int streamUsedFlags;
	int theBlockNum, theBlockIndex;




	curVertex->m_numTotalVertsToGo = totalVerts;
	curVertex->m_numVertices = totalVerts;
	curVertex->m_vertsPerPacket = s_vertexPerPacket[primType];
	curVertex->m_vtxStripBreakCount = 0;




	if (totalVerts >= curVertex->m_vertsPerPacket)
	{



		curVertex->m_vertsLastPacket = curVertex->m_vertsPerPacket;


		if (primType == 1)

			curVertex->m_vtxStripBreakCount = 2;
	}
	else
	{
		curVertex->m_vertsPerPacket = totalVerts;
		curVertex->m_vertsLastPacket = totalVerts;
	}




	if (!bIsVtxLit)
	{

		colStreamFlag = 0x8000;
		streamUsedFlags = 0xb;

		InitStream(curVertex->m_streamData[3], 0x6e00c002, curVertex->m_vertsPerPacket);
		InitStream(curVertex->m_streamData[2], 0x6a00c004, 0);
	}
	else
	{

		colStreamFlag = 0;
		streamUsedFlags = 7;

		InitStream(curVertex->m_streamData[3], 0x6e00c002, 0);
		InitStream(curVertex->m_streamData[2], 0x6a00c004, curVertex->m_vertsPerPacket);
	}

	InitStream(curVertex->m_streamData[0], 0x7900c001, curVertex->m_vertsPerPacket);
	InitStream(curVertex->m_streamData[1], 0x6500c003, curVertex->m_vertsPerPacket);






	int totalDMADataSize;
	int completeVertsDMABlockSize = 0;
	int remainderVertsDMABlockSize = 0;
	PS2IMMStream* pStream = curVertex->m_streamData;


	curVertex->FindBlock(totalVerts, theBlockNum, theBlockIndex);


	int remainingVerts = theBlockIndex - curVertex->m_vtxStripBreakCount;

	for (int streamNum = 0; streamNum < 4; ++streamNum, ++pStream)
	{
		if (streamUsedFlags & (1 << streamNum))
		{


			completeVertsDMABlockSize += pStream->m_numQWordsToTransfer;

			if (remainingVerts)
			{
				int numQWordsThisStream = StreamSize(theBlockIndex, pStream->m_stride);


				pStream->m_numLastPacketQWordsToTransfer = numQWordsThisStream;
				remainderVertsDMABlockSize += numQWordsThisStream;
			}
			else
				pStream->m_numLastPacketQWordsToTransfer = pStream->m_numQWordsToTransfer;
		}
	}

	completeVertsDMABlockSize += 2;
	int totalNumBlocks = theBlockNum;


	totalDMADataSize = theBlockNum * completeVertsDMABlockSize;

	if (remainingVerts)
	{
		remainderVertsDMABlockSize += 2;

		curVertex->m_vertsLastPacket = theBlockIndex;

		totalDMADataSize += remainderVertsDMABlockSize;
		++totalNumBlocks;
	}

	curVertex->m_blockSizeBytes = completeVertsDMABlockSize * sizeof(qwd128);
	curVertex->m_numVertsToGoThisBlock = curVertex->m_vertsPerPacket;
	curVertex->m_numVertsThisBlock = curVertex->m_vertsPerPacket - curVertex->m_vtxStripBreakCount;


	if (isStaticStorage)
	{


		pDMAData = new qwd128[totalDMADataSize + 2];
	}
	else
	{











		pDMAData = TImmediateBuffer::GetBuffer(totalVerts * 3 + 8);
	}

	qwd128 tailBlockData[2];







	unsigned int gifHeader = s_PS2PrimType[primType] | 0x48;

	if (isTextured)
		gifHeader |= 0x10;

	qwd128 gifTag;
	gifTag.ul64[0] = (3UL << 60) | ((unsigned long)gifHeader << 47) | (1UL << 46) | 0x8000;


	tailBlockData[0].ui32[0] = 0x05000000;
	tailBlockData[0].ui32[1] = 0x01000101;
	tailBlockData[0].ui32[2] = 0x6c018000;
	tailBlockData[0].ui32[3] = gifTag.ui32[0];
	tailBlockData[1].ui32[0] = gifTag.ui32[1];

	tailBlockData[1].ui32[3] = 0x17000000;



	dmaTagPtr = (DmaRefClass*)pDMAData;
	dmaTagPtr->qwc = 0;
	dmaTagPtr->cmd = 0x6000;
	dmaTagPtr->addr = 0;
	dmaTagPtr->vifInst0 = 0x6001004e;
	dmaTagPtr->vifInst1 = 0xcb008000;

	curVertex->m_numBlocks = curVertex->m_numWholeBlocksToGo = totalNumBlocks - 1;
	curVertex->m_pBlockStart = pDMAData + 1;
	pVertexData = BuildVertexBlocks(curVertex, streamUsedFlags, colStreamFlag, tailBlockData);


	dmaTagPtr->qwc = pVertexData - (pDMAData + 1);

	if (!isStaticStorage)

		TImmediateBuffer::IncreaseBuffer(pVertexData - pDMAData, "PolyRender");



	curVertex->m_currentVertex[0].m_x = 0;
	curVertex->m_currentVertex[0].m_y = 0;
	curVertex->m_currentVertex[0].m_z = 0;
	curVertex->m_currentVertex[0].m_bNoKick = 0;
	curVertex->m_currentVertex[0].m_s = 0;
	curVertex->m_currentVertex[0].m_t = 0;
	curVertex->m_currentVertex[0].pad1 = 0;
	curVertex->m_currentVertex[0].pad2 = 0;
	curVertex->m_currentVertex[0].m_colComponent[0] = 255;
	curVertex->m_currentVertex[0].m_colComponent[1] = 255;
	curVertex->m_currentVertex[0].m_colComponent[2] = 255;
	curVertex->m_currentVertex[0].m_colComponent[3] = 255;

	curVertex->m_streamsEdited = 0;





	return pDMAData;
}



qwd128* TPlatformPolyRender::Build2DPackets(PS2IMM2DVertex* curVertex, unsigned int totalVerts, unsigned int primType) // NONMATCHING: needs PS2Surface::m_desc and PS2DisplayManager base in StdMoviePS2.h and PS2 debug break
{
	int totalNumBlocks;
	qwd128* pVertexData;
	DmaRefClass* dmaTagPtr;





	PS2Surface* pTexture = (PS2Surface*)TMaterialSortManager::s_curMaterial->m_renderLayer.m_dLayer[0].m_texture;
	bool isTextured = pTexture != 0;


	curVertex->m_vtxStripBreakCount = 0;

	curVertex->m_isTextured = isTextured;


	curVertex->m_numTotalVertsToGo = totalVerts;
	curVertex->m_numVertices = totalVerts;
	curVertex->m_vertsPerPacket = s_vertexPerPacket[primType];



	int numRemainingVerts = 0;

	if (totalVerts >= curVertex->m_vertsPerPacket)
	{
		int totalNumVerts = totalVerts;

		if (primType == 1)
		{

			int numVtxBroken = totalVerts - curVertex->m_vertsPerPacket;
			int stripBlockSize = curVertex->m_vertsPerPacket - 2;
			int numBrokenBlocks = numVtxBroken / stripBlockSize + (numVtxBroken % stripBlockSize != 0);


			totalNumBlocks = 1 + numBrokenBlocks;
			totalNumVerts += numBrokenBlocks * 2;

			curVertex->m_vtxStripBreakCount = 2;
		}
		else
		{
			totalNumBlocks = totalNumVerts / curVertex->m_vertsPerPacket + (totalNumVerts % curVertex->m_vertsPerPacket != 0);
		}

		numRemainingVerts = totalNumVerts % curVertex->m_vertsPerPacket;
	}
	else
	{

		curVertex->m_vertsPerPacket = totalVerts;
		totalNumBlocks = 1;
	}



	curVertex->m_numVertsToGoThisBlock = curVertex->m_vertsPerPacket;
	curVertex->m_numVertsThisBlock = curVertex->m_vertsPerPacket - curVertex->m_vtxStripBreakCount;


	dmaTagPtr = (DmaRefClass*)TImmediateBuffer::GetBuffer(totalVerts * 3 + 8);







	unsigned int gifHeader = s_PS2PrimType[primType] | 0x48;

	if (isTextured) gifHeader |= 0x10;




	dmaTagPtr->qwc = 0;
	dmaTagPtr->cmd = 0x6000;
	dmaTagPtr->addr = 0;
	dmaTagPtr->vifInst0 = 0x11000000;
	dmaTagPtr->vifInst1 = 0x50000000 | (curVertex->m_vertsPerPacket * 3 + 1);


	pVertexData = (qwd128*)(dmaTagPtr + 1);
	curVertex->m_currentVertBuf = pVertexData + 1;

	unsigned int countPacket = curVertex->m_vertsPerPacket;

	for (int blockNum = 0; blockNum < totalNumBlocks; ++blockNum)
	{
		if (blockNum)
		{
			pVertexData->ui32[0] = 0;
			pVertexData->ui32[1] = 0;
			pVertexData->ui32[2] = 0;
			pVertexData->ui32[3] = 0x50000000 | (countPacket * 3 + 1);

			++pVertexData;
		}


		pVertexData->ul64[0] = countPacket | 0x8000UL | (1UL << 46) | ((unsigned long)gifHeader << 47) | (3UL << 60);
		pVertexData->ul64[1] = 0x521;

		pVertexData += countPacket * 3 + 1;

		if (blockNum == totalNumBlocks - 2 && numRemainingVerts)

			countPacket = numRemainingVerts;

	}


	dmaTagPtr->qwc = pVertexData - (qwd128*)(dmaTagPtr + 1);









	TImmediateBuffer::IncreaseBuffer(pVertexData - (qwd128*)dmaTagPtr, "PolyRender2D");

	RasterWindow* pRasterWindow = GetRasterWindow();



	PS2IMM2DVertex::m_pixelOffsetU = 0.5f / 256;
	PS2IMM2DVertex::m_pixelOffsetV = 0.5f / 256;
	PS2IMM2DVertex::m_pixelOffsetX = pRasterWindow->m_int4minx;
	PS2IMM2DVertex::m_pixelOffsetY = pRasterWindow->m_int4miny;

	if (pTexture)
	{
		PS2IMM2DVertex::m_pixelOffsetU = 0.5f / (SurfaceWidthField(pTexture) + 1);
		PS2IMM2DVertex::m_pixelOffsetV = 0.5f / (SurfaceHeightField(pTexture) + 1);
	}

	curVertex->m_currentVertex.m_bNoKick = 0;


	return (qwd128*)dmaTagPtr;



}






































PS2IMMVertex::PS2IMMVertex()
{

	m_streamData[0].m_headerData[0].ui32[0] = 0x01000104;
	m_streamData[0].m_headerData[0].ui32[1] = 0x30000000;
	m_streamData[0].m_stride = 6;

	m_streamData[0].m_headerData[0].ui32[2] = 0x4b000000;
	m_streamData[0].m_headerData[0].ui32[3] = 0x4b000000;
	m_streamData[0].m_headerData[1].ui32[0] = 0x4b000000;
	m_streamData[0].m_headerData[1].ui32[1] = 3;
	m_streamData[0].m_headerData[1].ui32[2] = 0x05000001;
	m_streamData[0].m_headerData[1].ui32[3] = 0x20000000;
	m_streamData[0].m_headerData[2].ui32[0] = 0xffffff40;







	m_streamData[1].m_headerData[0].ui32[0] = 0x01000104;
	m_streamData[1].m_headerData[0].ui32[1] = 0x30000000;
	m_streamData[1].m_stride = 4;

	m_streamData[1].m_headerData[0].ui32[2] = 0x45000000;
	m_streamData[1].m_headerData[0].ui32[3] = 0x45000000;
	m_streamData[1].m_headerData[1].ui32[0] = 0;
	m_streamData[1].m_headerData[1].ui32[1] = 0;
	m_streamData[1].m_headerData[1].ui32[2] = 0x05000001;
	m_streamData[1].m_headerData[1].ui32[3] = 0x20000000;
	m_streamData[1].m_headerData[2].ui32[0] = 0;


	m_streamData[3].m_headerData[0].ui32[0] = 0x01000104;
	m_streamData[3].m_headerData[0].ui32[1] = 0x30000000;
	m_streamData[3].m_stride = 4;

	m_streamData[3].m_headerData[0].ui32[2] = 0;
	m_streamData[3].m_headerData[0].ui32[3] = 0;
	m_streamData[3].m_headerData[1].ui32[0] = 0;
	m_streamData[3].m_headerData[1].ui32[1] = 0;
	m_streamData[3].m_headerData[1].ui32[2] = 0x05000000;
	m_streamData[3].m_headerData[1].ui32[3] = 0x20000000;
	m_streamData[3].m_headerData[2].ui32[0] = 0;




	m_streamData[2].m_headerData[0].ui32[0] = 0x01000104;
	m_streamData[2].m_headerData[0].ui32[1] = 0x30000000;
	m_streamData[2].m_stride = 3;

	m_streamData[2].m_headerData[0].ui32[2] = 0x47800000;
	m_streamData[2].m_headerData[0].ui32[3] = 0x47800000;
	m_streamData[2].m_headerData[1].ui32[0] = 0x47800000;
	m_streamData[2].m_headerData[1].ui32[1] = 0;
	m_streamData[2].m_headerData[1].ui32[2] = 0x05000001;
	m_streamData[2].m_headerData[1].ui32[3] = 0x20000000;
	m_streamData[2].m_headerData[2].ui32[0] = 0;
}


void TPolyRenderer_Implement::Render(bool wireframe, const TMatrix4* pWorldMtx, const TPolyRenderer_MeshAttributes* pMeshAttributes) // NONMATCHING: needs TIF_Render_Implement base in StdMoviePS2.h
{
	using namespace TMaterialSortManager;
	int groupHint;
	const TRLight* pLights;
	int numLights;









	if (m_flags & TPolyRenderer_StripData::STATIC_STORAGE)
	{








		groupHint = s_forceCategory == -1 ? m_groupHint : s_forceCategory;

		TPolyRenderer_RenderAttribute* attr = (TPolyRenderer_RenderAttribute*)AllocateAligned(sizeof(TPolyRenderer_RenderAttribute));

		attr->m_PrimType = m_primType;
		attr->m_particleShader = -1;
		attr->m_bEnableScissoring = true;

		if (pMeshAttributes)
		{
			pLights = pMeshAttributes->m_pLights;
			numLights = pMeshAttributes->m_numLight;

			attr->m_ambient = pMeshAttributes->m_ambient;
			attr->m_numLight = numLights;
			attr->m_tintColour.data = (pMeshAttributes->m_TintColor.data >> 1) & 0x7f7f7f00;
		}
		else
		{
			pLights = 0;
			numLights = 0;

			attr->m_ambient = TRGBA(1.0f, 0.0f, 0.0f, 0.0f);
			attr->m_numLight = 0;
			attr->m_tintColour.data = 0x7f7f7f00;
		}

		if (!wireframe)
		{
			TMaterialSortManager::SetMaterial(&m_material, groupHint);
		}
		else
		{
			TMaterial* material = gI->pRender->GetDefaultMaterial((EDefaultMaterial)4);

			gI->pRender->SetRender_ReferenceValue(TColor(255, 255, 255, 255));
			TMaterialSortManager::SetMaterial(material, groupHint);
		}


		TMaterialSortManager::SetMaterial();





		attr->m_pShaderData = PS2AttrCacheSystemAPI::PreCacheVUData(0x80000000, pWorldMtx, 1.0f, pLights, numLights, 0, pWorldMtx, 478, 0, 0);

		if (s_activeUnit) s_activeUnit->SetType(5);
		if (s_activeUnit) { s_activeUnit->m_Attributes = attr; s_activeUnit->m_passIndex = s_materialPassIdx; }
		if (s_activeUnit) s_activeUnit->m_renderData = m_pVertexData;
	}







}
