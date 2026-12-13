#ifndef PS2LIB_VUENVIRONMENT_H
#define PS2LIB_VUENVIRONMENT_H

#include "ps2_vu0.h"

enum eVUProgramName
{
	VUProg_StdMain,
	VUProg_FullScreenHeatHaze,
	VUProg_TForm_UVE,
	VUProg_TForm_UVS,
	VUProg_TForm_UVS2,
	VUProg_TForm_Light_UVE,
	VUProg_TForm_Skin_Light_UVE,
	VUProg_TForm_Shadow_Prism_Gen_2,
	VUProg_Particle_Billboard,
	VUProg_Particle_Velocity,
	VUProg_Particle_Normal,
	VUProg_TForm_UVProject,
	VUProg_TForm_Skin_UVProject,
	VUProg_Copy_UVE0,
	VUProg_Copy_UVE1,
	VUProg_Copy_UVE2,
	VUProg_Copy_UVR,
	VUProg_Copy_UVR2,
	VUProg_Copy_UVProject,
	VUProg_Copy_UVSpot,
	VUProg_Copy_Light_UVE0,
	VUProg_Copy_Light_UVE1,
	VUProg_Copy_DP3_UVE0,
	VUProg_Copy_DP3_UVE1,
	VUProg_Copy_DP3_UVE2,
	VUProg_Copy_UVProjectPoint2,
	VUProg_Copy_PointLight2_UVE0,
	VUProg_LineListClipGen,
	VUProg_TriListClipGen,
	VUProg_TriStripClipGen,
	VUProg_TriangleScissor
};
enum eVUPrimitiveType {};
class PS2SimpleCache;
class TVector2;
class MaterialSettingStates;

class VUProgramPassBatch
{
public:
	unsigned char m_numPrograms;
	unsigned char m_progID[4];
};

class VUProgram
{
public:
	unsigned int m_pad; // DWARF: m_pad at +0x0
	unsigned short m_transferQWords;
	unsigned short m_DMATAG;
	unsigned int m_sourceAddress;
	unsigned int m_mpgData;
};

class VUProgramBatch
{
public:
	VUProgram m_pPrograms[4];
	unsigned int m_shaderDataFlags;
	unsigned char m_numPrograms;
	unsigned char m_vertexFlags;
	unsigned short m_totalCacheBlocks;
	unsigned short m_totalCacheInstructions;
	PS2SimpleCache* m_pMicroMemSimpleHandle;
	qwd128* m_pProgramMemory;

	VUProgramBatch()
	{
		m_numPrograms = 0;
		m_totalCacheBlocks = 0;
		m_totalCacheInstructions = 0;
		m_pMicroMemSimpleHandle = 0;
	}

	void Declare(const void* program, unsigned char vertexFlags, unsigned int dataFlags)
	{
		m_vertexFlags = vertexFlags;
		m_shaderDataFlags = dataFlags;
		if (!m_totalCacheBlocks)
			PrecomputeSizeAndParse(program);
	}
	void PrecomputeSizeAndParse(const void* pSrcAddress);
} __attribute__((aligned(16)));

class VUClipperProgram
{
public:
	VUProgramBatch* m_pClipProgs[4];

	static VUProgramBatch* NoClipper() { return (VUProgramBatch*)2; } // QUIRK: 2 denotes an absent clipper at 0x38ebd8 and 0x38e0a0.
	VUClipperProgram()
	{
		for (int i = 0; i < 4; ++i)
			m_pClipProgs[i] = NoClipper();
	}
};

class VUClipperData
{
public:
	unsigned int m_bClippingRequired;
	unsigned int m_pad0; // DWARF: m_pad0 at +0x4
	unsigned int m_bScissoringRequired;
	unsigned int m_pad1; // DWARF: m_pad1 at +0xc
	VUProgramBatch* m_passClippers[2];
	unsigned int m_bReCacheShaders;
	unsigned int m_bLoadProgData;
	VUClipperProgram m_clipPrograms[5];

