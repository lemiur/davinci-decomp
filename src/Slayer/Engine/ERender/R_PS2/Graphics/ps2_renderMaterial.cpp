// flags: -sdatathreshold 4
// Both eight-byte caches use HI16/LO16. Their texture pointer uses GP.
#include "ps2_renderMaterial.h"
#include "ps2_matdescriptor.h"
#include "ps2_attrcache.h"

TMaterial* TPlatformRenderMaterial::m_globalMaterials;
TMaterial* TPlatformRenderMaterial::m_dynamicMaterialPool;
TMaterialDescriptor* TPlatformRenderMaterial::m_defaultDescriptorList;
TPlatformMaterialDescriptorTable* TPlatformRenderMaterial::m_platformDescriptorTable;
unsigned int TPlatformRenderMaterial::m_dynamicMaterialCount;
unsigned int TPlatformRenderMaterial::s_globalControlStates;
void* TPlatformRenderMaterial::s_pLastTexture;
TMaterialDataCache TPlatformRenderMaterial::s_lastMaterial;
TMaterialDataCache TPlatformRenderMaterial::s_lastProjTex;
















TPlatformRenderMaterial::TPlatformRenderMaterial()
{
	m_globalMaterials = 0;
	m_defaultDescriptorList = 0;



	m_dynamicMaterialPool = new TMaterial[150];
	m_dynamicMaterialCount = 0;


	m_platformDescriptorTable = new TPlatformMaterialDescriptorTable;

	Reset();

	AddDefaultDescriptor();
	AddDefaultMaterial();







	TMaterialSortManager::Init();





	PS2AttrCacheSystemAPI::Init();
}


TPlatformRenderMaterial::~TPlatformRenderMaterial()
{











}



bool TPlatformRenderMaterial::ValidateDescriptor(TMaterialDescriptor* descriptor, bool forceValidate)
{
	if (!descriptor) return false;


	if (!forceValidate && descriptor->m_lowLevelHandle) return true;

	descriptor->m_lowLevelHandle = m_platformDescriptorTable->GetDescriptor(descriptor);

	return true;

}


void TPlatformRenderMaterial::ReleaseDescriptor(TMaterialDescriptor* descriptor)
{
	if (descriptor)
	{
		delete descriptor;
	}
}

void TPlatformRenderMaterial::AddDefaultMaterial()
{
	m_globalMaterials = new TMaterial[8];


	m_globalMaterials[0].Reset();
	m_globalMaterials[0].m_flags |= 0x40;
	m_globalMaterials[0].m_renderLayer.m_descriptor = &m_defaultDescriptorList[22];



	m_globalMaterials[1].Reset();
	m_globalMaterials[1].m_flags |= 0x40;
	m_globalMaterials[1].m_renderLayer.m_descriptor = &m_defaultDescriptorList[18];



	m_globalMaterials[2].Reset();
	m_globalMaterials[2].m_flags |= 0x40;
	m_globalMaterials[2].m_renderLayer.m_descriptor = &m_defaultDescriptorList[20];


	m_globalMaterials[3].Reset();
	m_globalMaterials[3].m_flags |= 0x40;
	m_globalMaterials[3].m_renderLayer.m_descriptor = &m_defaultDescriptorList[16];


	m_globalMaterials[4].Reset();
	m_globalMaterials[4].m_flags |= 0x40;
	m_globalMaterials[4].m_renderLayer.m_descriptor = &m_defaultDescriptorList[22];
	m_globalMaterials[4].m_flags |= 0x20;



	m_globalMaterials[5].Reset();
	m_globalMaterials[5].m_flags |= 0x40;
	m_globalMaterials[5].m_renderLayer.m_descriptor = &m_defaultDescriptorList[18];
	m_globalMaterials[5].m_flags |= 0x20;


	m_globalMaterials[6].Reset();
	m_globalMaterials[6].m_flags |= 0x40;
	m_globalMaterials[6].m_renderLayer.m_descriptor = &m_defaultDescriptorList[20];
	m_globalMaterials[6].m_flags |= 0x20;



	m_globalMaterials[7].Reset();
	m_globalMaterials[7].m_flags |= 0x40;
	m_globalMaterials[7].m_renderLayer.m_descriptor = &m_defaultDescriptorList[16];
	m_globalMaterials[7].m_flags |= 0x20;
}



