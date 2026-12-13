#ifndef RENDERINTERFACE_H
#define RENDERINTERFACE_H
#include "StdSimple.h"
template<class T> class TArray;
class TIF_Standard;
class TDeviceSettings;
class TProfilePoly;
class TRRenderTarget;
class TRGBA;
class TRViewParams;
class TMatrix4;
class TVector;
class TBoundBox;
class TRSphere;
class TSimpleSphere;
class TVector2;
class TPlane;
class TRDefVertex;
class TRDefIndex;
class TVertexFormat;
class TMaterial;
class TVector4;
class TCompVector;
class TRGB;
class TColor;
class TMatrix4x4;
class TMatrix3;
class TProfileTexture;
class TImage;
class TFileName;
struct TMovieCallbacks;
class TFont;
class TTextureVertexInfo;
class TTextureVertexIntInfo;
class TString;
class TProjectorLight;
class TMaterialDescriptor;
class TMeshAttributes;
class TRMaterialState;
class TRendTextureMode;
class TETexture;
class TTextReader;

// Other enumerators are not yet recovered.
enum ERenderVariable
{
	RENDVAR_WIREFRAME = 0,
	RENDVAR_ENABLEFOG = 1,
	RENDVAR_DISABLEDEPTHWRITE = 3,
	RENDVAR_ZBIAS = 5,
	RENDVAR_SHOWTEXELDENSITY = 11,
	RENDVAR_OBJECTFEEDBACK = 12,
	RENDVAR_OBJECTGLOW = 13
};
enum EDefaultMaterial {};
enum FVF_FORMAT {};
enum FVF_REGISTER_INDEX {};

class TRectangle
{
public:
	int x;
	int y;
	int width;
	int height;
	// StdSimple.h, lines 419-420.
	TRectangle() {}
	TRectangle(const TRectangle& pSrc) : x(pSrc.x), y(pSrc.y), width(pSrc.width), height(pSrc.height) {}
	TRectangle(int pX, int pY, int pW, int pH) : x(pX), y(pY), width(pW), height(pH) {}
};

class TRendVideoMode
{
public:
	int width;
	int height;
	int bpp;
	int bppDepthBuffer;
	bool supportTripleBuffering;
	void* reserved;
};

class TRendInfo
{
public:
	char* hardwareDesc;
	bool initialized;
	bool allowWindow;
	bool allowFullScreen;
	bool supportPalettizedTextures;
	float texelOffset;
	int nVideoMode;
	TRendVideoMode* datVideoMode;
	TRendVideoMode* pWindowVideoMode;
	bool unifiedMemory;
	int nTMU;
	int nPixelsPerTMU;
	int unifiedMemorySize;
};

class TRendState
{
public:
	TRectangle viewport;
	int width;
	int height;
	int halfWidth;
	int halfHeight;
	int area;
	float widthCompensation;
	float heightCompensation;
	bool isFullScreen;
	int idxFullScreen;
	int nTextureMode;
	TRendTextureMode* datTextureMode;
	int maxTextureSize;
};



#include "StdDynArray.h"
#include "StdMathVector.h"
#include "StdColor.h"

// The high byte selects a packed vertex format. Sizes are byte strides.
static inline int VertexStride(unsigned int flags)
{
	if (flags & 0xff000000)
	{
		if ((flags & 0xff000000) == 0x07000000) return 24;
		if ((flags & 0xff000000) == 0x06000000) return 32;
		if ((flags & 0xff000000) == 0x05000000) return 24;
		if ((flags & 0xff000000) == 0x04000000) return 32;
		if ((flags & 0xff000000) == 0x02000000) return 36;
		if ((flags & 0xff000000) == 0x03000000) return 28;
		if ((flags & 0xff000000) == 0x0a000000) return 28;
		if ((flags & 0xff000000) == 0x10000000) return 32;
		if ((flags & 0xff000000) == 0x0b000000) return 20;
		if ((flags & 0xff000000) == 0x0c000000) return 40;
		if ((flags & 0xff000000) == 0x13000000) return 32;
		if ((flags & 0xff000000) == 0x11000000) return 44;
		if ((flags & 0xff000000) == 0x14000000) return 36;
		if ((flags & 0xff000000) == 0x12000000) return 40;
		if ((flags & 0xff000000) == 0x16000000) return 16;
		if ((flags & 0xff000000) == 0x17000000) return 20;
		if ((flags & 0xff000000) == 0x15000000) return 24;
	}
	return (flags & 0x0c) ? 24 : 4;
}
class TRDefVertex
{
public:
	int size, rawSize;
	unsigned int flags;
	TVector* pExternalVectorSource;
	TVector* pExternalNormalSource;
	TRGBA* pExternalColorSource;
	void* pExternalVertexSource;
	unsigned short nVector, nColor, nVertex, nNormal;
	int offsetVector, offsetColor, offsetVertex, offsetNormal;