	VUClipperData()
	{
		m_bClippingRequired = 0;
		m_pad0 = 0;
		m_bScissoringRequired = 0;
		m_pad1 = 0;
	}
} __attribute__((aligned(16)));

class VUShaderData
{
public:
	static unsigned int m_shaderDataFlags, m_shaderDataMask;
	VUShaderData()
	{
		m_shaderDataFlags = 0;
		m_shaderDataMask = 0;
	}
	static bool s_bAllowSetLight;
	static MaterialSettingStates* s_pFastShaderData;
	static qwd128* s_pShaderData;
	static void SetDistortionParameters(const TVector2* pScales);
};

class VUShaderManagerData
{
public:
	unsigned char m_progFlags;
	unsigned char m_newProgFlags;
	unsigned char m_flagsMask;
	unsigned char m_numRenderPasses;
	const VUProgramPassBatch* m_pCurrentShader;
	int m_cacheProgCount;
	VUProgramBatch* m_pShadersToLoad[4];
	VUProgramBatch m_shaderPrograms[31];
	eVUPrimitiveType m_primType;
	VUClipperData m_clipData;
	VUShaderData m_shaderData;
	unsigned char m_shaderLookup[1024];
	VUShaderManagerData();
	void Init();
	void DeclareShaders();
	void CreateShaderHandles();
	void SetMaterialShader2(const VUProgramPassBatch* pShaderProgs);
	void LoadPrograms();
} __attribute__((aligned(64)));

class VUShaderManager
{
public:
	static VUShaderManagerData s_shaderManager;
	eVUProgramName GetProgFromShaderFlags(unsigned int flags);
	void InternalFlush();
};

extern VUShaderManager g_shaderState;

extern "C"
{
	extern const qwd128 VUStdMain_Begin[];
	extern const qwd128 VUTriListClipGen_Begin[];
	extern const qwd128 VUTriStripClipGen_Begin[];
	extern const qwd128 VULineListClipGen_Begin[];
	extern const qwd128 VUTriangleScissor_Begin[];
	extern const qwd128 VUFullScreenHeatHaze_Begin[];
	extern const qwd128 VUTForm_UVE_Begin[];
	extern const qwd128 VUTForm_Light_UVE_Begin[];
	extern const qwd128 VUTForm_Skin_Light_UVE_Begin[];
	extern const qwd128 VUTForm_UVS_Begin[];
	extern const qwd128 VUTForm_UVS2_Begin[];
	extern const qwd128 VUTForm_Shadow_Prism_Gen_2_Begin[];
	extern const qwd128 VUParticle_Billboard_Begin[];
	extern const qwd128 VUParticle_Velocity_Begin[];
	extern const qwd128 VUParticle_Normal_Begin[];
	extern const qwd128 VUCopy_UVE0_Begin[];
	extern const qwd128 VUCopy_UVE1_Begin[];
	extern const qwd128 VUCopy_UVE2_Begin[];
	extern const qwd128 VUCopy_UVR_Begin[];
	extern const qwd128 VUCopy_UVR2_Begin[];
	extern const qwd128 VUCopy_UVProjectPoint2_Begin[];
	extern const qwd128 VUCopy_UVProject_Begin[];
	extern const qwd128 VUCopy_UVSpot_Begin[];
	extern const qwd128 VUCopy_Light_UVE0_Begin[];
	extern const qwd128 VUCopy_Light_UVE1_Begin[];
	extern const qwd128 VUCopy_PointLight2_UVE0_Begin[];
	extern const qwd128 VUCopy_DP3_UVE0_Begin[];
	extern const qwd128 VUCopy_DP3_UVE1_Begin[];
	extern const qwd128 VUCopy_DP3_UVE2_Begin[];
	extern const qwd128 VUTForm_UVProject_Begin[];
	extern const qwd128 VUTForm_Skin_UVProject_Begin[];
}

#endif
