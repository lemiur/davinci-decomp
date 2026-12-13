// flags: -inline noauto
// CopyTintPass and InsertProjectorPass both call SetBlendMode out of line.
#include "ps2_matdescriptor.h"
#include "ps2_dmamanager.h"
#include "StdGlobalMaterial.hpp"

static int s_MaterialDescCurCount;

class TMDescLookup
{
public:
	unsigned short m_numPasses;
	unsigned short m_QWordOffset;
};

static unsigned int sDepthTestMode[] = { 2, 3, 1, 0 };
static int s_renderQwordCurCount;
static TMDescLookup* s_pMDescLookup;
static TMDescLookup* s_pMDescDataLookup;
static unsigned int s_MDescLookupCnt;
static unsigned int s_MDescDataLookupCnt;

qwd128* TPlatformMaterialDescriptorTable::s_dmaRenderDataPool;
char* TPlatformMaterialDescriptorTable::s_PS2MaterialDescPool;
char* TPlatformMaterialDescriptorTable::s_pCurrentDescriptor;
TMaterialDescriptorData* TPlatformMaterialDescriptorTable::s_projector2Pass[2][4];

qwd128 TMaterialDescriptorData::s_tmpShaderStates;
unsigned int TMaterialDescriptorData::s_projectorUVFlags;

enum { StatesPerPass = 5, DmaRef = 0x3000, Stcycl = 0x01000000, UnpackV2Masked = 0x74000000 };

static inline unsigned long PackAlpha(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int fix)
{
	return a | (b << 2) | (c << 4) | (d << 6) | ((unsigned long)fix << 32);
}
#include "ps2_renderMaterial.h"
#include "ps2lib_vuenvironment.h"
static inline TPlatformMaterialDescriptor* AllocateDescriptor(int passCount)
{
	++s_MaterialDescCurCount;
	TPlatformMaterialDescriptor* descriptor = (TPlatformMaterialDescriptor*)(((unsigned int)TPlatformMaterialDescriptorTable::s_pCurrentDescriptor + 15) & ~15);
	TPlatformMaterialDescriptorTable::s_pCurrentDescriptor = (char*)(descriptor + 1);
	TMaterialDescriptorData* data = (TMaterialDescriptorData*)(((unsigned int)TPlatformMaterialDescriptorTable::s_pCurrentDescriptor + 15) & ~15);
	TPlatformMaterialDescriptorTable::s_pCurrentDescriptor = (char*)(data + 1);
	TDynamicRenderStates* states = (TDynamicRenderStates*)TPlatformMaterialDescriptorTable::s_pCurrentDescriptor;
	MemSet(states, 0, passCount * 8);
	TPlatformMaterialDescriptorTable::s_pCurrentDescriptor += passCount * 8;
	data->m_dyStates = states;
	for (int skin = 0; skin < 2; ++skin)
		for (int pass = 0; pass < 4; ++pass)
			descriptor->m_pDescData[skin][pass] = data;
	return descriptor;
}





char* TPlatformMaterialDescriptorTable::s_MaterialDescPoolBase;

int g_dbgDesc_minCount = -1;
int g_dbgDesc_maxCount = 53;
int g_dbgDesc_descCnt;

#include "ps2_debug.h"

template<class T>
static inline void AllocateBuckets(T**& buckets, unsigned int count)
{
	buckets = new T*[count];
	MemSet(buckets, 0, count * sizeof(T*));
}






TPlatformMaterialDescriptorTable::TPlatformMaterialDescriptorTable() // NONMATCHING: needs THash constructor and table initialization in StdHash.h
{
	InitPools();

	m_MaterialDescList.divisor = m_MaterialDescList.nCount = 0;
	m_MaterialDescList.ppNode = 0;
	m_MaterialDescList.Clear();
	m_MaterialDescList.divisor = 53;
	AllocateBuckets(m_MaterialDescList.ppNode, m_MaterialDescList.divisor);
	m_MaterialDescList.nCount = 0;
	TPlatformMaterialDescriptor* descriptor = AllocateDescriptor(1);
	TMaterialDescriptorData* des = (TMaterialDescriptorData*)(descriptor + 1);
	unsigned long* renderData = AllocDMAMem(1, des->m_renderStateRefTag);

	des->m_NumPass = 2; // QUIRK: the projector template allocates one pass and records two.

	des->m_dyStates[0].m_colorMask = 0x7f000000;
	des->m_dyStates[0].m_pixelCombiner = 0;
	des->m_dyStates[0].m_colorBlend = 0;
	des->m_dyStates[0].m_texLayerIncrement = 2;

	des->m_dyStates[0].m_texAlphaMask = 0;
	des->m_dyStates[0].m_paletteIndex = 0;
	des->m_dyStates[0].m_depthWriteMask = 1;

	renderData[0] = (1UL << 60) | 0x8009;
	renderData[1] = 0x1000d | ((unsigned long)sDepthTestMode[0] << 17);
	renderData[2] = des->SetBlendMode(3);
	renderData[3] = 0;
	renderData[4] = 0;


	struct
	{
		int numPasses;
		eProjDescSwitch projectorType;
	} tmpProjData[4] =
	{
		{ 2, PROJDESC_NONE },
		{ 4, PROJDESC_PROJECTOR },
		{ 4, PROJDESC_SPOTLIGHT },
		{ 4, PROJDESC_SPOTLIGHT }
	};




	for (int i = 0; i < 4; ++i)
	{
		for (int skin = 0; skin < 2; ++skin)
		{


			TMaterialDescriptorData* data = AllocatePassData(tmpProjData[i].numPasses);
			data->CreateLightProjectorTwoPass(des, 0, tmpProjData[i].projectorType, skin != 0, false);
			s_projector2Pass[skin][i] = data;

			MatchDMAMem(data->m_NumPass, data->m_renderStateRefTag);
			MatchPassData(data);
		}
	}
}
static inline bool MatchDescriptor(const TMaterialDescriptor& a, const TMaterialDescriptor& b)
{
	if (a.m_type != b.m_type || a.m_nPass != b.m_nPass)
		return false;
	for (unsigned int i = 0; i < a.m_nPass; ++i)
	{
		const TMaterialDescriptor::TPassDesc& x = a.m_dPass[i];
		const TMaterialDescriptor::TPassDesc& y = b.m_dPass[i];
		if (x.m_flags != y.m_flags || x.m_colorMask != y.m_colorMask || x.m_zBufferTest != y.m_zBufferTest ||
			x.m_blendMode != y.m_blendMode || x.m_UVMode != y.m_UVMode || x.m_alphaCutOff != y.m_alphaCutOff)
			return false;
	}
	return true;
}




