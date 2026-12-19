#ifndef GAMEAPIIMPLEMENT_H
#define GAMEAPIIMPLEMENT_H

#include "GameAPI.h"
#include "StdString.h"
#include "StdMathMatrix.h"
#include "EGlobalInterfaceTexture.h"
class TRenderMatrix
{
public:
	TMatrix4 forward;
	TMatrix4 inverse;
};

namespace localization { class TText; }
#include "GameAPIRender.h"
#include "StdGlobalLocalizedText.hpp"
#include "StdMathPlane.h"
#include "StdFileName.h"

#include "eparticlesynthImplement.h"






bool Image_TGA_Save(const TFileName& outPath, unsigned int* data, int width, int height, bool);
// The clip plane array releases storage without an element walk at 004cea00.
namespace opt
{
	template <> struct IsPOD<TPlane> { static const bool value = true; };
}













































































class TAsyncLoadNode;
class TByPassTextureTracker;
class TTextureImplementation : public TTextureInterface
{
public:
	TTextureImplementation();
	virtual ~TTextureImplementation();

	virtual bool IsAsyncStreaming() const { return m_pAsyncTextureList != 0; }
	virtual void Cache_Loose_Asynchronous(const TFileName& name, void (*callback)(void*, int, int, void*), void* pCallbackData);
	virtual void Tick();
	virtual void* Cache(const TFileName& name, int* pGetWidth, int* pGetHeight, bool bLogErrors, bool ignoreResourceManager, bool useDefaultImageIfMissing);
	virtual void* ImageToTexture(TImage* pImage);
	virtual bool Uncache(void* texture);
	virtual bool Draw2D(const TVector& screenSpaceUL, const TVector& screenSpaceLR, void* texture, TRGBA color, bool setZBuffer, bool, float u1, float v1, float u2, float v2, bool addBlendMode);
	virtual bool Draw2D(const TTextureVertexInfo& aVertexInfo, void* texture, TRGBA color, bool setZBuffer, bool, bool addBlendMode, const TTextureVertexInfo* (*callback)(void*), void* pUserData, unsigned int numCallBackQuad);
	virtual bool Draw3D(const TVector& center, float width, float height, void* texture, TRGBA color, float u1, float v1, float u2, float v2);
	virtual TImage* AccessData(void* texture);
	virtual int GetCropWidth(void* texture);
	virtual TTextureMaterialType GetMaterialType(void* handle);
	virtual int GetFrameCount(void* handle);
	virtual void BorrowBumpMap(void*, void*);



	virtual void GetAllTextures(TArray<void*>& dOutput) { dOutput = m_dHandle; }

	TArray<void*> m_dHandle;
	TArray<void*> m_dBypassed;
	TArray<TByPassTextureTracker*> m_cachedTextures;
	TAsyncLoadNode* m_pAsyncTextureList;
};








class TIF_EngineAPI_Implement : public TIF_EngineAPI
{
public:
	TIF_EngineAPI_Implement();
	bool CacheScene(const TFileName& name, void* pAppData, TGameSceneInfo& info);
	static void ReadScriptArchiveInfo(TMeshWorld* pWorldSoFar, TArchiveReadFile& archive, void* pAppData);
	static void Context_DebugRenderUnloadedMesh(const TMatrix4* dMatrix, int nMatrix, TMeshModel*);
	static void DisplayOnscreenText(localization::TText string, const TRGBA& color, int x, int y, float scale);





















