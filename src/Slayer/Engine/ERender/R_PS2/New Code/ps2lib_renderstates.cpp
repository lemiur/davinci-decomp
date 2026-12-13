// flags: -sdatathreshold 4
// LoadGlobalStates addresses the 8-byte VIF constant with HI16 and LO16.
#include "ps2_dmahelper.h"
#include "ps2lib_renderstates.h"

namespace IRenderState
{
	TGlobalSettingStates s_globalStates;
	TGlobalSettingStates* s_pGlobalStates = &s_globalStates;
	MaterialSettingStates s_materialStates;
	MaterialSettingStates* s_pMaterialStates = &s_materialStates;
}

enum
{
	GS_FRAME_1 = 0x4c, GS_ZBUF_1 = 0x4e, GS_SCISSOR_1 = 0x40,
	GS_XYOFFSET_1 = 0x18, GS_TEXA = 0x3b, GS_TEX1_1 = 0x14,
	GS_TEX0_1 = 0x06, GS_MIPTBP1_1 = 0x34
};

#include "StdCollide.h"
#include "stdMemory.h"
#include "ps2lib_vuenvironment.h"
#include "StdColor.h"

static qwd128 s_vu0Registers[32];













void TGlobalSettingStates::Init()
{
	m_pQueued = 0;
	m_ppQueued = &m_pQueued;


	m_stateCache[0].Init(GS_FRAME_1, true);
	m_stateCache[1].Init(GS_ZBUF_1, true);
	m_stateCache[2].Init(GS_SCISSOR_1);
	m_stateCache[3].Init(GS_XYOFFSET_1);
	m_stateCache[4].Init(GS_TEXA);
}





























void MaterialSettingStates::Init()
{
	m_materialStates[0].m_theState[0].reg.m_regID = GS_FRAME_1;
	m_materialStates[0].m_theState[1].reg.m_regID = GS_ZBUF_1;
	m_materialStates[0].m_theState[2].reg.m_regID = GS_TEX1_1;
	m_materialStates[0].m_theState[3].reg.m_regID = GS_TEX0_1;
	m_materialStates[0].m_theState[4].reg.m_regID = GS_MIPTBP1_1;

	m_ambientData = 0;
	m_bLoadAmbientColor = 1;
	m_numRenderPasses = 0;
	m_specialToCopy = 0;

	for (int i = 0; i < 4; ++i)
	{
		m_materialStates[i].m_texture.m_data = 0;
	}
}




















void TGlobalSettingStates::LoadGlobalStates()
{

	RenderState* pQueued = m_pQueued;

	TDMAHelper::Vif1Stream()->OpenPacket(7);
	TDMAHelper::Vif1Stream()->Word(VIFSTALL_WAIT_FOR_PROG_GS);
	TDMAHelper::Vif1Stream()->BeginGif(VIFSTALL_NONE);
	while (pQueued)
	{
		RenderState* pNext = pQueued->m_pNextQueued;

		TDMAHelper::Vif1Stream()->Quad(pQueued->m_theState.m_theGSData);


		pQueued->m_pNextQueued = 0;
		pQueued->m_bInQueue = false;


		pQueued = pNext;
	}

	TDMAHelper::Vif1Stream()->EndGif(VIFUPLOAD_TO_GS, GIFPACKET_CLOSE);
	TDMAHelper::Vif1Stream()->ClosePacket();


























































	m_pQueued = 0;
	m_ppQueued = &m_pQueued;
}























































































































































// UNWRITTEN: void MaterialSettingStates::LoadMaterialStates(bool bPartialLoad)
// {
//   qwd128* pDMAData;
//   qwd128* pCntDMAHeader;
//   int totalQWords;
//   unsigned long* pRSDMAData;
//   MaterialPassStates* pMatRenderPass;
//   int numRenderPasses;
//   int renderPassCnt;
//   MaterialPassStates* pCombinerMatPass;
//   GSRegState* pGSStates;
//   int rsCount;
//   int vuRSAddress;
//   int passCount;
//   MaterialPassStates* pMatRenderPass;
//   _TDMA64Bit* pDMA64;
//   int dataCount;
//   qwd128* pSpecialData;
//   fta510* pDestData;
//   fta510* pSrcData;






























































































































































// }










// UNWRITTEN: void MaterialSettingStates::LoadMaterialStatesDirect()
// {
//   MaterialPassStates* pMatRenderPass;
//   unsigned long* pSrcData;
//   GSRegState* pGSStates;
//   int numTexQuads;
//   int numQuads;
//   unsigned long gifHeader;
//   qwd128* pDestData;

















































// }