	static int Size(int nVertex, int nVector, int nColor, int nNormal, unsigned int flags, int rawSize);
	static TRDefVertex* Generate(int nVertex, int nVector, int nColor, int nNormal, unsigned int flags, void* pUseMemory);
	static TRDefVertex* GenerateTemporary(int nVertex, int nVector, int nColor, int nNormal, unsigned int flags);
	static void FreeTempMemory();
	void* GetVertex()
	{
		return pExternalVertexSource ? pExternalVertexSource : reinterpret_cast<char*>(this) + offsetVertex;
	}
	TVector* GetVector()
	{
		return pExternalVectorSource ? pExternalVectorSource : reinterpret_cast<TVector*>(reinterpret_cast<char*>(this) + offsetVector);
	}
};

class TRDefIndex
{
public:
	int size;
	unsigned int primitive;
	unsigned short nIndex, nPolygon, offsetIndex, offsetPolygon;
	unsigned short* pExternalIndexSource;
	unsigned short flags, indexMaterial;
	unsigned short indexMipmap[2];
	short indexSourceMaterial;
	unsigned short indexSphere;
	TColor referenceValue;
	void* hintVertexData;

	static TRDefIndex* Generate(int nIndex, int nPolygon, unsigned int primitive, unsigned short flags, void* pUseMemory);
	static TRDefIndex* GenerateTemporary(int nIndex, int nPolygon, unsigned int primitive, unsigned short flags);
	static void FreeTempMemory();
	unsigned short* GetIndex()
	{
		return pExternalIndexSource ? pExternalIndexSource : reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(this) + offsetIndex);
	}
};




























































































































class TIF_Render : public TIF_Standard
{
public:
	virtual ~TIF_Render() {}
	virtual void Reset(bool) {}
	virtual void Reconnect(const TIF_Standard*) {}
	virtual bool Mgr_SetupDevice(const TDeviceSettings&) = 0;

	virtual void Mgr_DriverStats(bool) {}
	virtual bool Mgr_PersistDisplay() = 0;
	virtual bool Mgr_SelectDevice(int, void*, void*) = 0;
	virtual bool Mgr_SetWindow(const TRectangle*, bool) = 0;
	virtual bool Mgr_SetFullScreen(int idx, bool clearEntireVram) = 0;
	virtual bool Mgr_Active(bool) = 0;
	virtual bool Mgr_GetPolyProfile(TProfilePoly*, bool) = 0;
	virtual bool Mgr_SetRenderTarget(TRRenderTarget&) = 0;
	virtual bool Mgr_GetRenderTarget(TRRenderTarget&) = 0;
	virtual void Mgr_ReleaseRenderTarget(TRRenderTarget&) = 0;
	virtual void Mgr_CreateBlurTexture() = 0;
	virtual bool State_PushVar(ERenderVariable pVar) = 0;
	virtual bool State_PopVar(ERenderVariable pVar) = 0;
	virtual bool State_SetVar(ERenderVariable pVar, unsigned int pValue) = 0;
	virtual bool State_GetVar(ERenderVariable pVar, unsigned int* pDst) = 0;
	virtual bool State_SetFogParams(const TRGBA& color, float nearDistance, float farDistance, float density) = 0;
	virtual bool State_SetGamma(float, float, bool) = 0;
	virtual bool View_GetParams(TRViewParams& dst) = 0;
	virtual bool View_SetMatrix(unsigned int type, const TMatrix4* pData) = 0;
	virtual bool View_PushMatrix(unsigned int type) = 0;
	virtual bool View_PopMatrix(unsigned int type) = 0;
	virtual bool View_SetClipBound(const TRectangle* pRect, float nearZ, float farZ) = 0;
	virtual bool View_SetClipNear(float z) = 0;
	virtual bool View_SetClipFar(float z) = 0;
	virtual bool View_SetFOV(float fullFOVinRadians) = 0;