void* TPlatformMaterialDescriptorTable::GetDescriptor(TMaterialDescriptor* matDesc) // NONMATCHING: needs bucket iterator and postfix increment in StdHash.h and PS2 debug trap
{
	if (!matDesc)
		return 0;





	if (matDesc->m_type < g_dbgDesc_minCount || matDesc->m_type >= g_dbgDesc_maxCount)
	{




		PS2DebugBreak();
	}


	unsigned int tblIndex = matDesc->m_type + 1;





	THash<TPlatformMaterialDescriptor*>::iterator node = m_MaterialDescList.end();
	unsigned int bucket = tblIndex % m_MaterialDescList.divisor;
	node = THash<TPlatformMaterialDescriptor*>::iterator(&m_MaterialDescList, m_MaterialDescList.ppNode[bucket], bucket);


	while (node.pNode)
	{
		TPlatformMaterialDescriptor* descriptor = node.second();

		if (!descriptor)
		{

			PS2DebugBreak();
		}






		if (descriptor->m_materialDescriptor == matDesc)
		{
			return descriptor;
		}

		if (MatchDescriptor(*descriptor->m_materialDescriptor, *matDesc))
		{
			return descriptor;
		}

		++node;
	}


	++g_dbgDesc_descCnt;


	TPlatformMaterialDescriptor* newDesc = Create(matDesc, false);






	m_MaterialDescList.Insert(tblIndex, newDesc);





	newDesc->m_materialDescriptor = matDesc;





	return newDesc;
}







inline void TPlatformMaterialDescriptorTable::InitPools()
{
	s_renderQwordCurCount = 0;
	s_MaterialDescCurCount = 0;
	s_MaterialDescPoolBase = new char[22 * 1024];
	s_dmaRenderDataPool = new qwd128[768];
	s_PS2MaterialDescPool = (char*)(((unsigned int)s_MaterialDescPoolBase + 15) & ~15);
	s_pCurrentDescriptor = s_PS2MaterialDescPool;
	s_pMDescLookup = new TMDescLookup[960];
	s_pMDescDataLookup = new TMDescLookup[960];
}

inline TMaterialDescriptorData* TPlatformMaterialDescriptorTable::AllocatePassData(int numPasses)
{
	TMaterialDescriptorData* data = (TMaterialDescriptorData*)(((unsigned int)s_pCurrentDescriptor + 15) & ~15);
	s_pCurrentDescriptor = (char*)(data + 1);
	TDynamicRenderStates* states = (TDynamicRenderStates*)s_pCurrentDescriptor;
	MemSet(states, 0, numPasses * sizeof(TDynamicRenderStates));
	s_pCurrentDescriptor += numPasses * sizeof(TDynamicRenderStates);
	data->m_dyStates = states;
	return data;
}

static inline unsigned long PackTest(const TMaterialDescriptor::TPassDesc& pass, unsigned int depthMode)
{
	unsigned int date = 0, datm = 0;
	if (pass.m_flags & 0xc00)
	{
		date = 1;
		if (pass.m_flags & 0x800)
			datm = 1;
	}
	return ((pass.m_flags & 4) ? 1 : 0) | 0xc | ((unsigned long)pass.m_alphaCutOff << 4) |
		((unsigned long)date << 14) | ((unsigned long)datm << 15) | 0x10000 | ((unsigned long)sDepthTestMode[depthMode] << 17);
}

static inline unsigned long PackBloomTest(const TMaterialDescriptor::TPassDesc& pass, unsigned int depthMode)
{
	return ((pass.m_flags & 4) ? 1 : 0) | 0x1000c | ((unsigned long)pass.m_alphaCutOff << 4) | ((unsigned long)sDepthTestMode[depthMode] << 17);
}

static inline unsigned long PackClamp(unsigned int flags)
{
	unsigned long clamp = (flags & 2) != 0;
	return clamp | (clamp << 2);
}
















unsigned long* TPlatformMaterialDescriptorTable::AllocDMAMem(unsigned int numPasses, qwd128& renderStateRefTag)
{
	int numRendStates = numPasses * StatesPerPass;





	int numQword = ((numRendStates * 2 + 4) & ~3) >> 2;





	unsigned int* pData = (unsigned int*)&s_dmaRenderDataPool[s_renderQwordCurCount];

	s_renderQwordCurCount += numQword;

	DmaRefClass* tag = (DmaRefClass*)&renderStateRefTag;
	tag->qwc = numQword;
	tag->cmd = DmaRef;
	tag->addr = (unsigned int)pData;
	tag->vifInst0 = Stcycl | 0x50a;
	tag->vifInst1 = UnpackV2Masked | (numRendStates << 16) | 0x13;


	s_dmaRenderDataPool[s_renderQwordCurCount - 1].ul128 = 0;



	unsigned long* pRendStates = (unsigned long*)pData;

	pData[numRendStates * 2] = Stcycl | 0x101;

	return pRendStates;
}


