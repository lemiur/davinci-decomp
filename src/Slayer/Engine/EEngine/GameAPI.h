#ifndef GAMEAPI_H
#define GAMEAPI_H

#include "StdSimple.h"

template<class T> class TArray;
enum TCamProjType {}; // Enumerators not recovered yet.
class TRenderMatrix;
class TMeshWorld;
class TString;
class TMeshTimer;
class TCollisionInterface;
class TMaterialDescriptor;
class TFileName;
struct TMovieCallbacks;
class TMatrix4;
class TRGBA;
class TVector;
class TRectangle;
class TLightingDesc;
class TMeshModelInterface;
class TPlane;
class TSectorStatus;
class TProfileSystem;
class TVector2;
class TReflectionInfo;
class TBoundBox;
class TOctTreeNode;
class TColor;
class TPolyRenderer_Implement;
class TGameSceneInfo;
class TSceneResourceLoadData;
class TModelSpec;
class TFogMode;
class TLightDescriptor;
class TMatrix4x4;
class TRGB;
class TProjectorLight;
class TProjectorLightCache;
class TMeshTimeInfo;
class TRLight;
class TTrivialMeshRenderList;
class TThreadStart;
class TMaterial;
class TMeshModel;
class TArchiveReadFile;

class TShowVideoMode
{
public:
	int width;
	int height;
	int bitsPerPixel;
	int handle;
};

class TContextViewInfo
{
public:
	float fov;
	float gamma;
};

class TThread
{
public:
	virtual ~TThread() = 0;
	virtual void Resume() = 0;
	virtual void Suspend() = 0;
};

inline TThread::~TThread() {}

class TMutex
{
public:
	virtual ~TMutex() = 0;
	virtual void Lock() = 0;
	virtual void Unlock() = 0;
};

inline TMutex::~TMutex() {}



class TIF_EngineAPI : public TIF_Standard
{
public:
	TIF_EngineAPI() : TIF_Standard(0x20002, "Engine API", 0, sizeof(TIF_EngineAPI)) {}