	virtual void View_SetProjectionType(unsigned int) {}
	virtual bool View_SetViewport(const TRectangle* pRect) = 0;
	virtual unsigned int View_GetStatusSphere(const TVector& center, float radius, bool guardBandTest) = 0;
	virtual unsigned int View_GetStatusBoundingBox(const TBoundBox& boundBox) = 0;
	virtual bool View_ProcessSphereList(TRSphere* dSphere, int nSphere) = 0;
	virtual bool View_ProcessSphereList(unsigned char* dOutputStatus, const TSimpleSphere* dSphere, int nSphere) = 0;
	virtual bool View_ProjectAndClip(float& nearestZ, TRectangle& outputRect, TArray<TVector2>* dOutputScreen, TArray<TVector>* dOutputCamera, const TArray<TVector>& dInput, const TRectangle* pInScreenBoundRect, bool ignoreNearAndFar) = 0;
	virtual bool View_Project(TVector2& screen, const TVector& local) = 0;
	virtual bool View_UnProject(TVector& world, const TVector2& screen, bool clipNearDepth, float depth) = 0;
	virtual bool View_SetCustomClipPlane(int idx, const TPlane* pPlane) = 0;
	virtual void* Preprocess_Cache(const TRDefVertex&) = 0;
	virtual void* Preprocess_Cache(const TRDefIndex&, void**) = 0;
	virtual void* Preprocess_Cache(unsigned int, int, unsigned short*, void**) = 0;


	virtual void* Preprocess_Cache_VertexData(unsigned short, int, const TVertexFormat*, const void*) { return 0; }
	virtual void* Preprocess_Cache_Material(TMaterial&) = 0;
	virtual bool Preprocess_Uncache(void*) = 0;
	virtual bool SetRender_Vertex(void* handle, void*) = 0;
	virtual bool SetRender_Vertex(const TRDefVertex& vertex) = 0;



	virtual void SetupPolyrendererMatrices(const TMatrix4*, const TMatrix4*, TVector2, float) {}
	virtual void SetupPolyrendererMatrices(const TMatrix4*, const void*, TVector2) {}
	virtual void SetupSimpleShadowMatrices(const TMatrix4&) {}





	virtual void GetRender_PolyrendererData(TVector*, TVector*) {}
	virtual void SetRenderProcess_VectorInterpolate(TVector4* dFullVectorList, int nVector, float tween, const unsigned short* dClusterRemap, int, const TCompVector* dTarget, TBoundBox& range) = 0;
	virtual void SetRenderProcess_VectorInterpolate(TVector4* dFullVectorList, int nVector, float tween, const unsigned short* dClusterRemap, int, const TVector4* dTarget) = 0;
	virtual bool SetRenderMesh_MatrixArrayPointer(const TMatrix4* dMatrix, int nMatrix) = 0;
	virtual bool GetRenderMesh_MatrixArrayPointer(const TMatrix4*& dMatrix, int& nMatrix) = 0;
	virtual bool SetRenderMesh_MatrixGroup(const unsigned short*, int) = 0;
	virtual bool SetRenderMesh_ReflectionPosition_MatrixPointer(const TMatrix4* pMatrix) = 0;

















	virtual bool GetRenderMesh_ReflectionPosition_MatrixPointer(const TMatrix4*&) { return false; }
	virtual bool SetRenderMesh_ReflectionPosition_MatrixIndex(int) = 0;
	virtual void SetRenderMesh_GlobalLights(TVector*, TRGB*, int, TRGBA*) = 0;
	virtual bool SetRenderMesh_MaterialUVBias(int, const TVector2*) = 0;
	virtual bool SetRenderMesh_MaterialAmbient(const TRGBA&) = 0;
	virtual bool SetRender_ReferenceValue(TColor reference) = 0;
	virtual bool SetRender_Mipmap(void** dMipmap, int, bool) = 0;
	virtual bool Mipmap_GetDim(void* mipmap, int* width, int* height) = 0;
	virtual TMatrix4x4* GetRender_WorldToCameraMatrix() = 0;
	virtual TMatrix4x4* GetRender_CameraToScreenMatrix() = 0;


























