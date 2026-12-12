// flags: -inline deferred
// The upload constructor inlines Reset, defined below it.
#include "ps2lib_surface.h"
#include "ps2_dmamanager.h"
#include "stdMemory.h"

enum { DMA_REF_TAG = 0x3000, DMA_RET_TAG = 0x6000 };
enum { GS_TRXPOS = 0x51, GS_TRXREG = 0x52, GS_TRXDIR = 0x53 };































































// UNWRITTEN: /* static */ int PS2Surface::MathLog2(int num)
// {
//   int workNum;
//   int leadingZeroCount;












// }



















// UNWRITTEN: /* static */ void PS2Surface::CreateHandles()
// {
//   PS2Surface* pHandleBlock;
//   PS2Surface* pSurface;
//   int count;
//   PS2Surface* pNext;



























// }








// UNWRITTEN: /* static */ void PS2Surface::Init()
// {
//   qwd128* pSyncPathData;
//   int a;
//   DmaRefClass* pDMATagPtr;
//   qwd128* gifData;
























































































// }








PS2SurfaceUploadData::PS2SurfaceUploadData()
{
	Reset();
}


void PS2SurfaceUploadData::Reset()
{
	m_blockOffset = 0;
	m_pageWidth = 0;
	m_pixelType = 0;
	m_srcAddress = 0;
}























































// UNWRITTEN: /* static */ PS2Surface* PS2Surface::Create(const char* allocName, const void* pSrcData, int numMipMapLevels, unsigned int pixType, unsigned int flags, unsigned int w, unsigned int h, int mipKValue, unsigned int swizzleFlags, unsigned int xOffset, unsigned int yOffset, int cutOutWidth, int cutOutHeight)
// {
//   TTrivialMemoryPool* pSave;
//   short refine;




































// }








// UNWRITTEN: void PS2Surface::CreateMe(const char*, const void* pSrcData, int numMipMapLevels, unsigned int pixType, unsigned int flags, unsigned int w, unsigned int h, int mipKValue, unsigned int swizzleFlags, unsigned int xOffset, unsigned int yOffset, int cutOutWidth, int cutOutHeight)
// {
//   int bpp;
//   int numCluts;
//   PS2Clut** ppClut;
//   int localAddress;
//   unsigned int minFilter;
//   unsigned int magFilter;
//   int pageWidth;
//   PS2SurfaceUploadData* pUploadData;
//   int surfaceWidth;
//   int surfaceHeight;
//   unsigned int mipCount;
//   unsigned long mipMapData;
//   unsigned int mipShift;
//   int totalNumBlocks;
//   int totalSrcSize;
//   fta510* pLocalSrc;
//   fta510* pMipSrc;
//   int uploadPageWidth;
//   int transferType;
//   int trxWidth;
//   int trxHeight;
//   int trxPageWidth;
//   int logWidth;
//   int logHeight;





































































































































































































// }























































void PS2SurfaceUploadData::CalcSrcAddressAndCopy(u_long128*& pLocalSrc, u_long128*& pMipSrc, int width, int height, int xOffset, int yOffset, int trxWidth, int trxHeight, int bpp, unsigned int uploadFlags)
{
	if (pLocalSrc)
	{
		DmaRefClass* pDMATag = (DmaRefClass*)pLocalSrc;
		qwd128* pGifData = (qwd128*)(pDMATag + 1);
		int transferSize = (bpp * (width * height)) >> 7;

		m_srcAddress = (unsigned int)pLocalSrc;

		pGifData[0].ul64[0] = ((unsigned long)xOffset << 32) | ((unsigned long)yOffset << 48);
		pGifData[0].ul64[1] = GS_TRXPOS;
		pGifData[1].ul64[0] = (unsigned long)trxWidth | ((unsigned long)trxHeight << 32);
		pGifData[1].ul64[1] = GS_TRXREG;
		pGifData[2].ul64[0] = 0;
		pGifData[2].ul64[1] = GS_TRXDIR;
		pGifData[3].ul64[0] = transferSize | (2UL << 58);
		pGifData[3].ul64[1] = 0;

		if (uploadFlags & 0x20)
		{
			DmaRefClass* pDMARefTag = (DmaRefClass*)(pGifData + 4);


			pDMARefTag->qwc = transferSize;
			pDMARefTag->cmd = DMA_REF_TAG;
			pDMARefTag->addr = (unsigned int)pMipSrc;
			pDMARefTag->vifInst0 = 0;
			pDMARefTag->vifInst1 = 0;
			++pDMARefTag;

			pDMARefTag->qwc = 0;
			pDMARefTag->cmd = DMA_RET_TAG;
			pDMARefTag->addr = 0;
			pDMARefTag->vifInst0 = 0;
			pDMARefTag->vifInst1 = 0;
			++pDMARefTag;


			pDMATag->cmd = DMA_CNT_TAG;
			pDMATag->qwc = 4;
			pDMATag->addr = 0;
			pDMATag->vifInst0 = 0;
			pDMATag->vifInst1 = 0;

			pLocalSrc = (u_long128*)pDMARefTag;
		}

		else
		{


			pDMATag->cmd = DMA_RET_TAG;
			pDMATag->qwc = transferSize + 4;
			pDMATag->addr = 0;
			pDMATag->vifInst0 = 0;
			pDMATag->vifInst1 = 0;

			MemCpy(pGifData + 4, pMipSrc, transferSize << 4);

			pLocalSrc += transferSize + 5;
		}

		if (pMipSrc) pMipSrc += transferSize;
	}
	else
	{
		m_srcAddress = 0;
	}
}