	virtual ~TIF_EngineAPI() {}
	virtual TString* SysInfo_GetString(unsigned int) = 0;
	virtual bool SysInfo_Video(TArray<TShowVideoMode>& dList, bool* pSupportWindow) = 0;
	virtual bool SysInfo_IsWindowMode() = 0;
	virtual bool Sys_DriverStats(bool mode) = 0;
	virtual bool Sys_PasteToClipboard(const TString& text) = 0;
	virtual bool Sys_PlatformMapLoad(TArray<TString>& dParam, TArray<TString>& dRemoveParam) = 0;
	virtual bool Sys_PlatformAttractMode(bool (*)(void), bool) = 0;
	virtual bool Sys_PlayMovie(const TString& strMovie, bool (*)(void), bool, bool, bool) = 0;
	virtual bool Sys_KillMovie() = 0;
	virtual bool Sys_PrecacheMovie(const TString&) = 0;
	virtual bool Sys_DoesPlatformReboot() = 0;
	virtual bool Sys_SetFullScreen(int index) = 0;
	virtual bool Sys_SetWindow(int width, int height) = 0;
	virtual bool Sys_BeginCriticalMemory() = 0;
	virtual bool Sys_QueryLightingStats(TString& desc) = 0;
	virtual void Sys_Quit() = 0;
	virtual bool Sys_GetMemory(int& bytesAllocated, int& bytesAvailable) = 0;
	virtual bool Sys_UpdateParams(const TString& additionalParams) = 0;
	virtual bool Sys_SetPanicCondition(const TString& message) = 0;
	virtual bool Sys_FastDynamicLighting() = 0;
	virtual bool Sys_ToggleBumpmapping() = 0;
	virtual bool Sys_ToggleTexelDensityIndicator() = 0;
	virtual bool Sys_PlayMovie(const TFileName& movieFile, bool, bool, TMovieCallbacks* pCallback) = 0;
	virtual bool Sys_StopMovie() = 0;
	virtual bool Sys_IsMoviePlaying() = 0;
	virtual bool Sys_IsMovieInSetup() = 0;
	virtual bool Sys_SetupBackgroundMovie(const TFileName&, int, int, int, int, bool, bool) = 0;
	virtual bool Sys_UpdateBackgroundMovie(float) = 0;
	virtual void Sys_SetMovieVolume(float volume) = 0;
	virtual bool Context_RenderPrimSphere(const TMatrix4& matrix, float radius, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer) = 0;
	virtual bool Context_RenderPrimBox(const TMatrix4& matrix, float dx, float dy, float dz, const TRGBA& color, bool wireframe, bool ignoreZbuffer) = 0;
	virtual bool Context_RenderPrimCylinder(const TMatrix4& matrix, float radius, float height, const TRGBA& color, int nCross, int nRadial, bool wireframe, bool ignoreZbuffer, bool backfaceCulling) = 0;
	virtual bool Context_RenderPrimLine(const TMatrix4&, const TVector& p1, const TVector& p2, float thickness, const TRGBA& color, bool ignoreZbuffer) = 0;
	virtual bool Context_RenderPrimList(const TMatrix4& matrix, TArray<TVector>& dPoint, unsigned int type, const TRGBA& color, bool screenspace, bool ignoreZbuffer) = 0;
	virtual void Context_PushZBias(int value) = 0;
	virtual void Context_PopZBias() = 0;
	virtual void Context_SetZBias(int value) = 0;
	virtual bool Context_SetViewport(const TRectangle* rectangle) = 0;
	virtual bool Context_ClearDepthRect(const TRectangle& screenRect) = 0;
	virtual bool Context_FrameBegin(bool clearBuffer, TRGBA* pClearColor) = 0;
	virtual bool Context_FrameEnd(bool show, int) = 0;
	virtual bool Context_InterruptFrameEnd(bool show, int) = 0;
	virtual bool Context_BufferClear(bool backBuffer, bool depthBuffer, TRGBA* pClearColor) = 0;
	virtual bool Context_SetCamera(const TMatrix4& matrix, unsigned int flags) = 0;
	virtual bool Context_SetProjectionType(TCamProjType projType) = 0;
	virtual bool Context_PushDepthWrite(bool enabled) = 0;
	virtual bool Context_PopDepthWrite() = 0;
	virtual void Context_DirtyParticleSynthContext() = 0;
	virtual bool Context_SectorRender(int idx, unsigned int flags, bool renderOpaques, bool renderAlphas, bool renderShadowReceiver) = 0;
	virtual bool Context_Render(int brushIndex, const TMatrix4& matrix, unsigned int flags, const TRGBA& color, const TLightingDesc*) = 0;
	virtual bool Context_ShadowRender(TMeshModelInterface* obj, const TVector& shadowLocation, const TVector& objectCenter, float objRadius, bool fStencilShadows, bool renderVolumes, bool renderWireframe) = 0;
	virtual bool Context_IsBrushLoaded(int brushHandle) = 0;
	virtual bool Context_SimpleShadowRender(TMeshModelInterface*, const TMatrix4&, bool) = 0;
	virtual bool Context_ShadowFade(bool, float) = 0;
	virtual bool Context_DrawScreenFilter(const TRGBA& color, bool waitTillEndOfFrame, bool noOverlap) = 0;
	virtual bool Context_FlushFilters() = 0;
	virtual bool Context_DrawReflectionOverlay(int, int) = 0;
	virtual bool Context_PushClippingPlane(int idx, const TPlane* pData) = 0;
	virtual bool Context_PopClippingPlane(int idx) = 0;
	virtual bool Context_PushBias(int value) = 0;
	virtual bool Context_PopBias() = 0;
	virtual bool Context_BeginSimpleShadowRendering() = 0;
	virtual void Context_EndSimpleShadowRendering(float) = 0;
	virtual bool Context_BeginShadowRendering() = 0;
	virtual void Context_EndShadowRendering(float) = 0;
	virtual bool Context_SetFogScale(float scale) = 0;
	virtual bool Context_SetSectorStatus(TSectorStatus* pData) = 0;
	virtual bool Context_EnablePortal(int id, bool enabled) = 0;
	virtual bool Context_GetViewParams(TContextViewInfo* infoStorage) = 0;
	virtual bool Context_ViewParams(TContextViewInfo& info) = 0;
	virtual bool Context_GetProfileInfo(TProfileSystem* pDst) = 0;
	virtual bool Context_ScreenCapture(const TString&, bool, bool, int) = 0;
	virtual bool Context_WorldToScreen(TVector2& dst, const TVector& position) = 0;
	virtual bool Context_ScreenToWorld(TVector& world, const TVector2& screen, bool clipNearDepth, float depth) = 0;
	virtual bool Context_FreeSectorStatus(TSectorStatus* pStatus) = 0;
	virtual TSectorStatus* Context_GetReflectionVisible(TSectorStatus* pStatus, TReflectionInfo* pRefInfo) = 0;
	virtual TArray<TSectorStatus*>* Context_GetSectorInfo(int fromSector) = 0;
	virtual TArray<TSectorStatus*>* Context_GetSectorInfo(TSectorStatus* pInitialCondition) = 0;
	virtual void Context_FreeSectorInfo(TArray<TSectorStatus*>* dStatus) = 0;
	virtual unsigned int Context_ClipSphere(const TVector& center, float radius) = 0;
	virtual unsigned int Context_ClipBoundingBox(const TBoundBox& box) = 0;
	virtual bool Context_TexturesContainAlpha(int) = 0;
	virtual TOctTreeNode* Context_GetSectorOctTree(unsigned int sectorId) = 0;
	virtual void Context_ResetOctTreeVisibility() = 0;
	virtual TCollisionInterface* Collision_QueryFromScene(int persistentBrushHandle) = 0;
	virtual bool Draw_QueryResolution(int* pDstWidth, int* pDstHeight, int* pBitDepth) = 0;
	virtual bool Draw_Rectangle(const TRectangle& rect, bool fill, const TRGBA& color, bool alphaBlend) = 0;
	virtual float Draw_TextGetDesiredScaleX(int desiredCharWidth) = 0;
	virtual float Draw_TextGetDesiredScaleY(int desiredCharHeight) = 0;
	virtual float Draw_TextGetHeight(float scaleY) = 0;
	virtual float Draw_TextGetStringWidth(const unsigned char* szStr, float scaleX) = 0;
	virtual bool Draw_Text(float x, float y, const unsigned char* szStr, TColor color, float scaleX, float scaleY, float angle) = 0;
	virtual bool Draw_TextArray(float x, float y, float yDelta, const unsigned char** szStr, int nString, TColor color, float scaleX, float scaleY) = 0;
	virtual float Draw_ASCIITextGetStringWidth(const char* szStr, float scaleX) = 0;
	virtual bool Draw_ASCIIText(float x, float y, const char* szStr, TColor color, float scaleX, float scaleY, float angle) = 0;
	virtual bool Draw_ASCIITextArray(float x, float y, float yDelta, const char** szStr, int nString, TColor color, float scaleX, float scaleY) = 0;
	virtual TPolyRenderer_Implement* Draw_CreatePolyRenderer() = 0;
	virtual void Draw_DeletePolyRenderer(TPolyRenderer_Implement* pPR) = 0;
	virtual void Draw_PS2_SetAntiAliasing(bool b) = 0;
	virtual void Draw_Bloom_UnderInterface() = 0;















