	virtual void SetupColormodMatrices(bool, bool) {}
	virtual void SetupIntermediateRenderMatrices(TVector*, float, bool, TMatrix3*, const TMatrix4*) {}
	virtual void SetupIntermediateCaustRenderMatrices(bool, bool, const TMatrix4*) {}
	virtual bool SetRender_TextureTransform(int, TMatrix4x4*) = 0;
	virtual bool GetRender_StencilPresent() = 0;
	virtual bool SetRender_StencilState(unsigned int, unsigned int) = 0;
	virtual bool Render(void*, unsigned int, int, unsigned int) = 0;
	virtual bool Render(const TRDefIndex& index, unsigned int hints, int, unsigned int) = 0;
	virtual bool RenderVertices(TRDefVertex*, unsigned int, unsigned int, int, int, unsigned int) = 0;



	virtual bool RenderImmediateRenderBuffer(void*, unsigned int, int, int, int) { return true; }
	virtual bool Buffer_Swap() = 0;
	virtual bool Buffer_Clear(bool backBuffer, bool zBuffer, TColor color, bool) = 0;
	virtual bool Buffer_FrameBegin(bool bEnablePostFrameFX) = 0;
	virtual bool Buffer_FrameEnd(TProfileTexture* pProfile, bool bEnablePostFrameFX) = 0;
	virtual bool Buffer_DrawImage(void*, int, int) = 0;
	virtual unsigned int* Buffer_Capture(int& width, int& height) = 0;
	virtual void Buffer_Fade() = 0;
	virtual bool PS2SplitMultiPalettes2MultiHandles(void* pSrcTexture, void** pDesTextureHandle, unsigned int numHandle) = 0;
	virtual void* Mipmap_Create(TImage* pImage, int indexFrame, bool) = 0;
	virtual bool Mipmap_CreateRenderTarget(int, int, float, TRRenderTarget&) = 0;
	virtual void Mipmap_DestroyRenderTarget(TRRenderTarget&) = 0;
	virtual bool Mipmap_Destroy(void* mipmap) = 0;
	virtual bool Mipmap_Modified(void*, TImage*, const TRectangle*) = 0;
	virtual void* Mipmap_Lock(void*) = 0;
	virtual void Mipmap_Unlock(void*, void*) = 0;
	virtual void* Lightmap_Create(TImage* pImage, int, void*, int, unsigned int) = 0;
	virtual bool SetRender_EBMMatrix(int, TVector2, TVector2, float, float) = 0;
	virtual bool Query_EBMSupport() = 0;
	virtual bool Query_V3DSupport() = 0;
	virtual bool Query_ListSupport() = 0;
	virtual bool Query_VertexBufferSupport() = 0;













	virtual bool Query_MultistreamSupport() { return false; }
	virtual bool Query_QuadlistSupport() = 0;
	virtual unsigned int Query_UniqueFrameID() = 0;
	virtual unsigned int FVF_STREAM(int) = 0;
	virtual unsigned int FVF_END() = 0;
	virtual unsigned int FVF_SKIP(int) = 0;
	virtual unsigned int FVF_SKIPBYTE(int) = 0;
	virtual unsigned int FVF_REGISTER(int, FVF_FORMAT) = 0;
	virtual unsigned int FVF_REGISTER(FVF_REGISTER_INDEX, FVF_FORMAT) = 0;
	virtual unsigned int Precache_Shader(int, unsigned int*) = 0;
	virtual bool Uncache_Shader(unsigned int) = 0;
	virtual bool Movie_SetLoadingScreenMovieCallback(bool (*InputCallBack)(void)) = 0;
	virtual bool Movie_QueueLocalizedAudioTrack() = 0;




























	virtual bool Movie_Play(const TFileName&, int, TMovieCallbacks*, void*, int, int) { return false; }
	virtual void Movie_Pause(bool) {}


	virtual bool Movie_InitBackground(const TFileName&, int, bool (*)(int), bool (*)(void), void*, int, int) { return false; }
	virtual bool Movie_UpdateBackground(bool) { return false; }
	virtual int* Movie_GetDecodedFrame(bool) { return 0; }
	virtual void Movie_Stop() {}
	virtual bool Movie_Playing() { return false; }
	virtual bool Movie_CreateBillboard(int, int) { return false; }
	virtual void Movie_DeleteBillboard() {}
	virtual void* Preprocess_ResetList() = 0;



