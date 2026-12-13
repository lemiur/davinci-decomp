#include "stdMemory.h"
#include "ps2lib_vuenvironment.h"
#include "ps2lib_viewport.h"
#include "ps2lib_renderstates.h"

VUShaderManagerData VUShaderManager::s_shaderManager;
unsigned int VUShaderData::m_shaderDataFlags;
unsigned int VUShaderData::m_shaderDataMask;
MaterialSettingStates* VUShaderData::s_pFastShaderData;
qwd128* VUShaderData::s_pShaderData = (qwd128*)1; // QUIRK: initial invalid pointer, s_pShaderData at 0x1bca10.

// Pending the PS2DisplayManager base and PS2Surface descriptor in StdMoviePS2.h.
const _ScreenMatrixData* GetScreenData();
int SurfaceMathLog2(int num);
bool VUShaderData::s_bAllowSetLight;


































































VUShaderManagerData::VUShaderManagerData()
{
	for (int i = 0; i < 1024; ++i)
	{
		m_shaderLookup[i] = 0xff;
	}

	m_newProgFlags = 0;
	m_progFlags = 0xff;
	m_flagsMask = 0xff;
	m_cacheProgCount = 0;
	m_numRenderPasses = 0;

	m_clipData.m_bLoadProgData = 0;
	m_clipData.m_bReCacheShaders = 0;
}





















// UNWRITTEN: void VUShaderManagerData::Init()
// {
//   unsigned long rendStates[10];
//   int i;
//   int numStates;















































































































































// }








void VUShaderManagerData::DeclareShaders()
{

	m_shaderPrograms[VUProg_StdMain].Declare(VUStdMain_Begin, 0x0, 0);
	m_shaderPrograms[VUProg_TriListClipGen].Declare(VUTriListClipGen_Begin, 0x0, 0);
	m_shaderPrograms[VUProg_TriStripClipGen].Declare(VUTriStripClipGen_Begin, 0x0, 0);
	m_shaderPrograms[VUProg_LineListClipGen].Declare(VULineListClipGen_Begin, 0x0, 0);
	m_shaderPrograms[VUProg_TriangleScissor].Declare(VUTriangleScissor_Begin, 0x0, 0);
	m_shaderPrograms[VUProg_FullScreenHeatHaze].Declare(VUFullScreenHeatHaze_Begin, 0x0, 0);


	m_shaderPrograms[VUProg_TForm_UVE].Declare(VUTForm_UVE_Begin, 0x7, 0x40e0);
	m_shaderPrograms[VUProg_TForm_Light_UVE].Declare(VUTForm_Light_UVE_Begin, 0x27, 0x40e0);
	m_shaderPrograms[VUProg_TForm_Skin_Light_UVE].Declare(VUTForm_Skin_Light_UVE_Begin, 0x27, 0x40e0);
	m_shaderPrograms[VUProg_TForm_UVS].Declare(VUTForm_UVS_Begin, 0x23, 0x40e0);
	m_shaderPrograms[VUProg_TForm_UVS2].Declare(VUTForm_UVS2_Begin, 0x7, 0x40e0);



	m_shaderPrograms[VUProg_TForm_Shadow_Prism_Gen_2].Declare(VUTForm_Shadow_Prism_Gen_2_Begin, 0x1, 0xe0);







	m_shaderPrograms[VUProg_Particle_Billboard].Declare(VUParticle_Billboard_Begin, 0x7, 0xe0);
	m_shaderPrograms[VUProg_Particle_Velocity].Declare(VUParticle_Velocity_Begin, 0x7, 0xe0);
	m_shaderPrograms[VUProg_Particle_Normal].Declare(VUParticle_Normal_Begin, 0x7, 0xe0);


	m_shaderPrograms[VUProg_Copy_UVE0].Declare(VUCopy_UVE0_Begin, 0x4, 0);
	m_shaderPrograms[VUProg_Copy_UVE1].Declare(VUCopy_UVE1_Begin, 0x8, 0);
	m_shaderPrograms[VUProg_Copy_UVE2].Declare(VUCopy_UVE2_Begin, 0x10, 0);
	m_shaderPrograms[VUProg_Copy_UVR].Declare(VUCopy_UVR_Begin, 0x20, 0x4000);
	m_shaderPrograms[VUProg_Copy_UVR2].Declare(VUCopy_UVR2_Begin, 0x20, 0x4000);

	m_shaderPrograms[VUProg_Copy_UVProjectPoint2].Declare(VUCopy_UVProjectPoint2_Begin, 0x21, 0x4000);
	m_shaderPrograms[VUProg_Copy_UVProject].Declare(VUCopy_UVProject_Begin, 0x21, 0x4000);
	m_shaderPrograms[VUProg_Copy_UVSpot].Declare(VUCopy_UVSpot_Begin, 0x21, 0x4000);
	m_shaderPrograms[VUProg_Copy_Light_UVE0].Declare(VUCopy_Light_UVE0_Begin, 0x20, 0x4000);
	m_shaderPrograms[VUProg_Copy_Light_UVE1].Declare(VUCopy_Light_UVE1_Begin, 0x20, 0x4000);
	m_shaderPrograms[VUProg_Copy_PointLight2_UVE0].Declare(VUCopy_PointLight2_UVE0_Begin, 0x20, 0x4000);

	m_shaderPrograms[VUProg_Copy_DP3_UVE0].Declare(VUCopy_DP3_UVE0_Begin, 0x20, 0x4000);
	m_shaderPrograms[VUProg_Copy_DP3_UVE1].Declare(VUCopy_DP3_UVE1_Begin, 0x20, 0x4000);
	m_shaderPrograms[VUProg_Copy_DP3_UVE2].Declare(VUCopy_DP3_UVE2_Begin, 0x20, 0x4000);

	m_shaderPrograms[VUProg_TForm_UVProject].Declare(VUTForm_UVProject_Begin, 0x20, 0x40e0);
	m_shaderPrograms[VUProg_TForm_Skin_UVProject].Declare(VUTForm_Skin_UVProject_Begin, 0x20, 0x40e0);

}