void TPlatformRenderMaterial::AddDefaultDescriptor()
{
	m_defaultDescriptorList = new TMaterialDescriptor[35];


	for (unsigned int i = 0; i < 32; ++i)
	{
		unsigned int clamp = i & 1;
		unsigned int ZRead = i & 2;

		unsigned int AddBlend = i & 8;
		unsigned int Unlit = i & 16;

		m_defaultDescriptorList[i].PS2_Default((EMaterialType)-1);


		m_defaultDescriptorList[i].m_dPass[0].m_flags |= 4;

		if (!(i & 4))
			m_defaultDescriptorList[i].m_dPass[0].m_flags |= 1;

		if (clamp)
			m_defaultDescriptorList[i].m_dPass[0].m_flags |= 2;

		if (!ZRead)
			m_defaultDescriptorList[i].m_dPass[0].m_zBufferTest = 2;

		if (AddBlend)
		{
			m_defaultDescriptorList[i].m_dPass[0].m_blendMode = 2;
			m_defaultDescriptorList[i].m_dPass[0].m_alphaCutOff = 0;
		}
		else
		{
			m_defaultDescriptorList[i].m_dPass[0].m_blendMode = 0;
			m_defaultDescriptorList[i].m_dPass[0].m_alphaCutOff = 0;
		}

		if (Unlit) m_defaultDescriptorList[i].m_dPass[0].m_flags |= 8;

		if (AddBlend)
		{
			if (Unlit)
			{
				m_defaultDescriptorList[i].m_type = (EMaterialType)15;
			}
			else
			{
				m_defaultDescriptorList[i].m_type = (EMaterialType)2;
			}
		}
		else
		{
			if (Unlit) m_defaultDescriptorList[i].m_type = (EMaterialType)14;
		}

		ValidateDescriptor(&m_defaultDescriptorList[i]);
	}


	m_defaultDescriptorList[32].PS2_Default((EMaterialType)-1);
	m_defaultDescriptorList[32].m_dPass[0].m_flags = 13;
	m_defaultDescriptorList[32].m_dPass[0].m_zBufferTest = 2;
	m_defaultDescriptorList[32].m_dPass[0].m_alphaCutOff = 1;
	m_defaultDescriptorList[32].m_dPass[0].m_blendMode = 0;

	ValidateDescriptor(&m_defaultDescriptorList[32]);


	m_defaultDescriptorList[33].PS2_Default((EMaterialType)20);
	ValidateDescriptor(&m_defaultDescriptorList[33]);


	m_defaultDescriptorList[34].PS2_Default((EMaterialType)18);
	ValidateDescriptor(&m_defaultDescriptorList[34]);
}


// UNWRITTEN: /* static */ void TPlatformRenderMaterial::Set(const TMaterialSortUnit* pRenderUnit, const TRGBA& globalAmbient, bool setAttribute, bool bDeferredFlush, bool bContainColorStream)
// {
//   TMaterial* pMaterial;
//   TMaterialDescriptorData* pDescriptor;
//   TMaterialDescriptor* pCPDescriptor;
//   unsigned int materialUnlit;
//   void* newTexture;
//   TMaterialDataCache matCache;
//   TDynamicRenderStates* pRenderStates;
//   TLayer* pTextureStage;
//   unsigned int depthWriteOverride;
//   unsigned int numStatesPasses;
//   unsigned int depthWriteForceWrite;
//   int paletteIdx;
//   int passIndex;
//   unsigned int depthWrite;
//   int paletteIndex;



























































































// }


// UNWRITTEN: /* static */ void TPlatformRenderMaterial::SetMaterialProjected(const TMaterialSortUnit* pRenderUnit, const TRGBA& globalAmbient, bool setAttribute, bool bDeferredFlush, bool bContainColorStream)
// {
//   TMaterial* pMaterial;
//   TMaterialDescriptorData* pDescriptor;
//   TMaterialDescriptor* pCPDescriptor;
//   unsigned int materialUnlit;
//   TMeshAttributes* attr;
//   TMaterialPassData* pPassData;
//   void* newTexture;
//   void* projTexture1;
//   void* projTexture2;
//   TMaterialDataCache matCache;
//   TMaterialDataCache texCache;
//   TDynamicRenderStates* pRenderStates;
//   TLayer* pTextureStage;
//   unsigned int depthWriteOverride;
//   unsigned int numStatesPasses;
//   unsigned int depthWriteForceWrite;
//   PS2Surface* projectorTextures[4];
//   PS2Surface** ppProjectorTexture;
//   int paletteIdx;
//   int lastPass;
//   int i;
//   int passIndex;
//   unsigned int depthWrite;
//   int paletteIndex;
//   int texLayerInc;


















































































































// }
