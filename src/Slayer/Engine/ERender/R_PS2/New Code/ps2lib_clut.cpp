#include "ps2lib_clut.h"
#include "ps2_dmamanager.h"

PS2Clut* PS2Clut::s_freeList;
PS2Clut* PS2Clut::s_pFree;
PS2SimpleCacheManager* PS2Clut::s_pVRAMManager;
unsigned int PS2Clut::s_maxCluts;

// Pending declarations on PS2Surface and PS2SimpleCache in StdMoviePS2.h.
PS2SimpleCacheManager* GetSurfaceVRAMManager();
void FreeCacheHandle(PS2SimpleCache*);
























































































void PS2Clut::Init() // NONMATCHING: needs PS2Surface::s_pVRAMManager in StdMoviePS2.h
{






	CreateHandles();

	if (s_freeList)
	{


		s_pVRAMManager = GetSurfaceVRAMManager();
	}
}




















PS2Clut* PS2Clut::Create(const void* pSrcData, unsigned int pixType, unsigned int numEntries, unsigned int flags)
{



	if (!s_pFree)
	{

		CreateHandles();
	}




	s_pFree->CreateMe(pSrcData, pixType, numEntries, flags);

	PS2Clut* pClut = s_pFree;


	s_pFree = s_pFree->m_pNextFree;

	return pClut;
}



void PS2Clut::CreateMe(const void* pSrcData, unsigned int pixType, unsigned int numEntries, unsigned int flags) // NONMATCHING: upload size and local address register allocation
{
	unsigned int w, h;
	
	unsigned int bufferSize;
	unsigned int bpp;


	m_desc.m_pixelType = pixType;
	m_desc.m_allocFlags = flags;
	m_desc.m_bOwnedByTexture = false;


	if (numEntries == 256)
	{

		w = 16;
		h = 16;
	}
	else

	{
		w = 8;
		h = 2;
	}

	switch (pixType)
	{
	case 0: // QUIRK: no default, unsupported pixel types leave bufferSize and bpp unset.

		bufferSize = numEntries * 4;
		bpp = 32; break;
	case 2:
	case 10:
		bpp = 16;
		bufferSize = numEntries * 2;
		break;
	}



	m_desc.m_bufferSize = ((bufferSize + 255) & ~255) >> 8;


	u_long128* pLocalSrc;
	u_long128* pClutSrc = (u_long128*)pSrcData;

	pLocalSrc = 0;
	if (pClutSrc)
	{













		pLocalSrc = new u_long128[PS2SurfaceUploadData::GetUploadSize(bufferSize, flags & 0x20)];
	}

	m_uploadData.m_blockOffset = 0;
	m_uploadData.m_pageWidth = 1;
	m_uploadData.m_pixelType = pixType;
	m_uploadData.CalcSrcAddressAndCopy(pLocalSrc, pClutSrc, w, h, 0, 0, w, h, bpp, flags & 0x20);

	unsigned int localAddress = 0;

	if (flags & 0x10)
	{

		s_pVRAMManager->Allocate(m_pVRAMMem, m_desc.m_bufferSize);

		m_pVRAMMem->m_cacheStatus = 0;

		localAddress = m_pVRAMMem->m_address;
	}




	m_desc.m_tex0Data = (localAddress & 0x3fff) | ((pixType & 15) << 14) | (1 << 24);




}




bool PS2Clut::SetExplicitSrcAddress(void* pDataSource)
{
	DmaRefClass* pDMARefTag = (DmaRefClass*)m_uploadData.m_srcAddress + 5;


	if (pDMARefTag->addr != (unsigned int)pDataSource)
	{




		pDMARefTag->addr = (unsigned int)pDataSource;

		return true;
	}
	return false;

}



void PS2Clut::Delete() // NONMATCHING: needs PS2SimpleCache::Free in StdMoviePS2.h
{
	if (this && !m_desc.m_bOwnedByTexture)
	{
		u_long128* pLocalSrc = (u_long128*)m_uploadData.m_srcAddress;



		if (pLocalSrc)

			delete[] pLocalSrc;


		if (m_pVRAMMem)

			FreeCacheHandle(m_pVRAMMem);




		Reset();


		m_pNextFree = s_pFree;
		s_pFree = this;
	}
}
