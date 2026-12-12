// flags: -sdatathreshold 4
// The two 64-bit material cache entries use absolute addresses.
#include "ps2_sfxmanager.h"
#include "PS2_FullScreenWipe.h"
#include "PS2_FullScreenFade.h"
#include "PS2_FullScreenFeedback.h"
#include "PS2_FullScreenCCTV.h"
#include "PS2_FullScreenRadialBlur.h"
#include "PS2_MeshDistortion.h"
#include "PS2_FullScreenRain.h"
#include "PS2_FullScreenBlur.h"
#include "PS2_FullScreenDesaturate.h"
#include "ps2_materialsort.h"
#include "ps2_renderMaterial.h"
#include "PS2_FullScreenHeatHaze.h"
#include "PS2_FullScreenEdgeGlow.h"
#include "PS2_FullScreenPause.h"
#include "PS2_FullScreenDepthBlur.h"
#include "PS2_FullScreenBloom.h"
#include "PS2_FullScreenGloom.h"

#include "ps2_dmahelper.h"
static PS2Surface* s_pStencilTexture;
static bool bPrevFrameWasPaused;
static TMaterial s_weatherExclusion[4];

void SynchroniseUploads(bool wait);
#include "PS2_FullScreenFog.h"
#include "PS2_FullScreenFX.h"
#include "ps2_fullScreenshadow.h"

namespace TSFXManager
{
	TFXRenderSetUp s_fxPreSetUp[] =
	{
		{ 0, 4, 11, RenderBloom },
		{ 0, 5, 11, RenderDepthBlur },
		{ 0, -1, -1, 0 }
	};
	TFXRenderSetUp s_fxPostSetUp[] =
	{
		{ 0, 6, 8, RenderPauseCleanUp },
		{ 0, 6, 14, RenderFeedback },
		{ 0, -1, -1, 0 }
	};
	bool s_bFeedBackObjectsRendered;
	int s_numPreTypes;
	int s_numPostTypes;
}

void TSFXManager::Init()
{
	TFXRenderSetUp* pFxSetUp = s_fxPreSetUp;
	s_numPreTypes = 0;



	while (pFxSetUp->m_materialCategory != -1)
	{
		TMaterial* material = new TMaterial;

		if (material)
		{
			material->m_category = pFxSetUp->m_materialCategory;

			pFxSetUp->m_pMaterial = material;
		}

		++pFxSetUp;
		++s_numPreTypes;
	}


	s_numPostTypes = 0;
	pFxSetUp = s_fxPostSetUp;

	while (pFxSetUp->m_materialCategory != -1)
	{
		TMaterial* material = new TMaterial;

		if (material)
		{
			material->m_category = pFxSetUp->m_materialCategory;

			pFxSetUp->m_pMaterial = material;
		}

		++pFxSetUp;
		++s_numPostTypes;
	}


	s_weatherExclusion[0].m_category = 3;
	s_weatherExclusion[1].m_category = 3;
	s_weatherExclusion[2].m_category = 3;
	s_weatherExclusion[3].m_category = 3;


	TPS2Shadow::Init();
	TPS2MeshDistortion::Init();
	TMaterialSortManager::SetCategoryCallbacks(11, PostFramePreProcess, 0);
	TMaterialSortManager::SetCategoryCallbacks(12, HeatHazePreProcess, HeatHazePostProcess);
	TMaterialSortManager::SetCategoryCallbacks(9, FeedbackPreProcess, FeedbackPostProcess);
	TMaterialSortManager::SetCategoryCallbacks(13, EdgeGlowPreProcess, EdgeGlowPostProcess);
	TMaterialSortManager::SetCategoryCallbacks(8, RenderPreAlphaFog, RenderPostAlphaFog);


	cmnFSFX.Init();

	CreateEffect(pIFSBloom);
	CreateEffect(pIFSFog);
	CreateEffect(pIFSDepthBlur);
	CreateEffect(pIFSHaze);
	CreateEffect(pIFWipe);
	CreateEffect(g_pIFFade);
	CreateEffect(g_pIFFeedback);

	CreateEffect(g_pIFEdgeGlow);
	CreateEffect(g_pIFCCTV);
	CreateEffect(g_pIFPause);
	CreateEffect(g_pIFRadialBlur);
	CreateEffect(g_pIFRain);
	CreateEffect(g_pIFBlur);
	CreateEffect(pIFSGloom);
	CreateEffect(pIFSDesaturate);
}