	virtual ~TIF_EngineAPI_Implement();
	virtual TString* SysInfo_GetString(unsigned int);
	virtual bool SysInfo_Video(TArray<TShowVideoMode>& dList, bool* pSupportWindow);
	virtual bool SysInfo_IsWindowMode();
	virtual bool Sys_DriverStats(bool mode);
	virtual bool Sys_PasteToClipboard(const TString& text);
	virtual bool Sys_PlatformMapLoad(TArray<TString>& dParam, TArray<TString>& dRemoveParam);
	virtual bool Sys_PlatformAttractMode(bool (*)(void), bool);
	virtual bool Sys_PlayMovie(const TString& strMovie, bool (*)(void), bool, bool, bool);
	virtual bool Sys_KillMovie();
	virtual bool Sys_PrecacheMovie(const TString&);
	virtual bool Sys_DoesPlatformReboot();
	virtual bool Sys_SetFullScreen(int index);
	virtual bool Sys_SetWindow(int width, int height);
	virtual bool Sys_BeginCriticalMemory();
	virtual bool Sys_QueryLightingStats(TString& desc);
	virtual void Sys_Quit();
	virtual bool Sys_GetMemory(int& bytesAllocated, int& bytesAvailable);
	virtual bool Sys_UpdateParams(const TString& additionalParams);
	virtual bool Sys_SetPanicCondition(const TString& message);
	virtual bool Sys_FastDynamicLighting();
	virtual bool Sys_ToggleBumpmapping();
	virtual bool Sys_ToggleTexelDensityIndicator();
	virtual bool Sys_PlayMovie(const TFileName& movieFile, bool, bool, TMovieCallbacks* pCallback);
	virtual bool Sys_StopMovie();
	virtual bool Sys_IsMoviePlaying();
	virtual bool Sys_IsMovieInSetup();
	virtual bool Sys_SetupBackgroundMovie(const TFileName&, int, int, int, int, bool, bool);
	virtual bool Sys_UpdateBackgroundMovie(float);
	virtual void Sys_SetMovieVolume(float volume);
	virtual bool Context_RenderPrimSphere(const TMatrix4& matrix, float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer);
	virtual bool Context_RenderPrimBox(const TMatrix4& matrix, float dx, float dy, float dz, const TRGBA& color, bool wireframe, bool ignoreZbuffer);
	virtual bool Context_RenderPrimCylinder(const TMatrix4& matrix, float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, bool backfaceCulling);
	virtual bool Context_RenderPrimLine(const TMatrix4&, const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer);
	virtual bool Context_RenderPrimList(const TMatrix4& matrix, TArray<TVector>& dPoint, unsigned int type, const TRGBA& color, bool screenspace, bool ignoreZbuffer);
	virtual void Context_PushZBias(int value);
	virtual void Context_PopZBias();
	virtual void Context_SetZBias(int value);
	virtual bool Context_SetViewport(const TRectangle* rectangle);
	virtual bool Context_ClearDepthRect(const TRectangle& screenRect);
	virtual bool Context_FrameBegin(bool clearBuffer, TRGBA* pClearColor);
	virtual bool Context_FrameEnd(bool show, int);
	virtual bool Context_InterruptFrameEnd(bool show, int);
	virtual bool Context_BufferClear(bool backBuffer, bool depthBuffer, TRGBA* pClearColor);
	virtual bool Context_SetCamera(const TMatrix4& matrix, unsigned int flags);
	virtual bool Context_SetProjectionType(TCamProjType projType);
	virtual bool Context_PushDepthWrite(bool enabled);
	virtual bool Context_PopDepthWrite();
	virtual void Context_DirtyParticleSynthContext();
	virtual bool Context_SectorRender(int idx, unsigned int flags, bool renderOpaques, bool renderAlphas, bool renderShadowReceiver);
	virtual bool Context_Render(int brushIndex, const TMatrix4& matrix, unsigned int flags, const TRGBA& color, const TLightingDesc*);
	virtual bool Context_ShadowRender(TMeshModelInterface* obj, const TVector& shadowLocation, const TVector& objectCenter, float objRadius, bool fStencilShadows, bool renderVolumes, bool renderWireframe);
	virtual bool Context_IsBrushLoaded(int brushHandle);
	virtual bool Context_SimpleShadowRender(TMeshModelInterface*, const TMatrix4&, bool);
	virtual bool Context_ShadowFade(bool, float);
	void DrawScreenFilter(const TRGBA& color);
	virtual bool Context_DrawScreenFilter(const TRGBA& color, bool waitTillEndOfFrame, bool noOverlap);
	virtual bool Context_FlushFilters();
	virtual bool Context_DrawReflectionOverlay(int, int);
	virtual bool Context_PushClippingPlane(int idx, const TPlane* pData);
	virtual bool Context_PopClippingPlane(int idx);
	virtual bool Context_PushBias(int value);
	virtual bool Context_PopBias();
	virtual bool Context_BeginSimpleShadowRendering();
	virtual void Context_EndSimpleShadowRendering(float);
	virtual bool Context_BeginShadowRendering();
	virtual void Context_EndShadowRendering(float);
	virtual bool Context_SetFogScale(float scale);
	virtual bool Context_SetSectorStatus(TSectorStatus* pData);
	virtual bool Context_EnablePortal(int id, bool enabled);
	virtual bool Context_GetViewParams(TContextViewInfo* infoStorage);
	virtual bool Context_ViewParams(TContextViewInfo& info);
	virtual bool Context_GetProfileInfo(TProfileSystem* pDst);
	virtual bool Context_ScreenCapture(const TString&, bool, bool, int);
	virtual bool Context_WorldToScreen(TVector2& dst, const TVector& position);
	virtual bool Context_ScreenToWorld(TVector& world, const TVector2& screen, bool clipNearDepth, float depth);
	virtual bool Context_FreeSectorStatus(TSectorStatus* pStatus);
	virtual TSectorStatus* Context_GetReflectionVisible(TSectorStatus* pStatus, TReflectionInfo* pRefInfo);
	virtual TArray<TSectorStatus*>* Context_GetSectorInfo(int fromSector);
	virtual TArray<TSectorStatus*>* Context_GetSectorInfo(TSectorStatus* pInitialCondition);
	virtual void Context_FreeSectorInfo(TArray<TSectorStatus*>* dStatus);
	virtual unsigned int Context_ClipSphere(const TVector& center, float radius);
	virtual unsigned int Context_ClipBoundingBox(const TBoundBox& box);
	virtual bool Context_TexturesContainAlpha(int);
	virtual TOctTreeNode* Context_GetSectorOctTree(unsigned int sectorId);
	virtual void Context_ResetOctTreeVisibility();
	virtual TCollisionInterface* Collision_QueryFromScene(int persistentBrushHandle);
	virtual bool Draw_QueryResolution(int* pDstWidth, int* pDstHeight, int* pBitDepth);
	virtual bool Draw_Rectangle(const TRectangle& rect, bool fill, const TRGBA& color, bool alphaBlend);
	virtual float Draw_TextGetDesiredScaleX(int desiredCharWidth);
	virtual float Draw_TextGetDesiredScaleY(int desiredCharHeight);
	virtual float Draw_TextGetHeight(float scaleY);
	virtual float Draw_TextGetStringWidth(const unsigned char* szStr, float scaleX);
	virtual bool Draw_Text(float x, float y, const unsigned char* szStr, TColor color, float scaleX, float scaleY, float angle);
	virtual bool Draw_TextArray(float x, float y, float yDelta, const unsigned char** szStr, int nString, TColor color, float scaleX, float scaleY);
	virtual float Draw_ASCIITextGetStringWidth(const char* szStr, float scaleX);
	virtual bool Draw_ASCIIText(float x, float y, const char* szStr, TColor color, float scaleX, float scaleY, float angle);
	virtual bool Draw_ASCIITextArray(float x, float y, float yDelta, const char** szStr, int nString, TColor color, float scaleX, float scaleY);
	virtual TPolyRenderer_Implement* Draw_CreatePolyRenderer();
	virtual void Draw_DeletePolyRenderer(TPolyRenderer_Implement* pPR);
	virtual void Draw_PS2_SetAntiAliasing(bool b);
	virtual void Draw_Bloom_UnderInterface();
	virtual void Draw_ObjectGlow_UnderInterface();
	virtual void Draw_ObjectFeedback_UnderInterface();
	virtual void Draw_FocusBlur_UnderInterface();
	virtual void Draw_Fade_UnderInterface();
	virtual void Draw_PauseBlur_UnderInterface();
	virtual void Draw_Blur_UnderInterface();
	virtual void Draw_ScreenDistortionMeshes();
	virtual void Draw_HeatHazeMeshes();
	virtual void Draw_Draw2ndPass();
	virtual void Draw_CCTV_UnderInterface();
	virtual void Scene_UpdateRenderFlags(unsigned int flags);
	virtual bool Scene_Begin(const TFileName& filename, TGameSceneInfo& info, TSceneResourceLoadData* pData);
	virtual bool Scene_End();
	virtual bool Scene_RenderAll(const TMatrix4& matrix, unsigned int flags);
	virtual TModelSpec* Scene_GetMeshSpec(int);
	virtual bool Scene_SetFogMode(float farClip, const TFogMode* pInfo);
	virtual int Scene_QuerySectorCount();
	virtual bool Scene_LightCreateModify(TLightDescriptor* pDesc);
	virtual bool Scene_LightDelete(TLightDescriptor* pDesc);
	virtual bool Scene_MoverModified(unsigned int&, bool&, const TMatrix4x4*, const TMatrix4*);
	virtual TBoundBox* Scene_GetSectorBounds(int iSectorID);
	virtual TString Scene_MoverInfo(unsigned int&, bool&);
	virtual bool Scene_MoverGetBoundSphere(int brushHandle, TVector& center, float& radius, const TMatrix4& matrix);
	virtual void Scene_QuerySegmentation(int& totalSector, int& sectorsSegmented);
	virtual void Scene_SetGlobalLights(TVector* pGlobalDir, TRGB* pGlobalColor, int nGlobalLights, TRGBA* pGlobalAmbient);
	virtual void Scene_InitWeather(char* snow_texture, char* rain_texture, char* rain_sheet, char* splash_texture, char* fog_texture);
	virtual void Scene_UpdateWeather(float elapseTime, const TMatrix4& cameraMatrix);
	virtual void Scene_RenderWeather(const TMatrix4& cameraMatrix);
	virtual void Scene_EnableWeather(unsigned int type, bool enable, bool enableFog, bool forceChange);
	virtual void Scene_SetWeatherIntensity(float intensityMin, float changeTimeMin, float changeTimeMax, float intensityScalar);
	virtual void Scene_SetWeatherWind(float windDirInDegrees, float windMagnitude, float windChangeMinInSecond, float windChangeMaxInSecond);
	virtual void Scene_SetWeatherCenter(TVector&);
	virtual void* Scene_GetWeatherStats();
	virtual bool Scene_IsRaining();
	virtual bool Scene_EffectedByWeather(const TVector& pos);
	virtual void Scene_SetSplashPoint(const TVector& pos, const TVector& nrm);
	virtual void Scene_SetWeatherFogIntensity(float intensity);
	virtual void Scene_AddProjector(TProjectorLight* projector);
	virtual void Scene_RemoveProjector(TProjectorLight* projector);
	virtual void Scene_UpdateProjectors(const TMatrix4& cameraMatrix);
	virtual bool Scene_GetProjector(unsigned int& projectorMask, TVector& center, float radius, int iSector, TProjectorLightCache* pStaticMask);
	virtual bool Scene_SetProjector(unsigned int projectorMask);
	virtual bool Scene_IsProjectorActive();
	virtual TProjectorLight* Scene_GetLight(unsigned int projectorMask);
	virtual void MeshModel_Timers(TArray<TMeshTimeInfo>*, bool);
	virtual TMeshModelInterface* MeshModel_Instance(void* resource, bool (*modifyCallback)(const TString&, TString&, const char*), bool IsSimpleMesh);
	virtual bool MeshModel_DeleteInstance(TMeshModelInterface* pInterface);
	virtual void MeshModel_TrivialComputeLightSet(TRGBA& ambient, TRLight* dDst, short& nLight, TLightDescriptor** dLightsList, const TVector& centroid);
	virtual bool MeshModel_TrivialRender(TMeshModelInterface* renderable, const TTrivialMeshRenderList& renderList, bool wireframe, int meshIndex);
	virtual void InternalTick(float elapsed, bool);
	virtual bool DrawTarget_Set(int);
	virtual bool DrawTarget_Swap();
	virtual bool DrawTarget_Cleanup();
	virtual void Draw_FullScreenEfxBegin();
	virtual void Draw_FullScreenEfxEnd();
	virtual void Draw_SetBloomEnable(bool isEnabled);
	virtual void Draw_SetBloomParams(float red, float green, float blue, float thresholdCutOff, unsigned char bloomScale);
	virtual void Draw_SetBloomType(int bloomType);
	virtual void Draw_SetDepthBlurEnable(bool isEnabled);
	virtual void Draw_SetDepthBlurParams(int blurFlags, float fadeNear, float fadeFar, float power);
	virtual void Draw_SetHeatHazeEnable(bool isEnabled);
	virtual void Draw_SetHeatHazeParams(float amplitudeX, float amplitudeY, float displacement, float tickScale, float velocityX, float velocityY);
	virtual void Draw_SetFoggingEnable(bool isEnabled);
	virtual void Draw_SetFoggingParams(float nearDistance, float farDistance, float red, float green, float blue, float fogDensity, bool bIncludeAlpha, bool bIncludeFarthest, void* hTexture);
	virtual void Draw_SetWipeEnable(bool isEnabled);
	virtual void Draw_SetWipeParams(int direction, float durationSeconds);
	virtual void Draw_SetXFadeEnable(bool isEnabled);
	virtual void Draw_SetXFadeParams(float durationSeconds);
	virtual void Draw_SetFeedbackEnable(bool isEnabled);
	virtual void Draw_SetFeedbackParams(float scale);
	virtual void Draw_SetLocalFeedbackEnable(bool isEnabled);
	virtual void Draw_SetLocalFeedbackState(bool on);
	virtual void Draw_SetLocalFeedbackParams(float fbScale, float red, float green, float blue, float zoomx, float zoomy, float offsetx, float offsety);
	virtual void Draw_SetObjectGlowEnable(bool isEnabled);
	virtual void Draw_SetObjectGlowState(bool on);
	virtual void Draw_SetObjectGlowParams(float red, float green, float blue);
	virtual void Draw_SetCCTVEnable(bool isEnabled);
	virtual void Draw_SetCCTVParams(float noiseScale, float barScale, float barSpeed);
	virtual void Draw_SetCCTVTextures(void* pNoiseTexture, void* pBarsTexture);
	virtual void Draw_PauseFXCaptureScreen();
	virtual void Draw_PauseFXReleaseScreen();
	virtual void Draw_PauseFXBlendScreen(float blendVal);
	virtual void Draw_SetStillBlurEnable(bool isEnabled);
	virtual void Draw_SetStillBlurParams(float xZoom, float yZoom);
	virtual void Draw_SetStillBlurTexture(void* pBlurTexture);
	virtual void Draw_SetBlurEnable(bool isEnabled);
	virtual void Draw_SetBlurParams(float red, float green, float blue, float blendAmount);
	virtual void Draw_SetDesaturateEnable(bool isEnabled);
	virtual void Draw_SetDesaturateParams(unsigned int cutOffType, float hiCutOff, const TRGBA& hiTint, float loCutOff, const TRGBA& loTint);
	virtual void Draw_SetGloomEnable(bool isEnabled);
	virtual void Draw_SetGloomParams(float fadeNear, float fadeFar, float red, float green, float blue, float density);
	virtual void Draw_SetRainSheetEnable(bool isEnabled);
	virtual void Draw_SetRainSheetView(bool bFromIndoors);
	virtual void Draw_SetRainSheetParams(const TVector& windDir, float windSpeed, float density);
	virtual void Draw_SetRainSheetTexture(void* hRainTexture);
	virtual TThread* Threading_SpawnThread(TThreadStart*) const;
	virtual void Threading_KillThread(TThread* pThread) const;
	virtual TMutex* Threading_CreateMutex() const;
	virtual void Threading_KillMutex(TMutex* pMutex) const;
	virtual void SetRenderMaterial(TMaterial* material, int category);
	virtual TMaterial* GetDefaultMaterial(unsigned int type);
	virtual void ValidateDescriptor(TMaterialDescriptor* pDesc);







































































































































































