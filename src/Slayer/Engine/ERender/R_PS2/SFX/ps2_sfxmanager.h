#ifndef PS2_SFXMANAGER_H
#define PS2_SFXMANAGER_H

#include "ps2lib_renderstates.h"
#include "ps2lib_viewport.h"
#include "StdMoviePS2.h"

enum { GS_COLCLAMP = 0x46, GS_TEXA = 0x3b };
unsigned int SurfacePixelType(const PS2Surface* texture);
inline void SetFrameBuffer(PS2Surface* texture)
{
	int address = *texture->m_ppVRAMMem ? (*texture->m_ppVRAMMem)->m_address : -1;
	int width = SurfaceWidthField(texture) + 1;
	IRenderState::s_pGlobalStates->SetState(0, (unsigned long)(address >> 5) |
		((unsigned long)(width >> 6) << 16) | ((unsigned long)SurfacePixelType(texture) << 24));
}

class TMaterialSortUnit;
class TMaterial;

class PS2FSHaze;
class PS2FSEdgeGlow;
class PS2FSPause;
class PS2FSDepthBlur;
class PS2FSBloom;
class PS2FSGloom;

extern PS2FSHaze* pIFSHaze;
extern PS2FSEdgeGlow* g_pIFEdgeGlow;
extern PS2FSPause* g_pIFPause;
extern PS2FSDepthBlur* pIFSDepthBlur;
extern PS2FSBloom* pIFSBloom;
extern PS2FSGloom* pIFSGloom;

class PS2FSFog;
extern PS2FSFog* pIFSFog;

class PS2FSWipe;
extern PS2FSWipe* pIFWipe;

class PS2FSFade;
extern PS2FSFade* g_pIFFade;

class PS2FSFeedback;
extern PS2FSFeedback* g_pIFFeedback;

class PS2FSCCTV;
extern PS2FSCCTV* g_pIFCCTV;

class PS2FSRadialBlur;
extern PS2FSRadialBlur* g_pIFRadialBlur;

class PS2FSRain;
extern PS2FSRain* g_pIFRain;

class PS2FSBlur;
extern PS2FSBlur* g_pIFBlur;

class PS2FSDesaturate;
extern PS2FSDesaturate* pIFSDesaturate;

struct TFXRenderSetUp
{
	TMaterial* m_pMaterial;
	int m_materialCategory;
	unsigned int m_renderGroup;
	void (*m_pCallback)(const TMaterialSortUnit*);
};

namespace TSFXManager
{
	extern bool m_bIsRainIndoors;
	extern bool s_bFogAlphaObjects;
	extern bool s_bPostFrameFXEnabled;
	template<class T>
	inline void CreateEffect(T*& effect)
	{
		if (!effect)
			effect = new T;
	}

	template<class T>
	inline void DeleteEffect(T*& effect)
	{
		if (effect)
			delete effect;
		effect = 0;
	}

	void Init();
	void Destroy();
	void PreRender();
	void PostRender();
	void BeginExclusionRendering();
	void EndExclusionRendering();
	void BeginWeatherRendering();
	void EndWeatherRendering();
	void PostFramePreProcess();
	void HeatHazePreProcess();
	void HeatHazePostProcess();
	void FeedbackPreProcess();
	void FeedbackPostProcess();
	void EdgeGlowPreProcess();
	void EdgeGlowPostProcess();
	void RenderPauseCleanUp(const TMaterialSortUnit*);
	void RenderBloom(const TMaterialSortUnit*);
	void RenderDepthBlur(const TMaterialSortUnit*);
	void RenderWeatherPre(const TMaterialSortUnit*);
	void RenderWeatherPost(const TMaterialSortUnit*);
	void PrepareForWeather(const TMaterialSortUnit*);
	void RenderWeather(const TMaterialSortUnit*);
	void RenderPreAlphaFog();
	void RenderPostAlphaFog();
	void RenderFeedback(const TMaterialSortUnit*);
}

#endif