void TPlatformMaterialDescriptorTable::MatchDMAMem(int numPasses, qwd128& tag)
{
	TMDescLookup* pWankShaft = s_pMDescLookup;
	unsigned int cnt = s_MDescLookupCnt;


	while (cnt--)
	{
		if (pWankShaft->m_numPasses == numPasses)
		{

			unsigned int numDWords = tag.ui16[0] * 2;
			unsigned long* pNewData = (unsigned long*)tag.ui32[1];
			unsigned long* pOldData = (unsigned long*)&s_dmaRenderDataPool[pWankShaft->m_QWordOffset];
			bool bMatched = true;

			while (numDWords--)
			{
				unsigned long data1 = *pNewData++;
				unsigned long data2 = *pOldData++;

				if (data1 != data2)
				{
					bMatched = false;
					break;
				}
			}


			if (bMatched)
			{

				tag.ui32[1] = (unsigned int)&s_dmaRenderDataPool[pWankShaft->m_QWordOffset];

				s_renderQwordCurCount -= tag.ui16[0];

				return;
			}
		}

		++pWankShaft;
	}




	s_pMDescLookup[s_MDescLookupCnt].m_numPasses = numPasses;
	s_pMDescLookup[s_MDescLookupCnt].m_QWordOffset = s_renderQwordCurCount - tag.ui16[0];

	++s_MDescLookupCnt;
}


void TPlatformMaterialDescriptorTable::MatchPassData(TMaterialDescriptorData* pData)
{
	TMDescLookup* pWankShaft = s_pMDescDataLookup;
	unsigned int cnt = s_MDescDataLookupCnt;
	int passCnt = pData->m_NumPass;


	while (cnt--)
	{
		if (pWankShaft->m_numPasses == passCnt)
		{

			unsigned int numWords = passCnt * 2;
			unsigned int* pNewData = (unsigned int*)pData->m_dyStates;
			unsigned int* pOldData = (unsigned int*)s_PS2MaterialDescPool + pWankShaft->m_QWordOffset;
			bool bMatched = true;

			while (numWords--)
			{
				unsigned int data1 = *pNewData++;
				unsigned int data2 = *pOldData++;

				if (data1 != data2)
				{
					bMatched = false;
					break;
				}
			}


			if (bMatched)
			{

				pData->m_dyStates = (TDynamicRenderStates*)((unsigned int*)s_PS2MaterialDescPool + pWankShaft->m_QWordOffset);

				s_pCurrentDescriptor -= passCnt * 8;

				return;
			}
		}

		++pWankShaft;
	}




	s_pMDescDataLookup[s_MDescDataLookupCnt].m_numPasses = passCnt;
	s_pMDescDataLookup[s_MDescDataLookupCnt].m_QWordOffset = (unsigned int*)pData->m_dyStates - (unsigned int*)s_PS2MaterialDescPool;

	++s_MDescDataLookupCnt;
}

inline void TMaterialDescriptorData::SetBloom(int pass)
{
	TDynamicRenderStates* states = &m_dyStates[pass];
	unsigned long* renderData = (unsigned long*)m_renderStateRefTag.ui32[1] + (pass) * StatesPerPass;
	states->m_colorMask = (states->m_colorMask & 0xffffff) | 0x7f000000;
	renderData[4] = 1;
}



























unsigned long TMaterialDescriptorData::SetBlendMode(unsigned int mode)
{
	unsigned long data;
	switch (mode)
	{
	default:
	case 0:
		data = PackAlpha(0, 1, 0, 1, 127);
		break;

	case 1:
		data = PackAlpha(2, 2, 2, 0, 0); break;
	case 2:
		data = PackAlpha(0, 2, 0, 1, 127);
		break;
	case 3:
		data = PackAlpha(0, 2, 1, 1, 127);
		break;
	case 4:
		data = PackAlpha(2, 0, 0, 1, 127);
		break;
	case 5:
	case 8:
		data = PackAlpha(1, 2, 0, 2, 127);
		break;
	case 6:
		data = PackAlpha(2, 0, 0, 0, 127);
		break;
	case 7:
		data = PackAlpha(0, 1, 1, 1, 127);
	}

	return data;

}
























TPlatformMaterialDescriptor* TPlatformMaterialDescriptorTable::CreateShadowDescriptor(TMaterialDescriptor* matDesc) // NONMATCHING: shadow TEST register packing and allocation scheduling
{




	TPlatformMaterialDescriptor* descriptor = AllocateDescriptor(matDesc->m_nPass);
	TMaterialDescriptorData* des = (TMaterialDescriptorData*)(descriptor + 1);

	des->m_NumPass = matDesc->m_nPass;

	unsigned long* renderData = AllocDMAMem(des->m_NumPass, des->m_renderStateRefTag);



	descriptor->m_categoryRemap = -1;
	descriptor->m_dataToLoadFlags = 8;


	des->m_passProgramBatch.m_numPrograms = 1; des->m_passProgramBatch.m_progID[0] = 7;





	for (unsigned int i = 0; i < des->m_NumPass; ++i)
	{
		des->m_dyStates[i].m_colorMask = matDesc->m_dPass[i].m_colorMask;
		des->m_dyStates[i].m_colorBlend = 1;
		des->m_dyStates[i].m_pixelCombiner = 0;
		des->m_dyStates[i].m_depthWriteMask = (matDesc->m_dPass[i].m_flags & 1) != 0;


		unsigned int zbufferTestMode = matDesc->m_dPass[i].m_zBufferTest;

		renderData[0] = (1UL << 60) | 0x8009;

		if (matDesc->m_dPass[i].m_flags & 4)
		{



			renderData[1] = 0x1c002 | ((unsigned long)sDepthTestMode[zbufferTestMode] << 17);
		}
		else
		{
			renderData[1] = ((unsigned long)((matDesc->m_dPass[i].m_flags & 4) ? 1 : 0) | 0xc | ((unsigned long)matDesc->m_dPass[i].m_alphaCutOff << 4) | 0x10000) | ((unsigned long)sDepthTestMode[zbufferTestMode] << 17);
		}


		renderData[2] = PackAlpha(0, 2, 2, 1, 128);


		renderData[3] = ((matDesc->m_dPass[i].m_flags & 2) != 0) | ((unsigned long)((matDesc->m_dPass[i].m_flags & 2) != 0) << 2);




		renderData[4] = 0;






		renderData += StatesPerPass;

	}


	MatchDMAMem(des->m_NumPass, des->m_renderStateRefTag);
	MatchPassData(des);

	return descriptor;
}