void IRenderState::PrepareForRendering(bool bUseFastCache) // NONMATCHING: queue relocation, CW substitutes sqc2 for the VU0 register saves
{
	if (bUseFastCache)
	{

		g_pSPRMem->m_id = 1;

		s_pMaterialStates = (MaterialSettingStates*)&g_pSPRMem->m_data;
	}


	s_pMaterialStates->Init();


	MemCpy(&s_pMaterialStates->m_cachedData, &s_globalStates, sizeof(s_globalStates));

	s_pGlobalStates = &s_pMaterialStates->m_cachedData;
	s_pGlobalStates->RelocateQueue(&s_globalStates);

	
	if (!bUseFastCache)
		asm {
			la v1, s_vu0Registers
			qmfc2 t0, vf1
			qmfc2 t1, vf2
			qmfc2 t2, vf3
			qmfc2 t3, vf4
			qmfc2 t4, vf5
			sq t0, 0(v1)
			sq t1, 16(v1)
			sq t2, 32(v1)
			sq t3, 48(v1)
			sq t4, 64(v1)

			qmfc2 t0, vf6
			qmfc2 t1, vf7
			qmfc2 t2, vf8
			qmfc2 t3, vf9
			qmfc2 t4, vf10
			sq t0, 80(v1)
			sq t1, 96(v1)
			sq t2, 112(v1)
			sq t3, 128(v1)
			sq t4, 144(v1)

			qmfc2 t0, vf11
			qmfc2 t1, vf12
			qmfc2 t2, vf13
			qmfc2 t3, vf14
			qmfc2 t4, vf15
			sq t0, 160(v1)
			sq t1, 176(v1)
			sq t2, 192(v1)
			sq t3, 208(v1)
			sq t4, 224(v1)

			qmfc2 t0, vf16
			qmfc2 t1, vf17
			qmfc2 t2, vf18
			qmfc2 t3, vf19
			qmfc2 t4, vf20
			sq t0, 240(v1)
			sq t1, 256(v1)
			sq t2, 272(v1)
			sq t3, 288(v1)
			sq t4, 304(v1)

			qmfc2 t0, vf21
			qmfc2 t1, vf22
			qmfc2 t2, vf23
			qmfc2 t3, vf24
			qmfc2 t4, vf25
			sq t0, 320(v1)
			sq t1, 336(v1)
			sq t2, 352(v1)
			sq t3, 368(v1)
			sq t4, 384(v1)

			qmfc2 t0, vf26
			qmfc2 t1, vf27
			qmfc2 t2, vf28
			qmfc2 t3, vf29
			qmfc2 t4, vf30
			qmfc2 t5, vf31
			sq t0, 400(v1)
			sq t1, 416(v1)
			sq t2, 432(v1)
			sq t3, 448(v1)
			sq t4, 464(v1)
			sq t5, 480(v1)
		}



	VUShaderData::s_pFastShaderData = s_pMaterialStates;


	VUShaderData::s_pFastShaderData->m_materialStates[0].m_uvDecompression.ui32[2] = TColor(127, 127, 127, 127).data | 0x7f;
}








void IRenderState::ExitRendering(bool bUseFastCache) // NONMATCHING: queue traversal reuses the first link load
{

	MemCpy(&s_globalStates, &s_pMaterialStates->m_cachedData, sizeof(s_globalStates));

	s_pGlobalStates = &s_globalStates;
	s_pGlobalStates->RelocateQueue(&s_pMaterialStates->m_cachedData);


	s_pMaterialStates = &s_materialStates;

	
	if (!bUseFastCache)
		asm {
			la v1, s_vu0Registers
			lq t0, 0(v1)
			lq t1, 16(v1)
			lq t2, 32(v1)
			lq t3, 48(v1)
			lq t4, 64(v1)
			qmtc2 t0, vf1
			qmtc2 t1, vf2
			qmtc2 t2, vf3
			qmtc2 t3, vf4
			qmtc2 t4, vf5

			lq t0, 80(v1)
			lq t1, 96(v1)
			lq t2, 112(v1)
			lq t3, 128(v1)
			lq t4, 144(v1)
			qmtc2 t0, vf6
			qmtc2 t1, vf7
			qmtc2 t2, vf8
			qmtc2 t3, vf9
			qmtc2 t4, vf10

			lq t0, 160(v1)
			lq t1, 176(v1)
			lq t2, 192(v1)
			lq t3, 208(v1)
			lq t4, 224(v1)
			qmtc2 t0, vf11
			qmtc2 t1, vf12
			qmtc2 t2, vf13
			qmtc2 t3, vf14
			qmtc2 t4, vf15

			lq t0, 240(v1)
			lq t1, 256(v1)
			lq t2, 272(v1)
			lq t3, 288(v1)
			lq t4, 304(v1)
			qmtc2 t0, vf16
			qmtc2 t1, vf17
			qmtc2 t2, vf18
			qmtc2 t3, vf19
			qmtc2 t4, vf20

			lq t0, 320(v1)
			lq t1, 336(v1)
			lq t2, 352(v1)
			lq t3, 368(v1)
			lq t4, 384(v1)
			qmtc2 t0, vf21
			qmtc2 t1, vf22
			qmtc2 t2, vf23
			qmtc2 t3, vf24
			qmtc2 t4, vf25

			lq t0, 400(v1)
			lq t1, 416(v1)
			lq t2, 432(v1)
			lq t3, 448(v1)
			lq t4, 464(v1)
			lq t5, 480(v1)
			qmtc2 t0, vf26
			qmtc2 t1, vf27
			qmtc2 t2, vf28
			qmtc2 t3, vf29
			qmtc2 t4, vf30
			qmtc2 t5, vf31
		}


}
