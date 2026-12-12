#ifndef PS2LIB_RENDERSTATES_H
#define PS2LIB_RENDERSTATES_H

#include "ps2_vu0.h"

class PS2Surface;
union TPS2Texture
{
	TPS2Texture() : m_data(0) {}
	struct
	{
		PS2Surface* m_pSurface;
		unsigned int m_paletteIdx;
	} fields;
	unsigned long m_data;
};

union GSRegState
{
	struct
	{
		unsigned long m_data;
		unsigned long m_regID;
	} reg;
	u_long128 m_theGSData;
};

class RenderState
{
public:
	GSRegState m_theState;
	bool m_bInQueue;
	RenderState* m_pNextQueued;

	void Init(unsigned long regID, bool inQueue = false)
	{
		m_theState.reg.m_data = 0;
		m_theState.reg.m_regID = regID;
		m_pNextQueued = 0;
		m_bInQueue = inQueue;
	}
};

class TGlobalSettingStates
{
public:
	RenderState m_stateCache[7];
	RenderState* m_pQueued;
	RenderState** m_ppQueued;

	TGlobalSettingStates();
	void Init();
	void LoadGlobalStates();
	void RelocateQueue(TGlobalSettingStates* source)
	{
		m_ppQueued = &m_pQueued;
		if (m_pQueued)
		{
			RenderState* state = m_pQueued;
			while (state)
			{
				RenderState* dest = &m_stateCache[state - source->m_stateCache];
				*m_ppQueued = dest;
				m_ppQueued = &dest->m_pNextQueued;
				state = state->m_pNextQueued;
			}
		}
	}
	void SetState(int index, unsigned long value)
	{
		RenderState& state = m_stateCache[index];
		if (state.m_theState.reg.m_data != value)
		{
			state.m_theState.reg.m_data = value;
			if (!state.m_bInQueue)
			{
				state.m_bInQueue = true;
				*m_ppQueued = &state;
				m_ppQueued = &state.m_pNextQueued;
			}
		}
	}
};

class MaterialPassStates
{
public:
	qwd128 m_uvDecompression;
	TPS2Texture m_texture;
	GSRegState m_theState[5];
};

class MaterialSettingStates
{
public:
	TGlobalSettingStates m_cachedData;
	qwd128 m_matDMADataHdr;
	qwd128 m_specialData[2];
	unsigned long m_ambientData;
	unsigned int m_bLoadAmbientColor;
	int m_numRenderPasses;
	MaterialPassStates m_materialStates[4];
	int m_specialToCopy;
	qwd128 m_dmaData;

	void Init();
	void LoadMaterialStatesDirect();
	void LoadMaterialStates(bool bPartialLoad);
};

namespace IRenderState
{
	extern TGlobalSettingStates s_globalStates;
	extern TGlobalSettingStates* s_pGlobalStates;
	extern MaterialSettingStates s_materialStates;
	extern MaterialSettingStates* s_pMaterialStates;
	void PrepareForRendering(bool bUseFastCache);
	void ExitRendering(bool bUseFastCache);
}


















































































































inline TGlobalSettingStates::TGlobalSettingStates()
{
	Init();
}

#endif