TPlatformMaterialDescriptor* TPlatformMaterialDescriptorTable::Create(TMaterialDescriptor* matDesc, bool bForceBloom) // NONMATCHING: pass allocation and render-state packing differ
{
	unsigned int i;



	TPlatformMaterialDescriptor* descriptor = AllocateDescriptor(matDesc->m_nPass);
	TMaterialDescriptorData* des = (TMaterialDescriptorData*)(descriptor + 1);


	des->m_NumPass = matDesc->m_nPass;

	unsigned long* renderData = AllocDMAMem(des->m_NumPass, des->m_renderStateRefTag);
	VUProgramPassBatch* pProgBatch = &des->m_passProgramBatch;
	pProgBatch->m_numPrograms = 0;


	unsigned int uvGenSource;
	qwd128 tmpShaderStates;
	tmpShaderStates.ul128 = 0;
	uvGenSource = 4;

	tmpShaderStates.ui32[0] = 1;


	for (i = 0; i < des->m_NumPass; ++i)
	{




		des->m_dyStates[i].m_colorMask = matDesc->m_dPass[i].m_colorMask;





		unsigned int alphaScalarType = matDesc->m_dPass[i].m_blendMode == 3;


		if (matDesc->m_type == 11 && i == 0)
			des->m_dyStates[i].m_pixelCombiner = alphaScalarType | 2;
		else if (matDesc->m_dPass[i].m_blendMode == 8)
			des->m_dyStates[i].m_pixelCombiner = alphaScalarType | 4;
		else
			des->m_dyStates[i].m_pixelCombiner = alphaScalarType;


		if (matDesc->m_dPass[i].m_flags & 0x40)
			des->m_dyStates[i].m_colorBlend = 1;
		else
			des->m_dyStates[i].m_colorBlend = 0;


		if (matDesc->m_dPass[i].m_flags & 0x80)
			des->m_dyStates[i].m_texLayerIncrement = 0;
		else
			des->m_dyStates[i].m_texLayerIncrement = 1;


		if (matDesc->m_dPass[i].m_flags & 0x20)
			des->m_dyStates[i].m_texAlphaMask = 1;
		else
			des->m_dyStates[i].m_texAlphaMask = 0;


		if (matDesc->m_dPass[i].m_flags & 0x200)
			des->m_dyStates[i].m_paletteIndex = 1;
		else
			des->m_dyStates[i].m_paletteIndex = 0;


		if (!i)
			des->m_dyStates[i].m_depthWriteMask = (matDesc->m_dPass[i].m_flags & 1) != 0;
		else
			des->m_dyStates[i].m_depthWriteMask = 1;


		unsigned int zbufferTestMode = matDesc->m_dPass[i].m_zBufferTest;

		renderData[0] = (1UL << 60) | 0x8009;
		renderData[1] = PackTest(matDesc->m_dPass[i], zbufferTestMode);
		renderData[2] = des->SetBlendMode(matDesc->m_dPass[i].m_blendMode);
		renderData[3] = PackClamp(matDesc->m_dPass[i].m_flags);
		if (matDesc->m_dPass[i].m_flags & 0x1000 || (bForceBloom && i == des->m_NumPass - 1))
			renderData[4] = 1;
		else
			renderData[4] = 0;

		renderData += StatesPerPass;





		if (matDesc->m_dPass[i].m_flags & 0x100)
			tmpShaderStates.ui32[i] |= 8;


		switch (matDesc->m_dPass[i].m_UVMode)
		{
		case 8:
			tmpShaderStates.ui32[i] |= 0x10;
			uvGenSource = 4 + des->m_dyStates[i].m_texLayerIncrement;
			break;
		case 9:
			tmpShaderStates.ui32[i] |= 0x20;
			uvGenSource = 5 + des->m_dyStates[i].m_texLayerIncrement;
			break;
		case 10:
		case 11:
			tmpShaderStates.ui32[i] |= 0x40;
			uvGenSource = 6 + des->m_dyStates[i].m_texLayerIncrement;
			break;
		case 0:
		case 1:
			tmpShaderStates.ui32[i] |= 1 << uvGenSource;
			uvGenSource += des->m_dyStates[i].m_texLayerIncrement;
			break;
		case 2:
			tmpShaderStates.ui32[i] |= 0x200;
			break;
		case 5:
			tmpShaderStates.ui32[i] |= 0x90;
			uvGenSource = 4 + des->m_dyStates[i].m_texLayerIncrement;
			break;
		case 3:
		case 6:
			tmpShaderStates.ui32[i] |= 0x80;
			break;
		case 4:
			tmpShaderStates.ui32[i] |= 0x100;
			break;
		case 7:
			tmpShaderStates.ui32[i] |= 0x180;
			break;
		}


		eVUProgramName theProg = g_shaderState.GetProgFromShaderFlags(tmpShaderStates.ui32[i]);

		if (theProg == 2)
		{

			switch (matDesc->m_type)
			{
			case 20:
			case 46:




				pProgBatch->m_progID[pProgBatch->m_numPrograms++] = theProg;

				break;
			default:


				if (des->m_NumPass > 1)

					pProgBatch->m_progID[pProgBatch->m_numPrograms++] = 0xff;
				break;
			}


		}
		else
		{
			pProgBatch->m_progID[pProgBatch->m_numPrograms++] = theProg;
		}
	}

	MatchDMAMem(des->m_NumPass, des->m_renderStateRefTag);
	MatchPassData(des);






	descriptor->m_dataToLoadFlags = 0;
	descriptor->m_categoryRemap = -1;
	des->SetMaterial = TPlatformRenderMaterial::Set;

	switch (matDesc->m_type)
	{
	case 3:
	case 16:
	case 29:
	case 42:




		descriptor->m_dataToLoadFlags = 1;
		break;
	case 12:
	case 17:
	case 38:
	case 43:




		descriptor->m_dataToLoadFlags = 2;
		break;
	case 19:
	case 45:


		descriptor->m_categoryRemap = 10;
		descriptor->m_dataToLoadFlags = 4;

		des->SetMaterial = TPlatformRenderMaterial::SetMaterialDistortion;
		break;

	case 18:
	case 44:


		descriptor->m_categoryRemap = 10;

		des->SetMaterial = TPlatformRenderMaterial::SetMaterialDistortion;
		break;
	case 20:
	case 46:




		descriptor->m_categoryRemap = 12;
		break;
	}

	switch (matDesc->m_type)
	{
	case 1:
	case 14:
	case 21:
	case 22:
	case 2:
	case 15:
	case 16:
	case 17:
	case 26:
	case 39:
	case 27:
	case 40:
	case 47:
	case 48:
	case 28:
	case 41:
	case 29:
	case 42:
	case 38:
	case 43:
	case 37:
	case 30:
	case 31:












		descriptor->m_opaqueCategoryRemap = 8;
		break;
	default:
		descriptor->m_opaqueCategoryRemap = -1;
		break;
	}




	if (matDesc->m_type < 26 && matDesc->m_type != -1)
	{






		switch (matDesc->m_type)
		{
		case 18:
		case 19:
		case 20:
		case 23:
		case 24:
		case 25:
		case 44:
		case 45:
		case 46:
		case 49:
		case 50:
		case 51:
			break;
		default:
		{


			int numProjPasses = matDesc->m_nPass + 2;

			if (numProjPasses > 4) numProjPasses = 4;

			TMaterialDescriptorData* proj;
			if (!(matDesc->m_dPass[0].m_flags & 8))
			{

				proj = AllocatePassData(numProjPasses);
				proj->CreateLightProjector(des, matDesc->m_type, PROJDESC_PROJECTOR, false);
				descriptor->m_pDescData[0][1] = proj;

				MatchDMAMem(proj->m_NumPass, proj->m_renderStateRefTag);
				MatchPassData(proj);

				proj = AllocatePassData(numProjPasses);
				proj->CreateLightProjector(des, matDesc->m_type, PROJDESC_PROJECTOR, true);
				descriptor->m_pDescData[1][1] = proj;

				MatchDMAMem(proj->m_NumPass, proj->m_renderStateRefTag);
				MatchPassData(proj);
			}

			proj = AllocatePassData(numProjPasses);
			proj->CreateLightProjector(des, matDesc->m_type, PROJDESC_SPOTLIGHT, false);
			descriptor->m_pDescData[0][2] = proj;

			MatchDMAMem(proj->m_NumPass, proj->m_renderStateRefTag);
			MatchPassData(proj);

			proj = AllocatePassData(numProjPasses);
			proj->CreateLightProjector(des, matDesc->m_type, PROJDESC_SPOTLIGHT, true);
			descriptor->m_pDescData[1][2] = proj;

			MatchDMAMem(proj->m_NumPass, proj->m_renderStateRefTag);
			MatchPassData(proj);


			proj = AllocatePassData(numProjPasses);
			proj->CreateLightProjector(des, matDesc->m_type, PROJDESC_POINTLIGHT, false);
			descriptor->m_pDescData[0][3] = proj;

			MatchDMAMem(proj->m_NumPass, proj->m_renderStateRefTag);
			MatchPassData(proj);

			proj = AllocatePassData(numProjPasses);
			proj->CreateLightProjector(des, matDesc->m_type, PROJDESC_POINTLIGHT, true);
			descriptor->m_pDescData[1][3] = proj;

			MatchDMAMem(proj->m_NumPass, proj->m_renderStateRefTag);
			MatchPassData(proj);

			break;
		}
		}
	}

















	switch (matDesc->m_type)
	{
	case 20:
	case 23:
	case 24:
	case 25:
	case 46:
	case 49:
	case 50:
	case 51:
		break;
	default:
	{





		TMaterialDescriptorData* bloom = AllocatePassData(matDesc->m_nPass);


		descriptor->m_pDescData[1][0] = bloom;


		renderData = AllocDMAMem(matDesc->m_nPass, bloom->m_renderStateRefTag);

		bloom->m_NumPass = matDesc->m_nPass;

		unsigned int uvGenSource = 4;


		qwd128 tmpShaderStates;


		tmpShaderStates.ul128 = 0;
		tmpShaderStates.ui32[0] = 1;

		for (i = 0; i < bloom->m_NumPass; ++i)
		{







			unsigned int alphaScalarType = matDesc->m_dPass[i].m_blendMode == 3;


			if (matDesc->m_dPass[i].m_flags & 0x40)
				bloom->m_dyStates[i].m_colorBlend = 1;
			else
				bloom->m_dyStates[i].m_colorBlend = 0;


			if (matDesc->m_dPass[i].m_flags & 0x80)
				bloom->m_dyStates[i].m_texLayerIncrement = 0;
			else
				bloom->m_dyStates[i].m_texLayerIncrement = 1;


			if (matDesc->m_dPass[i].m_flags & 0x20)
				bloom->m_dyStates[i].m_texAlphaMask = 1;
			else
				bloom->m_dyStates[i].m_texAlphaMask = 0;


			if (!i)
				bloom->m_dyStates[i].m_depthWriteMask = (matDesc->m_dPass[i].m_flags & 1) != 0;
			else
				bloom->m_dyStates[i].m_depthWriteMask = 1;


			unsigned int zbufferTestMode = matDesc->m_dPass[i].m_zBufferTest;

			renderData[0] = (1UL << 60) | 0x8009;
			renderData[1] = PackBloomTest(matDesc->m_dPass[i], zbufferTestMode);
			renderData[2] = bloom->SetBlendMode(matDesc->m_dPass[i].m_blendMode);
			renderData[3] = PackClamp(matDesc->m_dPass[i].m_flags);




			if (i < des->m_NumPass - 1)
			{

				if (matDesc->m_dPass[i + 1].m_blendMode == 3)
				{

					bloom->m_dyStates[i].m_colorMask = matDesc->m_dPass[i].m_colorMask & 0xffffff;
					renderData[4] = 0;
				}
				else
				{
					bloom->m_dyStates[i].m_colorMask = matDesc->m_dPass[i].m_colorMask | 0xff000000;
					renderData[4] = 0;
				}
			}
			else
			{
				switch (matDesc->m_dPass[i].m_blendMode)
				{
				case 3:
					bloom->m_dyStates[i].m_colorMask = (matDesc->m_dPass[i].m_colorMask & 0xffffff) | 0x7f000000;
					renderData[4] = 1;
					break;
				case 1:
					bloom->m_dyStates[i].m_colorMask = (matDesc->m_dPass[i].m_colorMask & 0xffffff) | 0x7f000000;
					renderData[4] = 1;
					break;
				}
			}







			if (matDesc->m_dPass[i].m_flags & 0x200)
				bloom->m_dyStates[i].m_paletteIndex = 1;
			else
				bloom->m_dyStates[i].m_paletteIndex = 0;


			if (matDesc->m_type == 11 && i == 0)
			{
				bloom->m_dyStates[i].m_pixelCombiner = alphaScalarType | 2;
				renderData[4] = 1;
			}
			else if (matDesc->m_dPass[i].m_blendMode == 8)
				bloom->m_dyStates[i].m_pixelCombiner = alphaScalarType | 4;
			else
				bloom->m_dyStates[i].m_pixelCombiner = alphaScalarType;

			renderData += StatesPerPass;




			if (matDesc->m_dPass[i].m_flags & 0x100)
				tmpShaderStates.ui32[i] |= 8;


			switch (matDesc->m_dPass[i].m_UVMode)
			{
			case 8:
				tmpShaderStates.ui32[i] |= 0x10;
				uvGenSource = 4 + bloom->m_dyStates[i].m_texLayerIncrement;
				break;
			case 9:
				tmpShaderStates.ui32[i] |= 0x20;
				uvGenSource = 5 + bloom->m_dyStates[i].m_texLayerIncrement;
				break;
			case 10:
			case 11:
				tmpShaderStates.ui32[i] |= 0x40;
				uvGenSource = 6 + bloom->m_dyStates[i].m_texLayerIncrement;
				break;
			case 0:
			case 1:
				tmpShaderStates.ui32[i] |= 1 << uvGenSource;
				uvGenSource += bloom->m_dyStates[i].m_texLayerIncrement;
				break;
			case 2:
				tmpShaderStates.ui32[i] |= 0x200;
				break;
			case 5:
				tmpShaderStates.ui32[i] |= 0x90;
				uvGenSource = 4 + bloom->m_dyStates[i].m_texLayerIncrement;
				break;
			case 3:
			case 6:
				tmpShaderStates.ui32[i] |= 0x80;
				break;
			case 4:
				tmpShaderStates.ui32[i] |= 0x100;
				break;
			case 7:
				tmpShaderStates.ui32[i] |= 0x180;
				break;
			}


		}
		MatchDMAMem(bloom->m_NumPass, bloom->m_renderStateRefTag);
		MatchPassData(bloom);


		switch (matDesc->m_type)
		{
		case 18:
		case 19:
		case 45:
		case 44:




			bloom->SetMaterial = TPlatformRenderMaterial::SetMaterialDistortion;
			break;
		default:
			bloom->SetMaterial = TPlatformRenderMaterial::Set;
			break;
		}
		bloom->m_passProgramBatch = des->m_passProgramBatch;
		break;
	}
	}





	return descriptor;
}