void TSFXManager::Destroy()
{
	for (unsigned int i = 0; i < s_numPreTypes; ++i)
	{
		if (s_fxPreSetUp[i].m_pMaterial)
		{
			delete s_fxPreSetUp[i].m_pMaterial;

			s_fxPreSetUp[i].m_pMaterial = 0;
		}
	}

	for (unsigned int i = 0; i < s_numPostTypes; ++i)
	{
		if (s_fxPostSetUp[i].m_pMaterial)
		{
			delete s_fxPostSetUp[i].m_pMaterial;

			s_fxPostSetUp[i].m_pMaterial = 0;
		}
	}

	TPS2Shadow::Destroy();

	DeleteEffect(pIFSBloom);
	DeleteEffect(pIFSFog);
	DeleteEffect(pIFSDepthBlur);
	DeleteEffect(pIFSHaze);
	DeleteEffect(pIFWipe);
	DeleteEffect(g_pIFFade);
	DeleteEffect(g_pIFFeedback);

	DeleteEffect(g_pIFEdgeGlow);
	DeleteEffect(g_pIFCCTV);
	DeleteEffect(g_pIFPause);
	DeleteEffect(g_pIFRadialBlur);
	DeleteEffect(g_pIFRain);
	DeleteEffect(g_pIFBlur);
	DeleteEffect(pIFSGloom);
	DeleteEffect(pIFSDesaturate);
}


void TSFXManager::PreRender()
{



	for (unsigned int i = 0; i < s_numPreTypes; ++i)
	{
		if (s_fxPreSetUp[i].m_pCallback)
		{
			TMaterialSortManager::SetMaterial(s_fxPreSetUp[i].m_pMaterial, s_fxPreSetUp[i].m_renderGroup);

			TMaterialSortUnit* unit = TMaterialSortManager::SetMaterial();

			if (unit)
			{
				unit->m_callRenderFunction = s_fxPreSetUp[i].m_pCallback;
				unit->m_MatrixArray = 0;
			}
		}
	}


	cmnFSFX.BeginFrame();
}


void TSFXManager::PostRender()
{



	for (unsigned int i = 0; i < s_numPostTypes; ++i)
	{
		if (s_fxPostSetUp[i].m_pCallback)
		{
			TMaterialSortManager::SetMaterial(s_fxPostSetUp[i].m_pMaterial, s_fxPostSetUp[i].m_renderGroup);

			TMaterialSortUnit* unit = TMaterialSortManager::SetMaterial();

			if (unit)
			{
				unit->m_callRenderFunction = s_fxPostSetUp[i].m_pCallback;
				unit->m_MatrixArray = 0;
			}
		}
	}

	s_bPostFrameFXEnabled = true;
}



void TSFXManager::BeginExclusionRendering()
{
	TMaterialSortManager::SetMaterial(&s_weatherExclusion[0], 11);

	TMaterialSortUnit* unit = TMaterialSortManager::SetMaterial();

	if (unit)
	{
		unit->m_callRenderFunction = RenderWeatherPre;
		unit->m_MatrixArray = 0;
	}
}


void TSFXManager::EndExclusionRendering()
{
	TMaterialSortManager::SetMaterial(&s_weatherExclusion[1], 11);

	TMaterialSortUnit* unit = TMaterialSortManager::SetMaterial();

	if (unit)
	{
		unit->m_callRenderFunction = RenderWeatherPost;
		unit->m_MatrixArray = 0;
	}
}


void TSFXManager::BeginWeatherRendering()
{
	if (!m_bIsRainIndoors)
	{
		TMaterialSortManager::SetMaterial(&s_weatherExclusion[2], 11);

		TMaterialSortUnit* unit = TMaterialSortManager::SetMaterial();

		if (unit)
		{
			unit->m_callRenderFunction = PrepareForWeather;
			unit->m_MatrixArray = 0;
		}
	}
}


void TSFXManager::EndWeatherRendering()
{
	TMaterialSortManager::SetMaterial(&s_weatherExclusion[3], 11);

	TMaterialSortUnit* unit = TMaterialSortManager::SetMaterial();

	if (unit)
	{
		unit->m_callRenderFunction = RenderWeather;
		unit->m_MatrixArray = 0;
	}
}





