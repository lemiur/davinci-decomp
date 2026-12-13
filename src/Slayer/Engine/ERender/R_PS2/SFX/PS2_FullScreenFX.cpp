#include "PS2_FullScreenFX.h"
#include "ps2lib_clut.h"
#include "ps2_dmahelper.h"

PS2FSCommon cmnFSFX;

void AttachPalette(PS2Surface* surface, PS2Clut* palette);











































// UNWRITTEN: void PS2FSCommon::Init()
// {
//   unsigned int* pPalData;
//   int i;
//   unsigned int numQWords;
//   qwd128* pDMAData;
//   int numPass;
//   sceGifTag* pGifTag;
//   int y;
//   int x;
//   int x;



















































































































// }





// UNWRITTEN: /* static */ void PS2FSCommon::InitSharedStates()
// {













// }



// UNWRITTEN: /* static */ void PS2FSCommon::ClearBuffer(const PS2Surface* pDestSurface, unsigned int pixelMask, unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
// {
//   int numStrips;
//   int pixelType;
//   int i;
































// }



// UNWRITTEN: /* static */ void PS2FSCommon::BufferCopyScale(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int r, int g, int b, bool useTexAlpha, unsigned long alphaBlend, bool bUseAlphaTest, unsigned int pixelMask, const TDisplaceProperties* pDisplacement)
// {
//   int pwrWidth;
//   int pwrHeight;
//   int srcPageWidth;
//   int numStrips;
//   int xStep;
//   int yStep;
//   int xOffset;
//   int yOffset;
//   int xNext;
//   int scaledWidth;
//   int scaledHeight;
//   int x;




















































































// }






// UNWRITTEN: /* static */ void PS2FSCommon::CopyRGtoBA(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int writeMask)
// {
//   int height;
//   int tw;
//   int th;
//   int uvHeight;
//   int iVertStrip;





























// }





// UNWRITTEN: /* static */ void PS2FSCommon::CopyStripRGtoBA(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int pageNum)
// {
//   int srcHeight;
//   int tw;
//   int th;
//   int uvHeight;
//   int xVal;
//   int startX;
//   int endX;
//   int stripNum;



























// }




// UNWRITTEN: /* static */ void PS2FSCommon::AddBtoB(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int pageNum)
// {
//   int destHeight;
//   int tw;
//   int th;
//   int stripStart;
//   int stripNum;
























// }




// UNWRITTEN: void PS2FSCommon::AddAtoB(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface)
// {
//   int tw;
//   int th;
//   int iVertStrip;






























// }




// UNWRITTEN: void PS2FSCommon::CopyBtoA(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int pageNum)
// {
//   int tw;
//   int th;
//   int src_block_addr;
//   int dest_block_addr;
//   int i;
//   int num_pages;
//   PS2ClutDesc* pClutDesc;
//   int destPageWidth;
//   int srcPageWidth;
//   int srcPage;
//   int destPage;
//   int srcAddress;
//   int destAddress;












































// }




// UNWRITTEN: void PS2FSCommon::CalcLuminosity(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface)
// {
//   PS2Surface* pRTargetStrip;
//   int numPages;
//   int pageNum;










































// }





// UNWRITTEN: void PS2FSCommon::CopyZtoA(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, bool bUseDestTest)
// {
//   int dest_h;
//   int tw;
//   int th;
//   int cnt;
//   int src_xoffset;
//   int dest_xoffset;
//   int num_strips;




















































// }


















// UNWRITTEN: /* static */ void PS2FSCommon::BlurWidth(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int srcWidth, int srcHeight)
// {
//   int tw;
//   int th;
//   int pixelTypeSrc;
//   int pixelTypeDest;
//   int destWidth;
//   float s0;
//   float t0;
//   float s1;
//   float t1;
//   float s0;
//   float t0;
//   float s1;
//   float t1;
//   float s0;
//   float t0;
//   float s1;
//   float t1;
//   float s0;
//   float t0;
//   float s1;
//   float t1;




























































// }






// UNWRITTEN: /* static */ void PS2FSCommon::BlurHeight(const PS2Surface* pSrcSurface, const PS2Surface* pDestSurface, int srcWidth, int srcHeight)
// {
//   int tw;
//   int th;
//   int pixelTypeSrc;
//   int pixelTypeDest;
//   int destHeight;
//   float s0;
//   float t0;
//   float s1;
//   float t1;
//   float s0;
//   float t0;
//   float s1;
//   float t1;
//   float s0;
//   float t0;
//   float s1;
//   float t1;
//   float s0;
//   float t0;
//   float s1;
//   float t1;




























































// }



void PS2FSCommon::AddPalette(PS2Clut* pClut) // NONMATCHING: needs PS2Surface::AttachClut in StdMoviePS2.h
{
	if (m_numPalettes >= 4)
	{
		m_numPalettes = 0;

		++m_clutTextureIndex;
	}



	if (!m_pClutTextures[m_clutTextureIndex])
	{

		m_pClutTextures[m_clutTextureIndex] = PS2Surface::Create("FX PALETTE", 0, 0, 19, 1, 0, 0, 0, 0, 0, 0, -1, -1);
	}

	AttachPalette(m_pClutTextures[m_clutTextureIndex], pClut);

	++m_numPalettes;
}



void PS2FSCommon::UpdatePalette() // NONMATCHING: inline MarkDirty first row differs
{
	for (int i = 0; i <= m_clutTextureIndex; ++i)
	{
		if (m_pClutTextures[i])
		{
			m_pClutTextures[i]->MarkDirty();
		}
	}
}



// UNWRITTEN: void PS2FSCommon::UploadPalettes()
// {
//   int i;









// }


















void PS2FSDMA::Begin(int packetSize, const char*) // NONMATCHING: OpenPacket default VIF word folded
{
	estimatedTotalPacketSize = packetSize;


	TDMAHelper::Vif1Stream()->OpenPacket(packetSize);
	TDMAHelper::Vif1Stream()->Word(VIFSTALL_WAIT_FOR_PROG_GS);















}




void PS2FSDMA::End()
{
	TDMAHelper::Vif1Stream()->Nop();
	TDMAHelper::Vif1Stream()->Nop();
	TDMAHelper::Vif1Stream()->Nop();
	TDMAHelper::Vif1Stream()->Word(VIFSTALL_WAIT_FOR_PROG_GS);
	TDMAHelper::Vif1Stream()->ClosePacket();

















}




void PS2FSDMA::BeginGSPacked()
{
	TDMAHelper::Vif1Stream()->BeginGif(VIFSTALL_NONE);
}


















void PS2FSDMA::EndGSPacked()
{
	TDMAHelper::Vif1Stream()->EndGif(VIFUPLOAD_TO_GS, GIFPACKET_CLOSE);
}