void TMaterialDescriptorData::CopyPass(TMaterialDescriptorData* pNrmDesc, int fromIndex, int toIndex, unsigned int shaderFlags, int texLayerIncrement, int paletteIndex)
{





	TDynamicRenderStates* pDestStates = &m_dyStates[toIndex];
	TDynamicRenderStates* pSrcStates = &pNrmDesc->m_dyStates[fromIndex];
	unsigned long* destData = (unsigned long*)m_renderStateRefTag.ui32[1] + toIndex * StatesPerPass;
	unsigned long* srcData = (unsigned long*)pNrmDesc->m_renderStateRefTag.ui32[1] + fromIndex * StatesPerPass;



	pDestStates->m_colorMask = pSrcStates->m_colorMask;
	pDestStates->m_pixelCombiner = pSrcStates->m_pixelCombiner;
	pDestStates->m_colorBlend = pSrcStates->m_colorBlend;
	pDestStates->m_texLayerIncrement = texLayerIncrement;
	pDestStates->m_texAlphaMask = pSrcStates->m_texAlphaMask;
	pDestStates->m_depthWriteMask = pSrcStates->m_depthWriteMask;
	pDestStates->m_paletteIndex = paletteIndex;


	for (int i = 0; i < StatesPerPass; ++i)
	{
		destData[i] = srcData[i];
	}


	s_tmpShaderStates.ui32[toIndex] |= shaderFlags;

}


