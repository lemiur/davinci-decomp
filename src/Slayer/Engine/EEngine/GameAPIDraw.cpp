// GameAPIDraw.cpp -- game drawing, screen effects and weather
#include "GameAPIImplement.h"
#include "EngineMain.h"
#include "GameAPIRender.h"

















bool TIF_EngineAPI_Implement::Draw_QueryResolution(int* pDstWidth, int* pDstHeight, int* pBitDepth)
{
	*pDstWidth = gI->GetRender()->pState->width;
	*pDstHeight = gI->GetRender()->pState->height;
	if (pBitDepth)
	{
		if (!gI->GetRender()->pState->isFullScreen)
			*pBitDepth = gI->GetRender()->pInfo->pWindowVideoMode->bpp;
		else
			*pBitDepth = gI->GetRender()->pInfo->datVideoMode[gI->GetRender()->pState->idxFullScreen].bpp;
	}
	return true;
}
bool TIF_EngineAPI_Implement::Draw_Rectangle(const TRectangle& rect, bool fill, const TRGBA& color, bool alphaBlend) // NONMATCHING: needs direct color channels in StdColor.h
{
	gI->pRenderExt->Draw2D_Rectangle(&rect, fill, color, alphaBlend, 0.0f, true);
	return true;
}

float TIF_EngineAPI_Implement::Draw_TextGetDesiredScaleX(int desiredCharWidth)
{
	return gI->pRenderExt ? gI->pRenderExt->Font_GetDesiredScaleX(0, desiredCharWidth) : 0.0f;
}
float TIF_EngineAPI_Implement::Draw_TextGetDesiredScaleY(int desiredCharHeight)
{
	return gI->pRenderExt ? gI->pRenderExt->Font_GetDesiredScaleY(0, desiredCharHeight) : 0.0f;
}
float TIF_EngineAPI_Implement::Draw_TextGetHeight(float scaleY)
{
	return gI->pRenderExt ? gI->pRenderExt->Font_GetHeight(0, scaleY) : 0.0f;
}




float TIF_EngineAPI_Implement::Draw_TextGetStringWidth(const unsigned char* szStr, float scaleX)
{
	return gI->pRenderExt ? gI->pRenderExt->Font_GetStringWidth(0, szStr, scaleX) : 0.0f;
}
float TIF_EngineAPI_Implement::Draw_ASCIITextGetStringWidth(const char* szStr, float scaleX)
{
	return gI->pRenderExt ? gI->pRenderExt->Font_GetASCIIStringWidth(0, szStr, scaleX) : 0.0f;
}




bool TIF_EngineAPI_Implement::Draw_Text(float x, float y, const unsigned char* szStr, TColor color, float scaleX, float scaleY, float angle) // NONMATCHING: needs TColor copy constructor in StdColor.h
{
	return gI->pRenderExt && gI->pRenderExt->Font_DrawString(x, y, szStr, color, scaleX, scaleY, -1, angle);
}




bool TIF_EngineAPI_Implement::Draw_TextArray(float x, float y, float yDelta, const unsigned char** szStr, int nString, TColor color, float scaleX, float scaleY) // NONMATCHING: needs TColor copy constructor in StdColor.h
{
	return gI->pRenderExt && gI->pRenderExt->Font_DrawStringList(x, y, yDelta, szStr, nString, color, scaleX, scaleY, -1);
}
bool TIF_EngineAPI_Implement::Draw_ASCIIText(float x, float y, const char* szStr, TColor color, float scaleX, float scaleY, float angle) // NONMATCHING: needs TColor copy constructor in StdColor.h
{
	return gI->pRenderExt && gI->pRenderExt->Font_DrawASCIIString(x, y, szStr, color, scaleX, scaleY, -1, angle);
}
bool TIF_EngineAPI_Implement::Draw_ASCIITextArray(float x, float y, float yDelta, const char** szStr, int nString, TColor color, float scaleX, float scaleY) // NONMATCHING: needs TColor copy constructor in StdColor.h
{
	return gI->pRenderExt && gI->pRenderExt->Font_DrawASCIIStringList(x, y, yDelta, szStr, nString, color, scaleX, scaleY, -1);
}






















bool TIF_EngineAPI_Implement::DrawTarget_Set(int) { return false; }




bool TIF_EngineAPI_Implement::DrawTarget_Swap() { return true; }




bool TIF_EngineAPI_Implement::DrawTarget_Cleanup() { return true; }




