void VUShaderManagerData::CreateShaderHandles()
{
	m_shaderLookup[0x11] = VUProg_TForm_UVE;
	m_shaderLookup[0x91] = VUProg_TForm_UVS2;
	m_shaderLookup[0x81] = VUProg_TForm_UVS;
	m_shaderLookup[0x15] = VUProg_TForm_Light_UVE;

	m_shaderLookup[0x13] = VUProg_TForm_Skin_Light_UVE;
	m_shaderLookup[0x17] = VUProg_TForm_Skin_Light_UVE;
	m_shaderLookup[0x83] = VUProg_TForm_Skin_Light_UVE;
	m_shaderLookup[0x87] = VUProg_TForm_Skin_Light_UVE;


	m_shaderLookup[0x10] = VUProg_Copy_UVE0;
	m_shaderLookup[0x20] = VUProg_Copy_UVE1;
	m_shaderLookup[0x40] = VUProg_Copy_UVE2;

	m_shaderLookup[0x100] = VUProg_Copy_UVR;

	m_shaderLookup[0x180] = VUProg_Copy_UVR2;



	m_shaderLookup[0x280] = VUProg_Copy_UVProjectPoint2;
	m_shaderLookup[0x200] = VUProg_Copy_UVProject;
	m_shaderLookup[0x300] = VUProg_Copy_UVSpot;
	m_shaderLookup[0x14] = VUProg_Copy_Light_UVE0;
	m_shaderLookup[0x24] = VUProg_Copy_Light_UVE1;
	m_shaderLookup[0x294] = VUProg_Copy_PointLight2_UVE0;
	m_shaderLookup[0x2a4] = VUProg_Copy_PointLight2_UVE0;

	m_shaderLookup[0x18] = VUProg_Copy_DP3_UVE0;
	m_shaderLookup[0x28] = VUProg_Copy_DP3_UVE1;
	m_shaderLookup[0x48] = VUProg_Copy_DP3_UVE2;

	m_shaderLookup[0x201] = VUProg_TForm_UVProject;
	m_shaderLookup[0x203] = VUProg_TForm_Skin_UVProject;


	m_clipData.m_clipPrograms[1].m_pClipProgs[1] = &m_shaderPrograms[VUProg_TriStripClipGen]; m_clipData.m_clipPrograms[1].m_pClipProgs[3] = &m_shaderPrograms[VUProg_TriangleScissor];
	m_clipData.m_clipPrograms[0].m_pClipProgs[1] = &m_shaderPrograms[VUProg_TriListClipGen]; m_clipData.m_clipPrograms[0].m_pClipProgs[3] = &m_shaderPrograms[VUProg_TriangleScissor];
	m_clipData.m_clipPrograms[3].m_pClipProgs[1] = &m_shaderPrograms[VUProg_LineListClipGen]; m_clipData.m_clipPrograms[3].m_pClipProgs[3] = VUClipperProgram::NoClipper();
}