void TSFXManager::PostFramePreProcess()
{
	pIFSDepthBlur->PrepareForRender();
}


void TSFXManager::HeatHazePreProcess()
{
	if ((pIFSHaze ? pIFSHaze->m_bActive : false))
	{
		pIFSHaze->PrepareForRender();

		TPlatformRenderMaterial::ResetCache();
	}
}


void TSFXManager::HeatHazePostProcess()
{
	if ((pIFSHaze ? pIFSHaze->m_bActive : false))
	{
		pIFSHaze->Render();
		TPlatformRenderMaterial::ResetCache();
	}
}
















void TSFXManager::FeedbackPreProcess() {}

















void TSFXManager::FeedbackPostProcess() {}



void TSFXManager::EdgeGlowPreProcess()
{
	if ((g_pIFEdgeGlow ? g_pIFEdgeGlow->m_bActive : false))
	{
		g_pIFEdgeGlow->PreProcess();
	}
}


void TSFXManager::EdgeGlowPostProcess()
{
	if ((g_pIFEdgeGlow ? g_pIFEdgeGlow->m_bActive : false))
	{
		g_pIFEdgeGlow->Render();
		TPlatformRenderMaterial::ResetCache();
	}
}



void TSFXManager::RenderPauseCleanUp(const TMaterialSortUnit*)
{

	if (bPrevFrameWasPaused && !((g_pIFPause ? g_pIFPause->m_bActive : false)))
	{

		g_pIFPause->Render();

		bPrevFrameWasPaused = false;
	}
}




void TSFXManager::RenderBloom(const TMaterialSortUnit*) // NONMATCHING: needs PS2Surface::SynchroniseUploads in StdMoviePS2.h
{

	SynchroniseUploads(true);



	if ((pIFSBloom ? pIFSBloom->active : false) && !((pIFSGloom ? pIFSGloom->m_bActive : false)))
	{
		pIFSBloom->Render();
	}
}


void TSFXManager::RenderDepthBlur(const TMaterialSortUnit*)
{
	if ((pIFSDepthBlur ? pIFSDepthBlur->m_bActive : false))
	{
		pIFSDepthBlur->Render();
	}
}




void TSFXManager::RenderWeatherPre(const TMaterialSortUnit*) // NONMATCHING: needs PS2Surface::m_desc and SynchroniseUploads in StdMoviePS2.h
{
	s_pStencilTexture = PS2Surface::Create("BLUR FINAL", 0, 0, 10, 30, 640, 480, 0, 0, 0, 0, -1, -1);


	cmnFSFX.dmaMake.Begin(100, "Rainvisibility");

	cmnFSFX.ClearBuffer(s_pStencilTexture, 0, 0, 0, 0, 0);

	cmnFSFX.dmaMake.BeginGSPacked();

	TDMAHelper::Vif1Stream()->WriteGSRegister(0, GS_COLCLAMP);

	cmnFSFX.dmaMake.EndGSPacked();

	cmnFSFX.dmaMake.End();

	SetFrameBuffer(s_pStencilTexture);

	SynchroniseUploads(true);
}


void TSFXManager::RenderWeatherPost(const TMaterialSortUnit*) // NONMATCHING: needs PS2Surface::m_desc and SynchroniseUploads in StdMoviePS2.h
{

	PS2Surface* pDestBuffer = g_display.m_backBuffer.m_pSurface;


	cmnFSFX.dmaMake.Begin(100, "Rainvisibility");

	cmnFSFX.dmaMake.BeginGSPacked();

	TDMAHelper::Vif1Stream()->WriteGSRegister(1, GS_COLCLAMP);

	if (m_bIsRainIndoors)
	{

		TDMAHelper::Vif1Stream()->WriteGSRegister(0x80, GS_TEXA);
	}
	else
	{
		TDMAHelper::Vif1Stream()->WriteGSRegister(0x8000008080UL, GS_TEXA);
	}

	cmnFSFX.dmaMake.EndGSPacked();

	cmnFSFX.BufferCopyScale(s_pStencilTexture, g_display.m_backBuffer.m_pSurface, 128, 128, 128, true, 0x80000000a8UL, false, 0xffffff, 0);

	cmnFSFX.dmaMake.BeginGSPacked();

	TDMAHelper::Vif1Stream()->WriteGSRegister(0x8000000000UL, GS_TEXA);

	cmnFSFX.dmaMake.EndGSPacked();

	cmnFSFX.dmaMake.End();


	s_pStencilTexture->Delete();

	SetFrameBuffer(pDestBuffer);

	SynchroniseUploads(true);

	TPlatformRenderMaterial::ResetCache();
}