void TIF_EngineAPI_Implement::Draw_PS2_SetAntiAliasing(bool b) { gI->pRender->PS2_SetAntiAliasing(b); }


















void TIF_EngineAPI_Implement::Draw_FullScreenEfxBegin() {}






void TIF_EngineAPI_Implement::Draw_FullScreenEfxEnd() {}






void TIF_EngineAPI_Implement::Draw_SetBloomEnable(bool isEnabled) { gI->pRender->SetBloomEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetBloomParams(float red, float green, float blue, float thresholdCutOff, unsigned char bloomScale) { gI->pRender->SetBloomParams(red, green, blue, thresholdCutOff, bloomScale); }




void TIF_EngineAPI_Implement::Draw_SetBloomType(int bloomType) { gI->pRender->SetBloomType(bloomType); }




void TIF_EngineAPI_Implement::Draw_Bloom_UnderInterface() { gI->pRender->Buffer_Bloom(); }




void TIF_EngineAPI_Implement::Draw_ObjectGlow_UnderInterface() { gI->pRender->Buffer_ObjectGlow(); }







void TIF_EngineAPI_Implement::Draw_SetDepthBlurEnable(bool isEnabled) { gI->pRender->SetDepthBlurEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetDepthBlurParams(int blurFlags, float fadeNear, float fadeFar, float power) { gI->pRender->SetDepthBlurParams(blurFlags, fadeNear, fadeFar, power); }




void TIF_EngineAPI_Implement::Draw_FocusBlur_UnderInterface() { gI->pRender->Buffer_FocusBlur(); }




void TIF_EngineAPI_Implement::Draw_ObjectFeedback_UnderInterface() { gI->pRender->Buffer_ObjectFeedback(); }




void TIF_EngineAPI_Implement::Draw_Fade_UnderInterface() { gI->pRender->Buffer_Fade(); }




void TIF_EngineAPI_Implement::Draw_PauseBlur_UnderInterface() { gI->pRender->Buffer_PauseBlur(255, 255, 255); }




void TIF_EngineAPI_Implement::Draw_Blur_UnderInterface() { gI->pRender->Buffer_Blur(); }



void TIF_EngineAPI_Implement::Draw_ScreenDistortionMeshes()
{
	TPlatformRenderData::RenderCachedScreenDistortionMeshes();
}

void TIF_EngineAPI_Implement::Draw_HeatHazeMeshes()
{
	TPlatformRenderData::RenderCachedHeatHazeMeshes();
}






void TIF_EngineAPI_Implement::Draw_SetHeatHazeEnable(bool isEnabled) { gI->pRender->SetHeatHazeEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetHeatHazeParams(float amplitudeX, float amplitudeY, float displacement, float tickScale, float velocityX, float velocityY) { gI->pRender->SetHeatHazeParams(amplitudeX, amplitudeY, displacement, tickScale, velocityX, velocityY); }







void TIF_EngineAPI_Implement::Draw_SetFoggingEnable(bool isEnabled) { gI->pRender->SetFoggingEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetFoggingParams(float nearDistance, float farDistance, float red, float green, float blue, float fogDensity, bool bIncludeAlpha, bool bIncludeFarthest, void* hTexture) { gI->pRender->SetFoggingParams(nearDistance, farDistance, red, green, blue, fogDensity, bIncludeAlpha, bIncludeFarthest, hTexture); }







void TIF_EngineAPI_Implement::Draw_SetWipeEnable(bool isEnabled) { gI->pRender->SetWipeEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetWipeParams(int direction, float durationSeconds) { gI->pRender->SetWipeParams(direction, durationSeconds); }







void TIF_EngineAPI_Implement::Draw_SetXFadeEnable(bool isEnabled) { gI->pRender->SetXFadeEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetXFadeParams(float durationSeconds) { gI->pRender->SetXFadeParams(durationSeconds); }







void TIF_EngineAPI_Implement::Draw_SetFeedbackEnable(bool isEnabled) { gI->pRender->SetFeedbackEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetFeedbackParams(float scale) { gI->pRender->SetFeedbackParams(scale); }







void TIF_EngineAPI_Implement::Draw_SetLocalFeedbackEnable(bool isEnabled) { gI->pRender->SetLocalFeedbackEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetLocalFeedbackState(bool on) { gI->pRender->State_SetVar(RENDER_LOCAL_FEEDBACK, on); }




void TIF_EngineAPI_Implement::Draw_SetLocalFeedbackParams(float fbScale, float red, float green, float blue, float zoomx, float zoomy, float offsetx, float offsety) { gI->pRender->SetLocalFeedbackParams(fbScale, red, green, blue, zoomx, zoomy, offsetx, offsety); }







void TIF_EngineAPI_Implement::Draw_SetObjectGlowEnable(bool isEnabled) { gI->pRender->SetObjectGlowEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetObjectGlowState(bool on) { gI->pRender->State_SetVar(RENDER_OBJECT_GLOW, on); }




void TIF_EngineAPI_Implement::Draw_SetObjectGlowParams(float red, float green, float blue) { gI->pRender->SetObjectGlowParams(red, green, blue); }







void TIF_EngineAPI_Implement::Draw_SetCCTVEnable(bool isEnabled) { gI->pRender->SetCCTVEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetCCTVParams(float noiseScale, float barScale, float barSpeed) { gI->pRender->SetCCTVParams(noiseScale, barScale, barSpeed); }


void TIF_EngineAPI_Implement::Draw_SetCCTVTextures(void* pNoiseTexture, void* pBarsTexture)
{
	void* noise = TETexture::GetMipmap(pNoiseTexture);
	void* bars = TETexture::GetMipmap(pBarsTexture);

	gI->pRender->SetCCTVTextures(noise, bars);
}










void TIF_EngineAPI_Implement::Draw_Draw2ndPass() {}







void TIF_EngineAPI_Implement::Draw_CCTV_UnderInterface() { gI->pRender->Buffer_CCTVDraw(); }







void TIF_EngineAPI_Implement::Draw_PauseFXCaptureScreen() { gI->pRender->PauseFXCaptureScreen(); }




void TIF_EngineAPI_Implement::Draw_PauseFXReleaseScreen() { gI->pRender->PauseFXReleaseScreen(); }




void TIF_EngineAPI_Implement::Draw_PauseFXBlendScreen(float blendVal) { gI->pRender->PauseFXBlendScreen(blendVal); }







void TIF_EngineAPI_Implement::Draw_SetStillBlurEnable(bool isEnabled) { gI->pRender->SetStillBlurEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetStillBlurParams(float xZoom, float yZoom) { gI->pRender->SetStillBlurParams(xZoom, yZoom); }






void TIF_EngineAPI_Implement::Draw_SetStillBlurTexture(void* pBlurTexture) { gI->pRender->SetStillBlurTexture(TETexture::GetMipmap(pBlurTexture)); }







void TIF_EngineAPI_Implement::Draw_SetBlurEnable(bool isEnabled) { gI->pRender->SetBlurEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetBlurParams(float red, float green, float blue, float blendAmount) { gI->pRender->SetBlurParams(red, green, blue, blendAmount); }







void TIF_EngineAPI_Implement::Draw_SetDesaturateEnable(bool isEnabled) { gI->pRender->SetDesaturateEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetDesaturateParams(unsigned int cutOffType, float hiCutOff, const TRGBA& hiTint, float loCutOff, const TRGBA& loTint) { gI->pRender->SetDesaturateParams(cutOffType, hiCutOff, hiTint, loCutOff, loTint); }







void TIF_EngineAPI_Implement::Draw_SetGloomEnable(bool isEnabled) { gI->pRender->SetGloomEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetGloomParams(float fadeNear, float fadeFar, float red, float green, float blue, float density) { gI->pRender->SetGloomParams(fadeNear, fadeFar, red, green, blue, density); }










void TIF_EngineAPI_Implement::Draw_SetRainSheetEnable(bool isEnabled) { gI->pRender->SetRainSheetEnable(isEnabled); }




void TIF_EngineAPI_Implement::Draw_SetRainSheetView(bool bFromIndoors) { gI->pRender->SetRainSheetView(bFromIndoors); }




void TIF_EngineAPI_Implement::Draw_SetRainSheetParams(const TVector& windDir, float windSpeed, float density) { gI->pRender->SetRainSheetParams(windDir, windSpeed, density); }






void TIF_EngineAPI_Implement::Draw_SetRainSheetTexture(void* hRainTexture) { gI->pRender->SetRainSheetTexture(TETexture::GetMipmap(hRainTexture)); }




void TIF_EngineAPI_Implement::SetRenderMaterial(TMaterial* material, int category) { gI->pRender->SetRenderMaterial(material, category); }




TMaterial* TIF_EngineAPI_Implement::GetDefaultMaterial(unsigned int type) { return gI->pRender->GetDefaultMaterial(static_cast<EDefaultMaterial>(type)); }




void TIF_EngineAPI_Implement::ValidateDescriptor(TMaterialDescriptor* pDesc) { gI->pRender->ValidateDescriptor(pDesc, false); }



void TIF_EngineAPI_Implement::Scene_InitWeather(char* snow_texture, char* rain_texture, char* rain_sheet, char* splash_texture, char* fog_texture)
{
	gSceneMgrPtr->Init(snow_texture, rain_texture, rain_sheet, splash_texture, fog_texture);
}
void TIF_EngineAPI_Implement::Scene_UpdateWeather(float elapseTime, const TMatrix4& cameraMatrix)
{
	gSceneMgrPtr->Tick(elapseTime, cameraMatrix);
}
void TIF_EngineAPI_Implement::Scene_RenderWeather(const TMatrix4& cameraMatrix)
{
	gSceneMgrPtr->Render(cameraMatrix);
}
void TIF_EngineAPI_Implement::Scene_EnableWeather(unsigned int type, bool enable, bool enableFog, bool forceChange)
{
	gSceneMgrPtr->Enable(type, enable, enableFog, forceChange);
}
void TIF_EngineAPI_Implement::Scene_SetWeatherIntensity(float intensityMin, float changeTimeMin, float changeTimeMax, float intensityScalar)
{
	gSceneMgrPtr->SetIntensity(intensityMin, changeTimeMin, changeTimeMax, intensityScalar);
}
void TIF_EngineAPI_Implement::Scene_SetWeatherWind(float windDirInDegrees, float windMagnitude, float windChangeMinInSecond, float windChangeMaxInSecond)
{
	gSceneMgrPtr->m_windMgr.SetWind(windDirInDegrees, windMagnitude, windChangeMinInSecond, windChangeMaxInSecond);
}
void TIF_EngineAPI_Implement::Scene_SetWeatherFogIntensity(float intensity)
{
	gSceneMgrPtr->m_fog.m_intensity = intensity;
}



void TIF_EngineAPI_Implement::Scene_SetWeatherCenter(TVector&) {}
void* TIF_EngineAPI_Implement::Scene_GetWeatherStats()
{
	return &gSceneMgrPtr->m_Stats;
}

void TIF_EngineAPI_Implement::Scene_AddProjector(TProjectorLight* projector)
{
	gSceneProjectorMgrPtr->AddProjector(projector);
}

void TIF_EngineAPI_Implement::Scene_RemoveProjector(TProjectorLight* projector)
{
	gSceneProjectorMgrPtr->RemoveProjector(projector);
}

void TIF_EngineAPI_Implement::Scene_UpdateProjectors(const TMatrix4& cameraMatrix) // NONMATCHING: projector count test line starts at the manager load
{
	if (gSceneProjectorMgrPtr->HasProjectors()) gSceneProjectorMgrPtr->Tick(cameraMatrix);
}

bool TIF_EngineAPI_Implement::Scene_GetProjector(unsigned int& projectorMask, TVector& center, float radius, int iSector, TProjectorLightCache* pStaticMask) // NONMATCHING: projector count test line starts at the manager load
{
	if (gSceneProjectorMgrPtr->HasProjectors())
		return gSceneProjectorMgrPtr->GetProjector(projectorMask, center, radius, iSector, pStaticMask);

	return false;
}


TProjectorLight* TIF_EngineAPI_Implement::Scene_GetLight(unsigned int projectorMask) // NONMATCHING: projector count test line starts at the manager load
{
	if (gSceneProjectorMgrPtr->HasProjectors())
		return gSceneProjectorMgrPtr->GetLight(projectorMask);

	return 0;
}


bool TIF_EngineAPI_Implement::Scene_SetProjector(unsigned int projectorMask) // NONMATCHING: projector and renderer calls emitted in reverse order
{
	if (gSceneProjectorMgrPtr->HasProjectors())
	{
		if (projectorMask)
			return gSceneProjectorMgrPtr->SetProjector(projectorMask);
		return gI->GetRender()->SetProjectorLights(0);

	}
	return false;


}



bool TIF_EngineAPI_Implement::Scene_IsProjectorActive()
{
	return gSceneProjectorMgrPtr->HasProjectors();
}