eVUProgramName VUShaderManager::GetProgFromShaderFlags(unsigned int flags)
{
	return (eVUProgramName)s_shaderManager.m_shaderLookup[flags];
}








void VUShaderManagerData::SetMaterialShader2(const VUProgramPassBatch* pShaderProgs)
{
	m_pCurrentShader = pShaderProgs;

	if (pShaderProgs->m_numPrograms)
	{
		VUProgramBatch** ppProgList = m_pShadersToLoad;
		int numPrograms = pShaderProgs->m_numPrograms;
		const unsigned char* pProgIDs = pShaderProgs->m_progID;


		m_cacheProgCount = numPrograms;


		unsigned char firstProg = *pProgIDs;

		if (firstProg == 0xff)
		{

			m_flagsMask = 0xff;
		}

		else
		{
			*ppProgList = &m_shaderPrograms[firstProg];
			m_flagsMask = 0;
			m_progFlags = 0xff;
		}


		++pProgIDs;
		++ppProgList;


		while (--numPrograms)
		{
			*ppProgList++ = &m_shaderPrograms[*pProgIDs++];
		}
	}
	else
		m_flagsMask = 0xff;
}
















































































































































































































































































































// UNWRITTEN: /* static */ void VUShaderManager::InternalFlush()
// {

















// }



































































































































































































































// UNWRITTEN: void VUShaderManagerData::LoadPrograms()
// {
//   int i;
//   int i;
//   qwd128 shaderAddresses;
//   qwd128 clipperAddresses;
//   int i;
//   int i;


















































































































// }











void VUShaderData::SetDistortionParameters(const TVector2* pScales) // NONMATCHING: needs PS2Surface::m_desc, MathLog2 and PS2DisplayManager base in StdMoviePS2.h
{
	const _ScreenMatrixData* pViewPort = GetScreenData();
	PS2Surface* pSurface = IRenderState::s_pMaterialStates->m_materialStates[0].m_texture.fields.m_pSurface;
	int width = SurfaceWidthField(pSurface) + 1;
	int height = SurfaceHeightField(pSurface) + 1;
	int uWidth = 1 << SurfaceMathLog2(width);
	int vHeight = 1 << SurfaceMathLog2(height);
	float uScale = 0.5f * width / uWidth;
	float vScale = 0.5f * height / vHeight;




	s_pFastShaderData->m_materialStates[0].m_uvDecompression.fl32[0] = pScales->x * width;
	s_pFastShaderData->m_materialStates[0].m_uvDecompression.fl32[1] = pScales->y * -width; // QUIRK: both scales use width, negated for Y at 0x38d810.


	s_pFastShaderData->m_specialToCopy = 2;

	qwd128* pPacketData = s_pFastShaderData->m_specialData;



	float rWidth = uScale / pViewPort->rect.m_width;
	float rHeight = vScale / pViewPort->rect.m_height;

	pPacketData[0].ui32[0] = 0x6c01004a;

	pPacketData[0].fl32[1] = rWidth;
	pPacketData[0].fl32[2] = rHeight;


	pPacketData[0].fl32[3] = uScale - pViewPort->rect.m_xCentre * rWidth;
	pPacketData[1].ul128 = 0;
	pPacketData[1].fl32[0] = 0.5f / height + (vScale - pViewPort->rect.m_yCentre * rHeight);
}









































































































































































































