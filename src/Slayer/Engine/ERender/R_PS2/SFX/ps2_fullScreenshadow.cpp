#include "ps2_fullScreenshadow.h"

namespace TPS2Shadow
{
	TMaterial* pShadowMaterial;
	TMaterial* pShadowFullScreenMaterial;
}


















// UNWRITTEN: /* static */ void TPS2Shadow::Init()
// {
//   TPlatformMaterialDescriptor* newDesc;






































































// }


void TPS2Shadow::Destroy()
{
	if (pShadowMaterial)
	{
		delete pShadowMaterial;
		pShadowMaterial = 0;
	}

	if (pShadowFullScreenMaterial)
	{
		delete pShadowFullScreenMaterial;
		pShadowFullScreenMaterial = 0;
	}
}


// UNWRITTEN: /* static */ qwd128* TPS2Shadow::CreateShaderData(const TPS2Shadow::TShadowAttributes* pMeshAttributes)
// {
//   qwd128* pPacketBase;
//   qwd128* pPacketData;
//   PS2Surface* pDisplayBuffer;
//   PS2SurfaceDesc* pDisplayBufferDesc;
//   _ScreenMatrixData* pViewPort;
//   float fXBoxToPS2Scale;
//   float xaspect;
//   float yaspect;
//   float clip_zz;
//   float clip_wz;
//   TMatrix4x4* pProjMtx;
//   qwd128 clipScales;
//   qwd128 clipZScales;
//   float xScale;
//   float yScale;
//   TMatrix4x4* pScreenMtx;
































































































































// }



// UNWRITTEN: /* static */ void TPS2Shadow::Render(TMMesh* mesh, TVector4* lightPos, TRGBA* shadowColor, unsigned int materialVisibility)
// {
//   TShadowAttributes* pMeshAttributes;



























// }


































// UNWRITTEN: /* static */ void TPS2Shadow::RenderShadowFullScreenEffect()
// {
//   int pwrWidth;
//   int pwrHeight;
//   int numStrips;
//   int uDelta;
//   int uOffset;
//   int uNext;
//   int x;















































































































































































// }


// UNWRITTEN: /* static */ void TPS2Shadow::CreateRenderTargetBuffers()
// {
//   PS2Surface* pBackBuffer;
//   int pwrWidth;
//   int pwrHeight;
//   int numStrips;
//   float xStride;
//   float xOffset;
//   int x;



































































// }


// UNWRITTEN: /* static */ unsigned char TPlatformRenderMaterial::SetShadowMaterial(const TMaterial* material)
// {
//   TMaterialDataCache matCache;
//   TDynamicRenderStates* pRenderStates;
//   unsigned int numStatesPasses;
//   int passIndex;


















































// }