	virtual void Draw_ObjectGlow_UnderInterface() {}

	virtual void Draw_ObjectFeedback_UnderInterface() {}
	virtual void Draw_FocusBlur_UnderInterface() = 0;
	virtual void Draw_Fade_UnderInterface() = 0;
	virtual void Draw_PauseBlur_UnderInterface() {}
	virtual void Draw_Blur_UnderInterface() {}
	virtual void Draw_ScreenDistortionMeshes() = 0;
	virtual void Draw_HeatHazeMeshes() = 0;


	virtual void Draw_Draw2ndPass() {}

	virtual void Draw_CCTV_UnderInterface() {}
	virtual void Scene_UpdateRenderFlags(unsigned int flags) = 0;
	virtual bool Scene_Begin(const TFileName& filename, TGameSceneInfo& info, TSceneResourceLoadData* pData) = 0;
	virtual bool Scene_End() = 0;
	virtual bool Scene_RenderAll(const TMatrix4& matrix, unsigned int flags) = 0;
	virtual TModelSpec* Scene_GetMeshSpec(int) = 0;
	virtual bool Scene_SetFogMode(float farClip, const TFogMode* pInfo) = 0;
	virtual int Scene_QuerySectorCount() = 0;
	virtual bool Scene_LightCreateModify(TLightDescriptor* pDesc) = 0;
	virtual bool Scene_LightDelete(TLightDescriptor* pDesc) = 0;
	virtual bool Scene_MoverModified(unsigned int&, bool&, const TMatrix4x4*, const TMatrix4*) = 0;
	virtual TBoundBox* Scene_GetSectorBounds(int iSectorID) = 0;
	virtual TString Scene_MoverInfo(unsigned int&, bool&) = 0;
	virtual bool Scene_MoverGetBoundSphere(int brushHandle, TVector& center, float& radius, const TMatrix4& matrix) = 0;
	virtual void Scene_QuerySegmentation(int& totalSector, int& sectorsSegmented) = 0;
	virtual void Scene_SetGlobalLights(TVector* pGlobalDir, TRGB* pGlobalColor, int nGlobalLights, TRGBA* pGlobalAmbient) = 0;
	virtual void Scene_InitWeather(char* snow_texture, char* rain_texture, char* rain_sheet, char* splash_texture, char* fog_texture) = 0;
	virtual void Scene_UpdateWeather(float elapseTime, const TMatrix4& cameraMatrix) = 0;
	virtual void Scene_RenderWeather(const TMatrix4& cameraMatrix) = 0;
	virtual void Scene_EnableWeather(unsigned int type, bool enable, bool enableFog, bool forceChange) = 0;
	virtual void Scene_SetWeatherIntensity(float intensityMin, float changeTimeMin, float changeTimeMax, float intensityScalar) = 0;
	virtual void Scene_SetWeatherWind(float windDirInDegrees, float windMagnitude, float windChangeMinInSecond, float windChangeMaxInSecond) = 0;
	virtual void Scene_SetWeatherCenter(TVector&) = 0;
	virtual void* Scene_GetWeatherStats() = 0;
	virtual bool Scene_IsRaining() = 0;
	virtual bool Scene_EffectedByWeather(const TVector& pos) = 0;
	virtual void Scene_SetSplashPoint(const TVector& pos, const TVector& nrm) = 0;
	virtual void Scene_SetWeatherFogIntensity(float intensity) = 0;
	virtual void Scene_AddProjector(TProjectorLight* projector) = 0;
	virtual void Scene_RemoveProjector(TProjectorLight* projector) = 0;
	virtual void Scene_UpdateProjectors(const TMatrix4& cameraMatrix) = 0;
	virtual bool Scene_GetProjector(unsigned int& projectorMask, TVector& center, float radius, int iSector, TProjectorLightCache* pStaticMask) = 0;
	virtual bool Scene_SetProjector(unsigned int projectorMask) = 0;
	virtual bool Scene_IsProjectorActive() = 0;
	virtual TProjectorLight* Scene_GetLight(unsigned int projectorMask) = 0;
	virtual void MeshModel_Timers(TArray<TMeshTimeInfo>*, bool) = 0;
	virtual TMeshModelInterface* MeshModel_Instance(void* resource, bool (*modifyCallback)(const TString&, TString&, const char*), bool IsSimpleMesh) = 0;
	virtual bool MeshModel_DeleteInstance(TMeshModelInterface* pInterface) = 0;
	virtual void MeshModel_TrivialComputeLightSet(TRGBA& ambient, TRLight* dDst, short& nLight, TLightDescriptor** dLightsList, const TVector& centroid) = 0;
	virtual bool MeshModel_TrivialRender(TMeshModelInterface* renderable, const TTrivialMeshRenderList& renderList, bool wireframe, int meshIndex) = 0;
	virtual void InternalTick(float elapsed, bool) = 0;
	virtual bool DrawTarget_Set(int) = 0;
	virtual bool DrawTarget_Swap() = 0;
	virtual bool DrawTarget_Cleanup() = 0;

