void TSFXManager::PrepareForWeather(const TMaterialSortUnit*) // NONMATCHING: needs PS2Surface::SynchroniseUploads in StdMoviePS2.h
{
	cmnFSFX.dmaMake.Begin(100, "Rainvisibility");

	cmnFSFX.ClearBuffer(g_display.m_backBuffer.m_pSurface, 0x00ffffff, 0, 0, 0, 0);

	cmnFSFX.dmaMake.End();

	SynchroniseUploads(true);
}


void TSFXManager::RenderWeather(const TMaterialSortUnit*) // NONMATCHING: needs PS2Surface::SynchroniseUploads in StdMoviePS2.h
{

	SynchroniseUploads(true);


	if (g_pIFRain ? g_pIFRain->m_bActive : false)
	{

		if (m_bIsRainIndoors)
		{
			cmnFSFX.dmaMake.Begin(100, "Rainvisibility");

			cmnFSFX.ClearBuffer(g_display.m_backBuffer.m_pSurface, 0x7fffffff, 0, 0, 0, 0);

			cmnFSFX.dmaMake.End();
		}

		g_pIFRain->Render();
	}

	TPlatformRenderMaterial::ResetCache();
}


void TSFXManager::RenderPreAlphaFog() // NONMATCHING: needs PS2Surface::SynchroniseUploads in StdMoviePS2.h
{
	if (s_bPostFrameFXEnabled)
	{
		if (!s_bFogAlphaObjects)
		{

			SynchroniseUploads(true);

			pIFSFog->PrepareForRender();

			if (pIFSFog ? pIFSFog->m_bActive : false)
			{
				pIFSFog->Render();
			}
		}
	}

	TPlatformRenderMaterial::ResetCache();
}


void TSFXManager::RenderPostAlphaFog() // NONMATCHING: needs PS2Surface::SynchroniseUploads in StdMoviePS2.h
{
	if (s_bPostFrameFXEnabled)
	{
		if (s_bFogAlphaObjects)
		{

			SynchroniseUploads(true);

			pIFSFog->PrepareForRender();

			if (pIFSFog ? pIFSFog->m_bActive : false)
			{
				pIFSFog->Render();
			}
		}
	}

	TPlatformRenderMaterial::ResetCache();
}


void TSFXManager::RenderFeedback(const TMaterialSortUnit*) // NONMATCHING: needs PS2Surface::SynchroniseUploads in StdMoviePS2.h
{
	TPlatformRenderMaterial::ResetCache();


	if (pIFSDesaturate ? pIFSDesaturate->m_bActive : false)
	{
		pIFSDesaturate->Render();
	}

	if ((pIFSGloom ? pIFSGloom->m_bActive : false) && !(pIFSBloom ? pIFSBloom->active : false))
	{
		pIFSGloom->Render();
	}










	SynchroniseUploads(true);

	if (!(g_pIFPause ? g_pIFPause->m_bActive : false))
	{
		if (g_pIFRadialBlur ? g_pIFRadialBlur->m_bActive : false)
		{
			g_pIFRadialBlur->Render();
		}


		if ((g_pIFFade ? g_pIFFade->m_bActive : false) && !s_bFeedBackObjectsRendered)
		{
			g_pIFFade->Render();
		}
		else
		{

			if (g_pIFFeedback ? g_pIFFeedback->m_bActive : false)
			{
				g_pIFFeedback->Render();
			}
		}

		if (pIFWipe ? pIFWipe->m_bActive : false)
		{
			pIFWipe->Render();
		}


		if (g_pIFCCTV ? g_pIFCCTV->m_bActive : false)
		{
			g_pIFCCTV->Render();
		}


		bPrevFrameWasPaused = false;
	}
	else
	{
		bPrevFrameWasPaused = true;
		g_pIFPause->Render();
	}

	g_pIFBlur->Render();
	s_bFeedBackObjectsRendered = false;




	SynchroniseUploads(true);
}