void TMaterialDescriptorData::CopyTintPass(TMaterialDescriptorData* pNrmDesc, int fromIndex, int toIndex, unsigned int blendMode, unsigned int shaderFlags, int paletteIndex, bool bReplacePixCombiner)
{





	TDynamicRenderStates* pDestStates = &m_dyStates[toIndex];
	TDynamicRenderStates* pSrcStates = &pNrmDesc->m_dyStates[fromIndex];
	unsigned long* destData = (unsigned long*)m_renderStateRefTag.ui32[1] + toIndex * StatesPerPass;
	unsigned long* srcData = (unsigned long*)pNrmDesc->m_renderStateRefTag.ui32[1] + fromIndex * StatesPerPass;



	pDestStates->m_colorMask = pSrcStates->m_colorMask;
	pDestStates->m_colorBlend = pSrcStates->m_colorBlend;
	pDestStates->m_texLayerIncrement = pSrcStates->m_texLayerIncrement;
	pDestStates->m_texAlphaMask = pSrcStates->m_texAlphaMask;
	pDestStates->m_depthWriteMask = 1;
	pDestStates->m_paletteIndex = paletteIndex;
	if (!bReplacePixCombiner)
		pDestStates->m_pixelCombiner = pSrcStates->m_pixelCombiner;
	else
		pDestStates->m_pixelCombiner = 1;


	destData[0] = srcData[0];
	destData[1] = (srcData[1] & 0x1ffff) | 0x40000;
	destData[2] = SetBlendMode(blendMode);
	destData[3] = srcData[3];
	destData[4] = srcData[4];


	s_tmpShaderStates.ui32[toIndex] |= shaderFlags;

}

