void VUProgramBatch::PrecomputeSizeAndParse(const void* pSrcAddress) // NONMATCHING: MPG count and quadword alignment loops scheduled differently
{
	qwd128* pMicrocodePacket = (qwd128*)((unsigned int)pSrcAddress & 0x0fffffff);
	unsigned int qwordAlignedSrc;
	unsigned int mpgSizeDWords;
	unsigned int nextMPGSizeDWords;
	VUProgram* pProgram;

	unsigned int totalProgramQWords = 0;











	nextMPGSizeDWords = (pMicrocodePacket->ui32[1] >> 16) & 0xff;

	pProgram = m_pPrograms;


	if (!nextMPGSizeDWords)
	{
		nextMPGSizeDWords = 256;
		mpgSizeDWords = 255;
	}
	else
		mpgSizeDWords = nextMPGSizeDWords - 1;
	qwordAlignedSrc = (unsigned int)(pMicrocodePacket + 1);



	pProgram->m_mpgData = 0x4a000000 | (mpgSizeDWords << 16);
	pProgram->m_pad = 0;
	pProgram->m_DMATAG = 0x3000;



	pProgram->m_transferQWords = ((mpgSizeDWords + 1) & ~1) >> 1;

	totalProgramQWords += pProgram->m_transferQWords;

	++pProgram;
	++m_numPrograms;
	m_totalCacheBlocks = (mpgSizeDWords + 31) & ~31;




	m_totalCacheInstructions = mpgSizeDWords;

	while (nextMPGSizeDWords == 256)
	{









		qwordAlignedSrc += mpgSizeDWords * 8;
		mpgSizeDWords = ((unsigned int*)qwordAlignedSrc)[1];



		unsigned int mask = mpgSizeDWords & 0xff00ffff;
		if ((mask & 0xff000000) != 0x4a000000 || !(mask & 0xffffff))
			break;
		nextMPGSizeDWords = (mpgSizeDWords >> 16) & 0xff;



		if (!nextMPGSizeDWords)
		{
			nextMPGSizeDWords = 256;
			mpgSizeDWords = 256;
		}
		else
			mpgSizeDWords = nextMPGSizeDWords;

		qwordAlignedSrc += 8;















		pProgram->m_mpgData = 0x4a000000 | (mpgSizeDWords << 16);
		pProgram->m_pad = 0;
		pProgram->m_DMATAG = 0x3000;



		pProgram->m_transferQWords = ((mpgSizeDWords + 1) & ~1) >> 1;

		totalProgramQWords += pProgram->m_transferQWords;

		++pProgram;
		++m_numPrograms;
		m_totalCacheBlocks += (unsigned short)((mpgSizeDWords + 31) & ~31);

		m_totalCacheInstructions += (unsigned short)mpgSizeDWords;

	}





	qwd128* pVUBinary = new qwd128[totalProgramQWords];

	m_pProgramMemory = pVUBinary;

	pProgram = m_pPrograms;







	nextMPGSizeDWords = (pMicrocodePacket->ui32[1] >> 16) & 0xff;

	if (!nextMPGSizeDWords)


		nextMPGSizeDWords = 256;



	mpgSizeDWords = (pProgram->m_mpgData >> 16) & 0xff;






	++pMicrocodePacket;


	pProgram->m_sourceAddress = (unsigned int)pVUBinary;
	++pProgram;


	MemCpy(pVUBinary, pMicrocodePacket, mpgSizeDWords * 8);





	{
		unsigned int* pDest = (unsigned int*)pVUBinary + mpgSizeDWords * 2;

		while ((unsigned int)pDest & 15)
			*pDest++ = 0;
		pVUBinary = (qwd128*)pDest;
	}

	while (nextMPGSizeDWords == 256)
	{









		pMicrocodePacket = (qwd128*)((unsigned int)pMicrocodePacket + mpgSizeDWords * 8);
		mpgSizeDWords = pMicrocodePacket->ui32[1];



		unsigned int mask = mpgSizeDWords & 0xff00ffff;
		if ((mask & 0xff000000) != 0x4a000000 || !(mask & 0xffffff))
			break;
		nextMPGSizeDWords = (mpgSizeDWords >> 16) & 0xff;
		if (!nextMPGSizeDWords)


			nextMPGSizeDWords = 256;



		mpgSizeDWords = (pProgram->m_mpgData >> 16) & 0xff;




		pMicrocodePacket = (qwd128*)((unsigned int)pMicrocodePacket + 8);








		pProgram->m_sourceAddress = (unsigned int)pVUBinary;
		++pProgram;


		MemCpy(pVUBinary, pMicrocodePacket, mpgSizeDWords * 8);





		unsigned int* pDest = (unsigned int*)pVUBinary + mpgSizeDWords * 2;


		while ((unsigned int)pDest & 15)
			*pDest++ = 0;
		pVUBinary = (qwd128*)pDest;
	}
}
