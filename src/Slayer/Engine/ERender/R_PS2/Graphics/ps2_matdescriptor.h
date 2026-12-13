#ifndef PS2_MATDESCRIPTOR_H
#define PS2_MATDESCRIPTOR_H

#include "StdHash.h"
#include "ps2_vu0.h"

class TRGBA;
class TMaterialSortUnit;
class TMaterialDescriptor;
enum eProjDescSwitch { PROJDESC_NONE, PROJDESC_PROJECTOR, PROJDESC_SPOTLIGHT, PROJDESC_POINTLIGHT };

#include "ps2lib_vuenvironment.h"

class TDynamicRenderStates
{
public:
	unsigned int m_colorMask;
	unsigned char m_texAlphaMask;
	unsigned char m_depthWriteMask : 1;
	unsigned char m_paletteIndex : 3;
	unsigned char m_colorBlend : 4;
	unsigned char m_pixelCombiner;
	signed char m_texLayerIncrement;
};

class TMaterialDescriptorData
{
public:
	qwd128 m_renderStateRefTag;
	void (*SetMaterial)(const TMaterialSortUnit*, const TRGBA&, bool, bool, bool);
	TDynamicRenderStates* m_dyStates;
	unsigned char m_NumPass;
	VUProgramPassBatch m_passProgramBatch;
	unsigned char m_pad1; // DWARF: m_pad1 at +0x1e
	unsigned char m_pad2; // DWARF: m_pad2 at +0x1f
	static qwd128 s_tmpShaderStates;
	static unsigned int s_projectorUVFlags;

	void SetBloom(int pass);
	unsigned long SetBlendMode(unsigned int mode);
	void CopyPass(TMaterialDescriptorData* pNrmDesc, int fromIndex, int toIndex, unsigned int shaderFlags, int texLayerIncrement, int paletteIndex);
	void CopyTintPass(TMaterialDescriptorData* pNrmDesc, int fromIndex, int toIndex, unsigned int blendMode, unsigned int shaderFlags, int paletteIndex, bool bReplacePixCombiner);
	void InsertProjectorPass(int passIndex, int texLayerIncrement, int paletteIndex);
	void CreateLightProjector(TMaterialDescriptorData* pNrmDesc, int descType, eProjDescSwitch projectorType, bool blooming);
	void CreateLightProjectorTwoPass(TMaterialDescriptorData* pNrmDesc, int descType, eProjDescSwitch projectorType, bool isSkinned, bool blooming);
};

class TPlatformMaterialDescriptor
{
public:
	signed char m_categoryRemap;
	signed char m_opaqueCategoryRemap;
	unsigned char m_dataToLoadFlags;
	unsigned char m_pad; // DWARF: m_pad at +3
	TMaterialDescriptorData* m_pDescData[2][4];
	TMaterialDescriptor* m_materialDescriptor;
} __attribute__((aligned(16)));

class TPlatformMaterialDescriptorTable
{
public:
	THash<TPlatformMaterialDescriptor*> m_MaterialDescList;
	static TMaterialDescriptorData* s_projector2Pass[2][4];
	static qwd128* s_dmaRenderDataPool;
	static char* s_MaterialDescPoolBase;
	static char* s_PS2MaterialDescPool;
	static char* s_pCurrentDescriptor;

	TPlatformMaterialDescriptorTable();
	static void InitPools();
	static TMaterialDescriptorData* AllocatePassData(int numPasses);
	void* GetDescriptor(TMaterialDescriptor* matDesc);
	static unsigned long* AllocDMAMem(unsigned int numPasses, qwd128& renderStateRefTag);
	static void MatchDMAMem(int numPasses, qwd128& tag);
	static void MatchPassData(TMaterialDescriptorData* pData);
	static TPlatformMaterialDescriptor* CreateShadowDescriptor(TMaterialDescriptor* matDesc);
	TPlatformMaterialDescriptor* Create(TMaterialDescriptor* matDesc, bool bForceBloom);
};

#endif