void TMaterialDescriptorData::InsertProjectorPass(int passIndex, int texLayerIncrement, int paletteIndex)
{

	TDynamicRenderStates* pDestStates = &m_dyStates[passIndex];


	unsigned long* destData = (unsigned long*)m_renderStateRefTag.ui32[1] + passIndex * StatesPerPass;



	pDestStates->m_colorMask = 0xffffff;
	pDestStates->m_pixelCombiner = 0;
	pDestStates->m_colorBlend = 0;
	pDestStates->m_texLayerIncrement = texLayerIncrement;
	pDestStates->m_texAlphaMask = 0;
	pDestStates->m_depthWriteMask = 1;
	pDestStates->m_paletteIndex = paletteIndex;


	destData[0] = (1UL << 60) | 0x8009;
	destData[1] = 0x1000c | ((unsigned long)sDepthTestMode[0] << 17);
	destData[2] = SetBlendMode(1);
	destData[3] = 5;
	destData[4] = 0;


	s_tmpShaderStates.ui32[passIndex] |= s_projectorUVFlags;

}


void TMaterialDescriptorData::CreateLightProjector(TMaterialDescriptorData* pNrmDesc, int descType, eProjDescSwitch projectorType, bool blooming)
{

	int numPasses = pNrmDesc->m_NumPass + 2;
	unsigned int tintPassShader = 0;


	if (numPasses > 4) numPasses = 4;


	TPlatformMaterialDescriptorTable::AllocDMAMem(numPasses, m_renderStateRefTag);



	m_NumPass = numPasses;
	s_tmpShaderStates.ul128 = 0;
	s_tmpShaderStates.ui32[0] = 1;


	switch (projectorType)
	{
	case 1:
		s_projectorUVFlags = 0x200;
		tintPassShader = 4;
		break;
	case 2:
		s_projectorUVFlags = 0x300;
		tintPassShader = 4;
		break;
	case 3:
		s_projectorUVFlags = 0x280;
		tintPassShader = 0x284;
		break;
	}

	SetMaterial = TPlatformRenderMaterial::SetMaterialProjected;




	switch (descType)
	{

	case 0:
	case 13:
		CopyPass(pNrmDesc, 0, 0, 0x10, 1, 0);
		InsertProjectorPass(1, -1, 0);
		CopyTintPass(pNrmDesc, 0, 2, 3, tintPassShader | 0x10, 0, false);

		break;

	case 1:
	case 14:
	case 21:
	case 22:
		CopyPass(pNrmDesc, 0, 0, 0x10, 1, 0);
		InsertProjectorPass(1, -1, 0);

		CopyTintPass(pNrmDesc, 0, 2, 3, tintPassShader | 0x10, 0, false);

		break;

	case 2:
	case 15:
		CopyPass(pNrmDesc, 0, 0, 0x10, 1, 0);
		InsertProjectorPass(1, -1, 0);

		CopyTintPass(pNrmDesc, 0, 2, 3, tintPassShader | 0x10, 0, false);

		break;

	case 16:
	case 3:
		CopyPass(pNrmDesc, 0, 0, 0x10, 2, 0);
		InsertProjectorPass(1, -2, 0);
		CopyTintPass(pNrmDesc, 0, 2, 3, tintPassShader | 0x10, 0, false);
		CopyPass(pNrmDesc, 1, 3, 0x100, 1, 0);

		break;

	case 5:
	case 4:
		CopyPass(pNrmDesc, 0, 0, 0x10, 1, 0);
		CopyPass(pNrmDesc, 1, 1, 0x20, 1, 0);
		InsertProjectorPass(2, -2, 0);
		CopyTintPass(pNrmDesc, 0, 3, 3, tintPassShader | 0x10, 0, false);



		break;

	case 12:
	case 17:
		CopyPass(pNrmDesc, 0, 0, 0x10, 2, 0);
		InsertProjectorPass(1, -2, 0);
		CopyTintPass(pNrmDesc, 0, 2, 3, tintPassShader | 0x10, 0, false);
		CopyPass(pNrmDesc, 1, 3, 0x180, 1, 0);

		break;

	case 7:
	case 6:
		CopyPass(pNrmDesc, 0, 0, 0x10, 1, 0);
		CopyPass(pNrmDesc, 1, 1, 0x20, 1, 0);
		InsertProjectorPass(2, -2, 0);
		CopyTintPass(pNrmDesc, 0, 3, 3, tintPassShader | 0x10, 0, false);

		break;



	case 10:
		CopyPass(pNrmDesc, 0, 0, 0x10, 2, 0);
		CopyPass(pNrmDesc, 2, 1, 0x40, 1, 0);
		InsertProjectorPass(2, -3, 0);
		CopyTintPass(pNrmDesc, 0, 3, 3, tintPassShader | 0x10, 0, false);

		break;



	case 11:
		CopyPass(pNrmDesc, 0, 0, 0x10, 1, 0);
		InsertProjectorPass(1, -1, 0);






		CopyTintPass(pNrmDesc, 0, 2, 3, tintPassShader | 0x10, 0, true);

		break;

	case 8:
	case 9:
	case 18:
	case 19:
	case 20:
	case 23:
	case 24:
	case 25:
	case 51:
		m_NumPass = 0;
		break;
	}


	if (m_NumPass)
	{
		VUProgramPassBatch* pProgBatch = &m_passProgramBatch;

		pProgBatch->m_numPrograms = 0;


		for (int passNum = 0; passNum < m_NumPass; ++passNum)
		{
			eVUProgramName theProg = g_shaderState.GetProgFromShaderFlags(s_tmpShaderStates.ui32[passNum]);

			if (theProg == 2)
			{

				switch (descType)
				{
				case 20:
				case 46:

					pProgBatch->m_progID[pProgBatch->m_numPrograms++] = theProg;

					break;
				default:


					if (m_NumPass > 1)

						pProgBatch->m_progID[pProgBatch->m_numPrograms++] = 0xff;
					break;
				}


			}
			else
			{
				pProgBatch->m_progID[pProgBatch->m_numPrograms++] = theProg;
			}
		}

		if (blooming)

			SetBloom(m_NumPass - 1);
	}


}