	virtual bool RenderList(void*, unsigned int) { return true; }
	virtual bool Preprocess_DestroyList(void*) = 0;
	virtual unsigned int Query_UniqueDeviceID() = 0;
	virtual bool RenderASCIIString(const TFont* font, const TVector2& position, const char* string, const TColor& color, float scaleX, float scaleY, int nChars, float angle) = 0;
	virtual bool RenderString(const TFont* font, const TVector2& position, const unsigned char* string, const TColor& color, float scaleX, float scaleY, int nChars, float angle) = 0;
	virtual bool RenderRectangle(const TRectangle* pRect, bool fill, const TColor& color, bool, float depth, bool) = 0;








	virtual bool Render2DTexture(const TTextureVertexInfo&, const TColor&, bool, bool) { return false; }
	virtual bool Render2DTexture(const TTextureVertexIntInfo&, const TColor&) { return false; }

	virtual bool SetRender_MipmapFromFrame(int, int) { return false; }

	virtual void LoadingSequenceBegin(const TString&) {}

	virtual void PlayLicenseMovie(bool (*)(void)) {}
	virtual void PlayAttractMovie(bool (*)(void)) {}
	virtual void LoadingSequenceCriticalMemory() {}
	virtual void LoadingSequenceEnd() {}
	virtual bool LoadingSequenceInProgress() { return false; }

	virtual void SetVertexStaining(const TRGBA&, int, const TVector4*) {}
	virtual void SetVertexStainingOff() {}

	virtual int GetFullScreenBlurMaxStages() { return 0; }
	virtual void SetFullScreenBlur(int, float, float, float, float, float, float) {}

	virtual bool SetProjectorLights(TProjectorLight**) { return false; }



	virtual void FullScreenEfxBegin_pcxbox() {}
	virtual void FullScreenEfxEnd_pcxbox() {}

	virtual void SetBloomEnable(bool) {}
	virtual void SetBloomParams(float, float, float, float, unsigned char) {}
	virtual void SetBloomType(int) {}


	virtual void Buffer_Bloom() {}
	virtual void Buffer_ObjectGlow() {}
	virtual void Buffer_FocusBlur() {}
	virtual void Buffer_ObjectFeedback() {}
	virtual void Buffer_PauseBlur(unsigned char, unsigned char, unsigned char) {}
	virtual void Buffer_Blur() {}


	virtual void SetDepthBlurEnable(bool) {}
	virtual void SetDepthBlurParams(int, float, float, float) {}


	virtual void SetHeatHazeEnable(bool) {}
	virtual void SetHeatHazeParams(float, float, float, float, float, float) {}


	virtual void SetFoggingEnable(bool) {}
	virtual void SetFoggingParams(float, float, float, float, float, float, bool, bool, void*) {}


	virtual void SetWipeEnable(bool) {}
	virtual void SetWipeParams(int, float) {}


	virtual void SetXFadeEnable(bool) {}
	virtual void SetXFadeParams(float) {}


	virtual void SetFeedbackEnable(bool) {}
	virtual void SetFeedbackParams(float) {}


	virtual void SetLocalFeedbackEnable(bool) {}
	virtual void SetLocalFeedbackParams(float, float, float, float, float, float, float, float) {}


	virtual void SetObjectGlowEnable(bool) {}
	virtual void SetObjectGlowParams(float, float, float) {}


	virtual void SetCCTVEnable(bool) {}
	virtual void SetCCTVParams(float, float, float) {}
	virtual void SetCCTVTextures(void*, void*) {}


	virtual void Buffer_CCTVDraw() {}


	virtual void PauseFXCaptureScreen() {}
	virtual void PauseFXReleaseScreen() {}
	virtual void PauseFXBlendScreen(float) {}


	virtual void SetStillBlurEnable(bool) {}
	virtual void SetStillBlurParams(float, float) {}
	virtual void SetStillBlurTexture(void*) {}


	virtual void SetRainSheetEnable(bool) {}
	virtual void SetRainSheetView(bool) {}
	virtual void SetRainSheetParams(const TVector&, float, float) {}
	virtual void SetRainSheetTexture(void*) {}


	virtual void SetBlurEnable(bool) {}
	virtual void SetBlurParams(float, float, float, float) {}


	virtual void SetDesaturateEnable(bool) {}
	virtual void SetDesaturateParams(unsigned int, float, const TRGBA&, float, const TRGBA&) {}


	virtual void SetGloomEnable(bool) {}
	virtual void SetGloomParams(float, float, float, float, float, float) {}



	virtual void* InitializeDescriptor(const TMaterialDescriptor& desc) { return const_cast<TMaterialDescriptor*>(&desc); }