	virtual void* GetDescriptorHandle(unsigned int descName) { return m_materialHandle[descName]; }




	virtual TMeshWorld* GetMeshWorld() { return pSceneWorld; }

	struct TQueueOnscreenMessage
	{
		localization::TText string;
		TRGBA color;
		int x;
		int y;
		float scale;

		TQueueOnscreenMessage(localization::TText text, const TRGBA& c, int px, int py, float s)
			: string(text) { color = c; x = px; y = py; scale = s; }
	};

	struct TPlaneStack
	{
		struct TItem
		{
			bool isNull;
			TPlane plane __attribute__((aligned(16)));
		};

		TArray<TItem> dPlane;
	};

	TArray<TQueueOnscreenMessage> dMessage;
	unsigned int swapTimer;
	bool blockBufferSwap;
	bool validRenderState;
	TContextViewInfo contextViewInfo;
	TArray<TPlaneStack*> dPlaneStack;
	TRenderMatrix cameraMatrix;
	unsigned int cameraFlags;
	TMeshWorld* pSceneWorld;
	TString m_sceneName;
	int screenCaptureIndex;
	unsigned int cacheFlags;
	TArray<TRGBA> dScreenFilter;
	TArray<TPlane> dClipPlane;
	TMeshTimer* m_pTimerList;
	TCollisionInterface* m_pCachedCollision;
	TMaterialDescriptor m_materialDescriptor[26];
	TMaterialDescriptor m_materialDescriptorBlendable[26];
	void* m_materialHandle[26];
	void* m_materialHandleBlendable[26];
	void* m_materialHandleZClear[26];
	TArray<TFileName> m_dTGACaptureName;
	TArray<unsigned int*> m_dTGACaptureData;
	int m_tgaCaptureWidth;
	int m_tgaCaptureHeight;
	void* m_pMovieFrameBuffer;
};

#endif