void TMaterialDescriptorData::CreateLightProjectorTwoPass(TMaterialDescriptorData* pNrmDesc, int descType, eProjDescSwitch projectorType, bool isSkinned, bool blooming)
{
	int numPasses; // QUIRK: the switch leaves this unset for projector types outside 0..2.
	int extraProjector;


	switch (projectorType)
	{
	case 0:
		numPasses = 2;
		break;
	case 1:
		numPasses = 4;
		extraProjector = 0x200;
		break;
	case 2:
		numPasses = 4;
		extraProjector = 0x300;
		break;
	}


	TPlatformMaterialDescriptorTable::AllocDMAMem(numPasses, m_renderStateRefTag);



	m_NumPass = numPasses;
	s_tmpShaderStates.ul128 = 0;

	if (isSkinned)
		s_tmpShaderStates.ui32[0] = 3;
	else
		s_tmpShaderStates.ui32[0] = 1;

	SetMaterial = TPlatformRenderMaterial::SetMaterialProjected;




	switch (descType)
	{
	case 8:
	case 9:
	case 18:
	case 19:
	case 20:
	case 23:
	case 24:
	case 25:
	case 51:

		m_NumPass = 0;
		break;

	default:
		s_projectorUVFlags = 0x200;




		InsertProjectorPass(0, -1, 0);
		CopyTintPass(pNrmDesc, 0, 1, 3, 20, 0, false);

		if (numPasses > 2)
		{
			s_projectorUVFlags = extraProjector;

			InsertProjectorPass(2, -2, 0);
			CopyTintPass(pNrmDesc, 0, 3, 3, 20, 0, false);
		}
		break;
	}



	if (m_NumPass)
	{
		VUProgramPassBatch* pProgBatch = &m_passProgramBatch;

		pProgBatch->m_numPrograms = 0;


		for (int passNum = 0; passNum < m_NumPass; ++passNum)
		{
			eVUProgramName theProg = g_shaderState.GetProgFromShaderFlags(s_tmpShaderStates.ui32[passNum]);

			if (theProg == 2)
			{

				switch (descType)
				{
				case 20:
				case 46:

					pProgBatch->m_progID[pProgBatch->m_numPrograms++] = theProg;

					break;
				default:


					if (m_NumPass > 1)

						pProgBatch->m_progID[pProgBatch->m_numPrograms++] = 0xff;
					break;
				}


			}
			else
			{
				pProgBatch->m_progID[pProgBatch->m_numPrograms++] = theProg;
			}
		}

		if (blooming)

			SetBloom(m_NumPass - 1);
	}


}