// UNWRITTEN: unsigned char PS2Surface::SetExplicitSrcAddress(void* pDataSource)
// {
//   unsigned int srcAddress;
//   unsigned int srcOffset;
//   PS2SurfaceUploadData* pUploadData;
//   int mipLevelCnt;
//   DmaRefClass* pDMARefTag;
//   qwd128* pPacketData;
//   DmaRefClass* dmaTagPtr;
//   unsigned int baseAddress;


































































// }








// UNWRITTEN: void PS2Surface::PreBakeDMA(const void* pSrcData, int chunkWidth, int chunkHeight, int offsetX, int offsetY)
// {
//   int chunkSize;
//   int numBigSubChunks;
//   int totalSize;
//   int numChunks;
//   fta510* pLocalSrc;
//   qwd128* pPacketData;
//   fta510* pRawSrc;
//   int y;
//   int x;
//   DmaRefClass* dmaTagPtr;
//   int chunkSize;
//   int totalSize;
//   int numChunksToGo;
//   int totalDMASize;
//   fta510* pLocalSrc;
//   qwd128* pPacketData;
//   fta510* pRawSrc;
//   DmaRefClass* pDMATag;
//   int y;
//   int x;
//   DmaRefClass* dmaTagPtr;

































































































































// }









// UNWRITTEN: /* static */ int PS2Surface::ComputeTotalBufferSize(int bpp, int surfaceWidth, int surfaceHeight, int numMipLevels)
// {
//   int logWidth;
//   int logHeight;
//   int numBlocks;
//   VRAMOffsets& vramData;
//   VRAMOffsets& vramData;
//   int width;
//   int height;
//   int width;
//   int height;








































// }












































// UNWRITTEN: void PS2Surface::AttachClut(PS2Clut* pClut)
// {
//   int logWidth;
//   int logHeight;
//   VRAMOffsets* pVRAMLayout;


























// }








// UNWRITTEN: void PS2Surface::Delete()
// {
//   fta510* pLocalSrc;
//   int i;






































// }













































































// UNWRITTEN: /* static */ void PS2Surface::CacheTextureGroup(int numTextures, PS2Surface** texList)
// {
//   PS2Surface** ppSurface;
//   int texCount;
//   PS2Surface* pSurface;
//   PS2Surface* pSurface;
//   PS2SimpleCache* pVRAMMem;

























































































































// }








// UNWRITTEN: void PS2Surface::UploadMe()
// {









// }








// UNWRITTEN: /* static */ void PS2Surface::ClearUpdateStatus()
// {

























// }









// UNWRITTEN: /* static */ void PS2Surface::SynchroniseUploads(bool bResync)
// {


























































































































// }












































































// UNWRITTEN: void PS2Surface::Upload()
// {
//   unsigned int baseVRAMAddress;
//   PS2SurfaceUploadData* pUploadData;
//   int mip;
//   int totalCluts;
//   unsigned int baseVRAMAddress;
//   PS2Clut** ppClut;
//   int numCluts;
//   unsigned int mipAddress[4];




























































































// }

















































































































































































































// UNWRITTEN: void PS2Surface::ExplicitTransfer(PS2Surface* pDestSurface)
// {
//   PS2SurfaceInternalUploadData uploadBlock;
//   int bytesWidth;
//   int blockHeight;
//   int blockSize;
//   int offsetX;
//   int offsetY;
//   int destPageWidth;
//   int srcBlitPixType;
//   int heightRemaining;
//   unsigned int vramAddress;
//   unsigned int srcAddress;
//   unsigned char bLoadingStarted;
//   unsigned int bClosePacket;
//   unsigned int transferAmountQWords;
//   unsigned int vramAddress;
//   int destPageWidth;
//   unsigned int vramAddress;
//   int offsetX;
//   int offsetY;
//   int bytesWidth;
//   int blockHeight;
//   int blockSize;
//   int heightRemaining;
//   unsigned int srcAddress;
//   unsigned int addressType;
//   unsigned long oldIMR;
//   sceGsStoreImage storeImage;
//   int vcnt;
//   unsigned int transferAmountQWords;
//   PS2SurfaceInternalUploadData uploadBlock;
//   int srcOffsetX;
//   int srcOffsetY;
//   int destOffsetX;
//   int destOffsetY;
//   int srcPageWidth;
//   int destPageWidth;
//   int transferWidth;
//   int transferHeight;
//   int destBlitPixType;
//   unsigned int srcVRAMAddress;
//   unsigned int destVRAMAddress;
//   unsigned int initVIF[4];








































































































































































































































































































































































// }
