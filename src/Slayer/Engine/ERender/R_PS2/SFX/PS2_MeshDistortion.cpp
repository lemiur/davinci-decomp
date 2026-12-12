#include "PS2_MeshDistortion.h"
#include "ps2_materialsort.h"
#include "PS2_FullScreenFX.h"
#include "ps2lib_simpleCache.h"
#include "StdMoviePS2.h"

PS2Surface* TPS2MeshDistortion::s_pFXTexture;

PS2SimpleCacheManager* GetSurfaceVRAMManager();
void SynchroniseUploads(bool wait);






void TPS2MeshDistortion::Init()
{
	s_pFXTexture = 0;

	TMaterialSortManager::SetCategoryCallbacks(10, PreProcess, PostProcess);
}



void TPS2MeshDistortion::PreProcess() // NONMATCHING: needs PS2Surface::s_pVRAMManager and SynchroniseUploads in StdMoviePS2.h
{
	PS2Surface* pBackBuffer = g_display.m_backBuffer.m_pSurface;


	GetSurfaceVRAMManager()->Invalidate();


	s_pFXTexture = PS2Surface::Create("FXTEXTURE", 0, 0, 0, 30, 512, 256, 0, 0, 0, 0, -1, -1);


	cmnFSFX.dmaMake.Begin(100, "FxCpy");

	cmnFSFX.BufferCopyScale(pBackBuffer, s_pFXTexture, 128, 128, 128, false, 0x80000000a8UL, false, 0, 0);

	cmnFSFX.dmaMake.End();

	SynchroniseUploads(true);
}


void TPS2MeshDistortion::PostProcess() // NONMATCHING: needs PS2Surface::SynchroniseUploads in StdMoviePS2.h
{
	s_pFXTexture->Delete();
	s_pFXTexture = 0;


	SynchroniseUploads(true);
}



// UNWRITTEN: /* static */ void TPlatformRenderMaterial::SetMaterialDistortion(const TMaterialSortUnit* pRenderUnit, const TRGBA&, bool setAttribute, bool bDeferredFlush, bool)
// {
//   TMaterial* pMaterial;
//   TMaterialDescriptorData* pDescriptor;
//   TMaterialDescriptor* pCPDescriptor;
//   TMaterialDataCache matCache;
//   PS2Surface* pTexture;
//   TDynamicRenderStates* pRenderStates;
//   TLayer* pTextureStage;
//   unsigned int depthWriteOverride;
//   unsigned int numStatesPasses;
//   int passIndex;
//   TVector2 distortionScale;













































// }