	virtual void Draw_FullScreenEfxBegin() {}
	virtual void Draw_FullScreenEfxEnd() {}
	virtual void Draw_SetBloomEnable(bool isEnabled) = 0;
	virtual void Draw_SetBloomParams(float red, float green, float blue, float thresholdCutOff, unsigned char bloomScale) = 0;
	virtual void Draw_SetBloomType(int bloomType) = 0;
	virtual void Draw_SetDepthBlurEnable(bool isEnabled) = 0;
	virtual void Draw_SetDepthBlurParams(int blurFlags, float fadeNear, float fadeFar, float power) = 0;
	virtual void Draw_SetHeatHazeEnable(bool isEnabled) = 0;
	virtual void Draw_SetHeatHazeParams(float amplitudeX, float amplitudeY, float displacement, float tickScale, float velocityX, float velocityY) = 0;
	virtual void Draw_SetFoggingEnable(bool isEnabled) = 0;
	virtual void Draw_SetFoggingParams(float nearDistance, float farDistance, float red, float green, float blue, float fogDensity, bool bIncludeAlpha, bool bIncludeFarthest, void* hTexture) = 0;
	virtual void Draw_SetWipeEnable(bool isEnabled) = 0;
	virtual void Draw_SetWipeParams(int direction, float durationSeconds) = 0;
	virtual void Draw_SetXFadeEnable(bool isEnabled) = 0;
	virtual void Draw_SetXFadeParams(float durationSeconds) = 0;
	virtual void Draw_SetFeedbackEnable(bool isEnabled) = 0;
	virtual void Draw_SetFeedbackParams(float scale) = 0;
	virtual void Draw_SetLocalFeedbackEnable(bool isEnabled) = 0;
	virtual void Draw_SetLocalFeedbackState(bool on) = 0;
	virtual void Draw_SetLocalFeedbackParams(float fbScale, float red, float green, float blue, float zoomx, float zoomy, float offsetx, float offsety) = 0;
	virtual void Draw_SetObjectGlowEnable(bool isEnabled) = 0;
	virtual void Draw_SetObjectGlowState(bool on) = 0;
	virtual void Draw_SetObjectGlowParams(float red, float green, float blue) = 0;
	virtual void Draw_SetCCTVEnable(bool isEnabled) = 0;
	virtual void Draw_SetCCTVParams(float noiseScale, float barScale, float barSpeed) = 0;
	virtual void Draw_SetCCTVTextures(void* pNoiseTexture, void* pBarsTexture) = 0;
	virtual void Draw_PauseFXCaptureScreen() = 0;
	virtual void Draw_PauseFXReleaseScreen() = 0;
	virtual void Draw_PauseFXBlendScreen(float blendVal) = 0;
	virtual void Draw_SetStillBlurEnable(bool isEnabled) = 0;
	virtual void Draw_SetStillBlurParams(float xZoom, float yZoom) = 0;
	virtual void Draw_SetStillBlurTexture(void* pBlurTexture) = 0;
	virtual void Draw_SetBlurEnable(bool isEnabled) = 0;
	virtual void Draw_SetBlurParams(float red, float green, float blue, float blendAmount) = 0;
	virtual void Draw_SetDesaturateEnable(bool isEnabled) = 0;
	virtual void Draw_SetDesaturateParams(unsigned int cutOffType, float hiCutOff, const TRGBA& hiTint, float loCutOff, const TRGBA& loTint) = 0;
	virtual void Draw_SetGloomEnable(bool isEnabled) = 0;
	virtual void Draw_SetGloomParams(float fadeNear, float fadeFar, float red, float green, float blue, float density) = 0;
	virtual void Draw_SetRainSheetEnable(bool isEnabled) = 0;
	virtual void Draw_SetRainSheetView(bool bFromIndoors) = 0;
	virtual void Draw_SetRainSheetParams(const TVector& windDir, float windSpeed, float density) = 0;
	virtual void Draw_SetRainSheetTexture(void* hRainTexture) = 0;
	virtual TThread* Threading_SpawnThread(TThreadStart*) const = 0;
	virtual void Threading_KillThread(TThread* pThread) const = 0;
	virtual TMutex* Threading_CreateMutex() const = 0;
	virtual void Threading_KillMutex(TMutex* pMutex) const = 0;
	virtual TMeshWorld* GetMeshWorld() = 0;
	virtual void SetRenderMaterial(TMaterial* material, int category) = 0;
	virtual TMaterial* GetDefaultMaterial(unsigned int type) = 0;
	virtual void ValidateDescriptor(TMaterialDescriptor* pDesc) = 0;
	virtual void* GetDescriptorHandle(unsigned int descName) = 0;
};














































class TIF_ScriptAPI : public TIF_Standard
{
public:
	virtual ~TIF_ScriptAPI() {}
	virtual void ScriptExecute(const TString& mode, const TString& data) = 0;
	virtual void Init() = 0;
	virtual void ReceiveEntity(TMatrix4*, char*, char*) = 0;
	virtual bool Tick(float& elapsed, bool isActive) = 0;
	virtual bool ErrorHandle(unsigned int errorValue, const TString& desc) = 0;
	virtual bool GetSceneArchiveInfo(TArchiveReadFile& archive, void* pAppData) = 0;
};

TIF_Standard* _G_Main_InterfaceCreate(const TIF_Standard* pCallBack, void* pData);
bool _G_Main_InterfaceDestroy(TIF_Standard* pDst);

#endif