	virtual void ParticleContext_SetPerInstanceContext(const TVector2*, const TVector*, int, const TMatrix4*, float) {}

	virtual void ParticleContext_Update() {}

	virtual void ParticleContext_SetTransform(const TMatrix4*) {}


	virtual void SetRender_ShadowContext(const TVector*, float) {}
	virtual void Shadow_Fade(float) {}
	virtual void ResetMaterial() = 0;
	virtual void SetRenderMaterial(const TMaterial* pMaterial, int category) = 0;
	virtual bool ValidateDescriptor(TMaterialDescriptor* descriptor, bool forceValidate) = 0;
	virtual void ReleaseDescriptor(TMaterialDescriptor* descriptor) = 0;
	virtual TMaterial* GetDefaultMaterial(EDefaultMaterial type) = 0;
	virtual TMaterial* GetDynamicMaterial() = 0;
	virtual TMaterialDescriptor* GetDefaultDescriptorByIndex(unsigned int type) = 0;
	virtual TMaterialDescriptor* GetDefaultDescriptor(bool AddBlend, bool Zwrite, bool ZRead, bool Clamp, bool UnLit) = 0;
	virtual void SetGlobalAmbient(const TRGBA& ambient) = 0;
	virtual TRGBA& GetGlobalAmbient() = 0;
	virtual bool SetRenderMesh_MeshAttributes(const TMeshAttributes*, bool) = 0;











	virtual void PS2_SetAntiAliasing(bool) {}
	virtual void EnableSkinMeshRender(unsigned int enable) = 0;
	virtual void EnablMeshClipping(unsigned int enable) = 0;
	virtual bool SetRender_BeginShadowRendering() = 0;
	virtual void SetRender_EndShadowRendering(float) = 0;
	virtual bool SetRenderMesh_ShadowState(const TVector4&) = 0;
	virtual void setTexGen(TVector4*) = 0;
	virtual bool SetRenderMesh_UpdateUVBias(const TRMaterialState&) = 0;
	virtual void SetRenderMesh_Scale(float) = 0;
























	virtual void BeginPIXProfileEventMarker(const char*) {}
	virtual void EndPIXProfileEventMarker() {}

	virtual void XBOX_EnableScreenDistortion(bool) {}
	virtual bool XBOX_EnableHeatHaze(bool) { return false; }





	virtual void BeginRender2Depth_pc() {}
	virtual void EndRender2Depth_pc() {}
	virtual bool Rendering2Depth_pc() { return false; }
	virtual void SetRender2DepthRenderTarget_pc() {}
	virtual void ResetRender2DepthRenderTarget_pc() {}
	virtual bool Render2DepthTexture_pc(void*, unsigned int, int, unsigned int) { return false; }
	virtual void SetRenderToDepthTextureStates_pc() {}
	virtual void ResetRenderToDepthTextureStates_pc() {}





	virtual void WeatherRenderExclusionSurface_pcxbox(void*, long) {}
	virtual void WeatherRenderBegin_pcxbox(bool, bool) {}
	virtual void WeatherRenderEnd_pcxbox(bool) {}


	TRendInfo* pInfo;
	TRendState* pState;
	const TRendState* GetState() const { return pState; }
	bool IsFullScreen() const { return pState->isFullScreen; }
	TArray<int> dDevice; // DWARF: TArrayImplPOD over TArrayImpl<int>. Original element type unresolved.
};

#include "StdGlobalRenderExt.h"







































namespace localization { class TText; }
class TIF_Standard_RenderToEngine : public TIF_Standard
{
public:
	void (*DisplayOnscreenText)(localization::TText, const TRGBA&, int, int, float);
	void* pWindowHandle;

	TIF_Standard_RenderToEngine()
		: TIF_Standard(0x10000, "Rast engine callback", 0, sizeof(TIF_Standard_RenderToEngine)),
		  pWindowHandle(0) {}
	virtual ~TIF_Standard_RenderToEngine() {}
};

extern TIF_Standard_RenderToEngine* IRenderToEngine;
extern TIF_Render* IRenderInterface;

TIF_Render* _R_PS2_InterfaceCreate(const TIF_Standard* pCallback, void* pData);
bool _R_PS2_InterfaceDestroy(TIF_Standard* pIF);
TIF_Render* RenderConnectLibrary(const TString& pPath, void* pData);
bool RenderDisconnectLibrary(TIF_Render* pIF);
#endif
