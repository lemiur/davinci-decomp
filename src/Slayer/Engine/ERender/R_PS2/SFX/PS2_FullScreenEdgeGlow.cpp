#include "PS2_FullScreenEdgeGlow.h"
#include "ps2_renderMaterial.h"
#include "ps2_matdescriptor.h"

static inline void SetGlowChannel(int& channel, float value)
{
	channel = (int)(128 * value);
	if (channel < 1) channel = 1;
	else if (channel > 255) channel = 255;
}
































PS2FSEdgeGlow::PS2FSEdgeGlow()
{
	m_bActive = false;
	m_pFXBuffer0 = 0;
	m_pFXBuffer1 = 0;


	m_pDescriptor = new TMaterialDescriptor;

	m_pDescriptor->PS2_Default((EMaterialType)-1);
	m_pDescriptor->m_nPass = 1;
	m_pDescriptor->m_dPass[0].m_colorMask = 0x7fffffff;
	m_pDescriptor->m_dPass[0].m_flags = 9;
	m_pDescriptor->m_dPass[0].m_zBufferTest = 0;
	m_pDescriptor->m_dPass[0].m_UVMode = 0;
	m_pDescriptor->m_dPass[0].m_alphaCutOff = 0;
	m_pDescriptor->m_dPass[0].m_blendMode = 1;

	TPlatformMaterialDescriptor* pDesc = TPlatformRenderMaterial::m_platformDescriptorTable->Create(m_pDescriptor, true);

	pDesc->m_materialDescriptor = m_pDescriptor;

	m_pDescriptor->m_lowLevelHandle = pDesc;

	SetParams(0, 0, 1);
}



PS2FSEdgeGlow::~PS2FSEdgeGlow()
{
}



void PS2FSEdgeGlow::SetParams(float red, float green, float blue)
{
	if (this)
	{
		SetGlowChannel(m_red, red);
		SetGlowChannel(m_green, green);
		SetGlowChannel(m_blue, blue);
	}
}



void PS2FSEdgeGlow::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}



// UNWRITTEN: void PS2FSEdgeGlow::PreProcess()
// {
//   PS2Surface* pBackBuffer;



























// }



// UNWRITTEN: void PS2FSEdgeGlow::Render()
// {
//   PS2Surface* pDestBuffer;
//   PS2Surface* pSrcBuffer;
//   int pwrWidth;
//   int pwrHeight;
//   int numStrips;
//   int uDelta;
//   int uOffset;
//   int uNext;
//   int x;
//   PS2Surface* pDestBuffer;
//   PS2Surface* pSrcBuffer;
//   int pwrWidth;
//   int pwrHeight;
//   int numStrips;
//   int uDelta;
//   int uOffset;
//   int uNext;
//   int x;
//   PS2Surface* pDestBuffer;
//   PS2Surface* pSrcBuffer;
//   int pwrWidth;
//   int pwrHeight;
//   int offsetsx[8];
//   int offsetsy[8];
//   int colour[8];
//   int count;
//   int xOffset;
//   int yOffset;
//   int numStrips;
//   int uDelta;
//   int uOffset;
//   int uNext;
//   int x;
//   PS2Surface* pDestBuffer;
//   PS2Surface* pSrcBuffer;
//   int pwrWidth;
//   int pwrHeight;
//   int destWidth;
//   int destHeight;
//   int numStrips;
//   int uDelta;
//   int uOffset;
//   int uNext;
//   int x;
//   PS2Surface* pDestBuffer;
//   PS2Surface* pSrcBuffer;
//   int srcWidth;
//   int srcHeight;
//   int pwrWidth;
//   int pwrHeight;
//   int numStrips;
//   int uDelta;
//   int uOffset;
//   int uNext;
//   int x;
//   PS2Surface* pDestBuffer;
//   PS2Surface* pSrcBuffer;
//   int pwrWidth;
//   int pwrHeight;
//   int numStrips;
//   int uDelta;
//   int uOffset;
//   int uNext;
//   int x;
































































































































































































































































// }
