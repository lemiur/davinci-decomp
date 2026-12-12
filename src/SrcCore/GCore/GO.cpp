#include "GO.h"
#include "GameExec.h"
#include "Manager_Time.h"
#include "Manager_Object.h"
#include "ICutscene.h"
#include "IRenderDisabler.h"
#include "RenderManager.h"
#include "GOPhysics.h"
#include "TPCollisionSystem.h"
#include "InstanceManager.h"
#include "SpaceGrid.h"
#include "CollisionBound.h"
#include "IMasterCamera.h"
#include "StdMathBound.h"
#include "GameMapManager.h"
#include "StdMathTrig.h"
#include <stdlib.h>
#include "Manager_Light.h"
#include "GameUI.h"
// MoveTo and SceneShutdown call the earlier transform and lighting functions out of line.
// flags: -inline auto,deferred,level=8,bottomup
float TGO::s_streamCinematicTime;
bool TGO::s_hudEnabled = true;
bool TGO::s_physicsEngineEnabled = true;
bool TGORender::s_frameRenderEnabled = true;
int TGO::s_pauseScreenDelayCount;
#include "ICameraMod.h"
class TNoiseMask
{
public:
	float m_NoiseRadiusSquared;
	float m_NoiseSeverity;
	IObject* m_pNoiseMask;
};
#include "ISectorInfo.h"
TArray<TNoiseMask*> TGO::m_dNoiseMask;
THash<TGOFont::TFontRecord*>* TGOFont::sm_pFontIDMap;
#include "StdAssert.h"
#include "TMenuTypes.h"
THash<TLightDescriptor*>* TGOLight::hLight;
unsigned int TGOLight::handleCounter = 1;
TArray<unsigned int> TGO::s_dLightChanged;
#include "StdLightTypes.h"
THashString<TGOFont::TFontRecord*, 101>* TGOFont::sm_pFontFileMap;
THashString<TGOFont::TFontRecord*, 101>* TGOFont::sm_pFontNameMap;
// Keep the font specializations emitted together while the rest of GO is incomplete.
template class THashString<TGOFont::TFontRecord*, 101>;
template class THashAllocator<TGOFont::TFontRecord*>;
template class THashNode<TGOFont::TFontRecord*>;
#include "CharScriptImplement.h"
class TNoiseListener
{
public:
	TNoiseListener() : m_pListener(0), m_pUserData(0), m_pCallback(0), m_pPosition(0),
		m_bIgnoreRange(false), m_SeveritySensitivity(0) {}

	IObject* m_pListener;
	void* m_pUserData;
	void (*m_pCallback)(TNoiseListener*, const TEventParams_HearNoise*);
	const TVector* m_pPosition;
	bool m_bIgnoreRange;
	int m_SeveritySensitivity;
};
#include "ICharacter.h"
TArray<TNoiseListener*> TGO::m_dNoiseListener;
class TPortalBlockState
{
public:
	int m_id;
	TArray<IObject*> m_dBlocker;
	TArray<IObject*> m_dUnblocker;
};

static THash<TPortalBlockState*>* s_hPortalBlockState;
static TArray<TPortalBlockState*> s_dPortalBlockStateDirty;
#include "StdMatrixList.h"
// Emit the matrix pool methods until TGO::Init can call them.
template class TParticlePool<TMatrix4List::TMatrix4Data>;

class ILevelProperties;
static ILevelProperties* s_pCompareLevelProperties;
static bool s_initialized;
static int s_nSpawnStack;
TArray<IObject*> TGO::s_dDummyList;
int TGO::s_nRunningDirectorCount;
int TGO::s_userCineIsRunningLock;
bool TGO::s_bPlayerOnly;
TGO_Editor* TGO::s_pEditor;
bool TGO::s_loadContainsWaterSectors;
bool TGO::s_loadContainsWaterUnknown = true;
float TGO::s_soundVolumeCache;
int TGOFont::m_AutoRegisterFontNum;
void* TGOFont::sm_cachedFont;
TRGBA TGO::s_ambientLightAssign[4];

#include "EGInterface.h"
#include "StdGlobalParams.h"
#include "EngineMain.h"
#include "GameAPI.h"
#include "StdGlobalRenderExt.h"
#include "StdTrivialMesh.h"
#include "StdMapSequencer.h"
#include "input.h"
#include "TGCoreInterface.h"
#include "StdMoviePS2.h"
class TEventParams_PlayingAssociatedSound
{
public:
	void* m_sample;
	const TSoundParams* m_pParams;
	unsigned int m_slot;
};
class TGPreRenderParams
{
};


































































void TGORender::FrameRender_Enable(bool status) { s_frameRenderEnabled = status; }







void TGORender::PrimSphere(const TMatrix4&, float, const TRGBA&, int, int, bool, bool) { }


























void TGORender::PrimLine(const TMatrix4&, const TVector&, const TVector&, float, const TRGBA&, bool) { }








void TGORender::PrimList(const TMatrix4&, TArray<TVector>&, unsigned int, const TRGBA&, bool, bool) { }










void TGORender::PrimMatrix(const TMatrix4&, float, float) { }



























































































void TGORender::DebugText(float x, float y, const char* szStr, TColor color, float scale)
{
	IStandard->base.pIF->pEngine->Draw_ASCIIText(x, y, szStr, color, scale, scale, 0.0f);
}


void TGORender::CoordinateSystem(const TMatrix4& matrix, const TVector& lengths, const TVector& negLengths, const TRGBA& colorX, const TRGBA& colorY, const TRGBA& colorZ)
{
	TArray<TVector> dAxes;
	dAxes.SetLength(2);
	dAxes[0].Set(-negLengths.x, 0, 0);
	dAxes[1].Set(lengths.x, 0, 0);
	PrimList(matrix, dAxes, 0, colorX, false, false);
	dAxes[0].Set(0, -negLengths.y, 0);
	dAxes[1].Set(0, lengths.y, 0);
	PrimList(matrix, dAxes, 0, colorY, false, false);
	dAxes[0].Set(0, 0, -negLengths.z);
	dAxes[1].Set(0, 0, lengths.z);
	PrimList(matrix, dAxes, 0, colorZ, false, false);
}









void TGORender::DrawScreenFilter(const TRGBA& color, bool waitTillEndOfFrame, bool noOverlap)
{
	if (!color.a) return;
	g_pGInterface->pEngine->Context_DrawScreenFilter(color, waitTillEndOfFrame, noOverlap);
}
void TGORender::FrameSetFOV(float fov)
{
	if (fov > 170.0f)
		fov = 170.0f;

	gGame->frameFOV = fov;
}







































void TGORender::ChangeResolution(int) { }

int TGORender::GetResolution_Width()
{
	int w, h;
	IStandard->base.pIF->pEngine->Draw_QueryResolution(&w, &h, 0);
	return w;
}
int TGORender::GetResolution_Height()
{
	int w, h;
	IStandard->base.pIF->pEngine->Draw_QueryResolution(&w, &h, 0);
	return h;
}








bool TGORender::GetResolution(int* pDstWidth, int* pDstHeight) { return IStandard->base.pIF->pEngine->Draw_QueryResolution(pDstWidth, pDstHeight, 0); }





















































void TGORender::GetSafeRect(TRectangle* safeRect, bool isText)
{
	if (isText)
	{

		safeRect->x = (int)(0.075f * GetResolution_Width());
		safeRect->y = (int)(0.075f * GetResolution_Height());
		safeRect->width = (int)(0.85f * GetResolution_Width());
		safeRect->height = (int)(0.85f * GetResolution_Height());
	}
	else
	{

		safeRect->x = (int)(0.075f * GetResolution_Width());
		safeRect->y = (int)(0.035f * GetResolution_Height());
		safeRect->width = (int)(0.85f * GetResolution_Width());
		safeRect->height = (int)(0.93f * GetResolution_Height());
	}
}










// UNWRITTEN: /* static */ unsigned char TGORender::TrivialMesh_Cache(TTrivialMesh& output, const TString& path, bool (*modifyCallback)(const TString&, TString&, const char*), bool bAnySuitable, bool UseSimpleMesh, bool LoadAttachments, bool LoadGin)
// {
//   TString temp;























// }
// void TGORender::TrivialMesh_Uncache(TTrivialMesh& input) // NONMATCHING: needs TTrivialMesh::handle in StdTrivialMesh.h
// {
// 	IStandard->base.pIF->pEngine->MeshModel_DeleteInstance(input.handle[1]);
// 	IStandard->base.pIF->pRes->Unlock(input.handle[0]);
// }
// UNWRITTEN: /* static */ void TGORender::TrivialMesh_RenderList(const TTrivialMesh& input, const TTrivialMeshRenderList& renderList, int meshIndex)
// {
//   TTrivialMeshRenderList thisRenderOrder;
//   int numRendered;
//   int numLeftToRender;
//   int numToRenderThisLoop;
































// }




// TMeshModelInterface* TGORender::TrivialMesh_GetMeshIF(const TTrivialMesh& input) { return input.handle[1]; } // NONMATCHING: needs TTrivialMesh::handle in StdTrivialMesh.h

void TGORender::QueryResolution(int* width, int* height)
{
	if (IStandard->base.pIF->pStaticParams)
		IStandard->base.pIF->pEngine->Draw_QueryResolution(width, height, 0);
	else
		*width = *height = 0;
}
void TGORender::QueryUIVectors(TVector& screenOffset, TVector& screenScale)
{
	int w, h;
	IStandard->base.pIF->pEngine->Draw_QueryResolution(&w, &h, 0);
	screenScale.Set((1.0f / 640) * w, (1.0f / 480) * h, 0);
	screenOffset.Set(0, 0, 0);
}

































































void TGORender::SetBloomEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetBloomEnable(isEnabled); }




void TGORender::SetBloomParams(float red, float green, float blue, float cutOffThreshold, unsigned char bloomScale) { IStandard->base.pIF->pEngine->Draw_SetBloomParams(red, green, blue, cutOffThreshold, bloomScale); }




void TGORender::SetBloomType(int bloomType) { IStandard->base.pIF->pEngine->Draw_SetBloomType(bloomType); }




















void TGORender::SetHeatHazeEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetHeatHazeEnable(isEnabled); }




void TGORender::SetHeatHazeParams(float amplitudeX, float amplitudeY, float displacement, float tickScale, float velocityX, float velocityY) { IStandard->base.pIF->pEngine->Draw_SetHeatHazeParams(amplitudeX, amplitudeY, displacement, tickScale, velocityX, velocityY); }







void TGORender::SetFoggingEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetFoggingEnable(isEnabled); }




void TGORender::SetFoggingParams(float nearDistance, float farDistance, float red, float green, float blue, float fogDensity, bool bIncludeAlpha, bool bIncludeFarthest, void* hTexture) { IStandard->base.pIF->pEngine->Draw_SetFoggingParams(nearDistance, farDistance, red, green, blue, fogDensity, bIncludeAlpha, bIncludeFarthest, hTexture); }







void TGORender::SetWipeEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetWipeEnable(isEnabled); }




void TGORender::SetWipeParams(int direction, float durationSeconds) { IStandard->base.pIF->pEngine->Draw_SetWipeParams(direction, durationSeconds); }







void TGORender::SetXFadeEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetXFadeEnable(isEnabled); }




void TGORender::SetXFadeParams(float durationSeconds) { IStandard->base.pIF->pEngine->Draw_SetXFadeParams(durationSeconds); }







void TGORender::SetFeedbackEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetFeedbackEnable(isEnabled); }




void TGORender::SetFeedbackParams(float scale) { IStandard->base.pIF->pEngine->Draw_SetFeedbackParams(scale); }

























void TGORender::SetObjectGlowEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetObjectGlowEnable(isEnabled); }




void TGORender::SetObjectGlowState(bool on) { IStandard->base.pIF->pEngine->Draw_SetObjectGlowState(on); }




void TGORender::SetObjectGlowParams(float red, float green, float blue) { IStandard->base.pIF->pEngine->Draw_SetObjectGlowParams(red, green, blue); }







void TGORender::SetCCTVEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetCCTVEnable(isEnabled); }




void TGORender::SetCCTVParams(float noiseScale, float barScale, float barSpeed) { IStandard->base.pIF->pEngine->Draw_SetCCTVParams(noiseScale, barScale, barSpeed); }




void TGORender::SetCCTVTextures(void* pNoiseTexture, void* pBarsTexture) { IStandard->base.pIF->pEngine->Draw_SetCCTVTextures(pNoiseTexture, pBarsTexture); }







void TGORender::PauseFXCaptureScreen() { IStandard->base.pIF->pEngine->Draw_PauseFXCaptureScreen(); }




void TGORender::PauseFXReleaseScreen() { IStandard->base.pIF->pEngine->Draw_PauseFXReleaseScreen(); }




void TGORender::PauseFXBlendScreen(float blendVal) { IStandard->base.pIF->pEngine->Draw_PauseFXBlendScreen(blendVal); }







void TGORender::SetStillBlurEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetStillBlurEnable(isEnabled); }




void TGORender::SetStillBlurParams(float xZoom, float yZoom) { IStandard->base.pIF->pEngine->Draw_SetStillBlurParams(xZoom, yZoom); }




void TGORender::SetStillBlurTexture(void* pBlurTexture) { IStandard->base.pIF->pEngine->Draw_SetStillBlurTexture(pBlurTexture); }







void TGORender::SetBlurEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetBlurEnable(isEnabled); }




void TGORender::SetBlurParams(float red, float green, float blue, float blendAmount) { IStandard->base.pIF->pEngine->Draw_SetBlurParams(red, green, blue, blendAmount); }


































void TGORender::AddProjector(TProjectorLight* light) { IStandard->base.pIF->pEngine->Scene_AddProjector(light); }




void TGORender::RemoveProjector(TProjectorLight* light) { IStandard->base.pIF->pEngine->Scene_RemoveProjector(light); }























































































TCollisionInterface* TGOMover::GetCollisionData(int persistentBrushHandle) { return g_pGInterface->pEngine->Collision_QueryFromScene(persistentBrushHandle); }











bool TGOMover::IsBrushLoaded(int handle) { return IStandard->base.pIF->pEngine->Context_IsBrushLoaded(handle); }















bool TGOMover::MoverGetBoundSphere(int brushHandle, TVector& center, float& radius, const TMatrix4& matrix) { return g_pGInterface->pEngine->Scene_MoverGetBoundSphere(brushHandle, center, radius, matrix); }



bool TGOMover::Render(int brushHandle, const TMatrix4& matrix, unsigned int flags, const TRGBA& color, const TLightingDesc* pDesc) { return g_pGInterface->pEngine->Context_Render(brushHandle, matrix, flags, color, pDesc); }





bool TGOMovie::Play(const TFileName& movieFile, bool async, bool, bool (*syncCallback)(void))
{
	TMovieCallbacks callbacks; callbacks.m_pSubtitles = 0; callbacks.m_pMusic = 0; callbacks.m_pInput = syncCallback;

	return IStandard->base.pIF->pEngine->Sys_PlayMovie(movieFile, async, false, &callbacks);
}






































inline void TGOLight::Init()
{
	hLight = new THash<TLightDescriptor*>(1015);
}



void TGOLight::Term()
{
	TArray<TLightDescriptor*> dDesc;
	hLight->AccumulateData(dDesc);
	for (int i = 0; i < dDesc.Length(); ++i)
		if (!dDesc[i]->isDynamic)
			delete dDesc[i];

	delete hLight;
	hLight = 0;
}


void TGOLight::SceneShutdown()
{
	TArray<TLightDescriptor*> dDesc;
	hLight->AccumulateData(dDesc);
	ClearAndDelete(dDesc);

	hLight->Clear();
}



// TLightDescriptor* TGOLight::Light_Get(unsigned int handle) // NONMATCHING: enabling this body inlines it into Light_ForceGet, losing the recorded tail call
// {
//
// 	return hLight->Find(handle);
// }


TLightDescriptor* TGOLight::Light_ForceGet(unsigned int handle)
{
	TLightDescriptor* pDst = Light_Get(handle); return pDst;
}





unsigned int TGOLight::Light_Allocate()
{
	TLightDescriptor* pLight;
	pLight = new TLightDescriptor;
	int debug = pLight->debugId;
	MemSet(pLight, 0, sizeof(TLightDescriptor));
	pLight->debugId = debug;
	pLight->colormodHandle = -1;
	pLight->mask = ~0u;
	pLight->handle = handleCounter++;
	hLight->Insert(pLight->handle, pLight);
	return pLight->handle;
}


bool TGOLight::Light_Free(unsigned int handle) // NONMATCHING: line 1142 starts four bytes early
{

	if (hLight->Contains(handle))
	{
		if (gGame && gGame->m_pManagerLight)
			gGame->m_pManagerLight->RemoveLight(handle);

		TLightDescriptor* pLight = hLight->Find(handle);
		hLight->Remove(handle);
		delete pLight;










		return true;
	}
	return false;
}



TLightDescriptor* TGOLight::DynLight_Spawn(void* pAppData, bool (*updateCallback)(TDynLightParams&), float lifeTime, const TVector& location, float range, unsigned int type, const TRGB& color, float intensity, const TVector& direction) // NONMATCHING: two color component loads are reversed
{
	TLightDescriptor desc;
	TLightDescriptor* pDesc;
	desc.mix = 0;
	desc.dynFlags = 0;
	desc.stdFlags = 64;
	desc.attenuation = 1;
	desc.pHandle = 0;

	desc.intensity = intensity;
	desc.range = range;
	desc.color = TRGBA(1.0f, color.r, color.g, color.b);
	desc.type = type;

	desc.direction = direction;
	desc.location = location;
	desc.mask = ~0u;

	desc.isVolatile = true;

	pDesc = gGame->m_pManagerLight->CreateDynamicLight(updateCallback, lifeTime, desc, pAppData);
	return pDesc;
}


bool TGOLight::DynLight_Delete(TLightDescriptor* pLight)
{
	if (gGame->m_pManagerLight)
		return gGame->m_pManagerLight->DeleteDynamicLight(pLight);
	return true;
}

















void TGOLight::Light_CreateModify(TLightDescriptor* pDescriptor)
{
	if (!TGO::s_dLightChanged.Contains(pDescriptor->handle))
		TGO::s_dLightChanged.Add(pDescriptor->handle);
}


void TGOLight::Light_GatherInRange(TArray<unsigned int>& dDst, unsigned int mask, const TVector& center, float radius, bool objectIsStatic, bool moveableLightsOnly, bool excludeDynamic)
{
	if (gGame && gGame->m_pManagerLight)
		gGame->m_pManagerLight->UpdateList(dDst, mask, center, radius, 0, objectIsStatic, moveableLightsOnly, excludeDynamic);
}





// static bool L_CollisionTrace(const TVector& p1, const TVector& p2) // NONMATCHING: needs TSurfaceMini in EGlobalSurface.h
// {
// 	TCollision output;



// 	if (!TGO::TestCollision_LineTrace(output, p1, p2, 0, 4, 0, 0, 0, 0, true))
// 		return false;

// 	if (output.surfaceId == -1)
// 		return false;

// 	TSurfaceMini surface;
// 	TGO::Collision_GetSurfaceFlags(output.surfaceId, &surface);
// 	return !(surface.flags & 0x80);
// }



// void TGO::Init() // NONMATCHING: needs TParticleSynthBasic_Base in stdglobalparticleinterface.h
// {
// 	s_pEditor = 0;
// 	s_initialized = true;





// 	s_dDummyList.Clear();

// 	s_hPortalBlockState = new THash<TPortalBlockState*>(101);
// 	s_dPortalBlockStateDirty.Clear();




// 	if (IStandard->base.pIF->pStaticParams && (!IStandard->base.pIF->pStaticParams->strLevelName.Length() ||
// 		StrIStr(*IStandard->base.pIF->pStaticParams->strLevelName, "_shell")))
// 	{
// 		TParticleSynthBasic::s_nFixedParticleCount = 200;
// 		s_MasterParticleList.Init(200);
// 	}
// 	else
// 	{
// 		TParticleSynthBasic::s_nFixedParticleCount = 2000;
// 		s_MasterParticleList.Init(2000);
// 	}
// 	TParticleSynthBasic::s_pFixedParticlePool = s_MasterParticleList.GetArray();

// 	TModulatorManager::Init();
// 	TFXTemplate::Setup();
// 	TFXGroupTemplate::Setup();
// 	TModulatorManager::Setup();
// 	TMatrix4List::s_nFixedMatrix4Count = 64;
// 	TMatrix4List::GetPoolPointerMgr()->Init(TMatrix4List::s_nFixedMatrix4Count);
// 	TMatrix4List::s_nPeakUsed = 0;
// 	TMatrix4List::s_pFixedMatrix4Pool = TMatrix4List::GetPoolPointerMgr()->GetArray();
// 	TLensEffectStats::Init();



// 	TFXEffectsInstanceManager::Init();



// 	if (IStandard->base.pIF->pStaticParams && (!IStandard->base.pIF->pStaticParams->strLevelName.Length() ||
// 		StrIStr(*IStandard->base.pIF->pStaticParams->strLevelName, "_shell")))
// 	{
// 		TFXEffectsInstanceManager::InitParticleInstancePool(100);
// 	}










// 	else if (!StrICmp(*IStandard->base.pIF->pStaticParams->strLevelName, "M02_HOO_Subway_2") ||
// 		!StrICmp(*IStandard->base.pIF->pStaticParams->strLevelName, "M04_HOO_Subway_Layup_2"))
// 	{
// 		TFXEffectsInstanceManager::InitParticleInstancePool(600);
// 	}
// 	else
// 	{
// 		TFXEffectsInstanceManager::InitParticleInstancePool(400);
// 	}
// 	TFXEffectsInstanceManager::InitMeshInstancePool(100);



// 	TGMMesh::SetLightVerificationRoutine(TGOLight::Light_Get);
// 	TGMMesh::SetCollisionTraceRoutine(L_CollisionTrace);


// 	srand(g_pGInterface->pTimer->GetClocks());
// 	TGOLight::Init();

// 	TGOFont::Init();


// 	RecomputeSceneAmbient();

// }


// void TGO::Term() // NONMATCHING: needs TParticleSynthBasic_Base in stdglobalparticleinterface.h for TParticleSynthBasic in TFXParticleTemplate.h
// {
// 	TGOLight::Term();
// 	TGOFont::Release();

// 	if (s_hPortalBlockState)
// 	{
// 		s_hPortalBlockState->AccumulateData(s_dPortalBlockStateDirty);
// 		ClearAndDelete(s_dPortalBlockStateDirty);
// 	}
// 	delete s_hPortalBlockState;
// 	s_hPortalBlockState = 0;
// 	s_dPortalBlockStateDirty.Reset();

// 	s_initialized = false;
// 	s_dDummyList.Reset();
// 	s_dLightChanged.Reset();

// 	s_pCompareLevelProperties = 0;

// 	s_nSpawnStack = 0;

// 	s_MasterParticleList.Clear();
// 	TModulatorManager::Deinit();
// 	TFXEffectsInstanceManager::Deinit();
// 	TLensEffectStats::Deinit();

// 	s_hudEnabled = true;
// 	s_pauseScreenDelayCount = 0;
// 	s_userCineIsRunningLock = 0;
// 	s_nRunningDirectorCount = 0;
// 	s_bPlayerOnly = false;
// 	s_pEditor = 0;
// 	s_loadContainsWaterSectors = true;



// 	s_loadContainsWaterUnknown = true;

// 	s_soundVolumeCache = 1.0f;
// }













IMasterCamera* TGO::Interface_MasterCamera()
{
	return TStandardPersistent::GetMasterCamera();
}

TDialogueEngine* TGO::Interface_DialogueEngine()

{
	return gGame ? gGame->m_pDialogueEngine : 0;
}




const char* TGO::Interface_GetGameName()
{
	if (gGame && IStandard->base.pIF->pStaticParams)
	{
		return TGCoreInterface::GetGCoreInterface()->GetGameName();
	}
	return "";
}




unsigned int TGO::GetSceneVersion()
{
	return gGame ? gGame->m_sceneVersion : 0;
}




















// void* TGO::DialogLoad(const char* name) // NONMATCHING: needs TDialogueEngine::m_hndDialogGeneric in DialogueEngine.h
// {







// 	if (Interface_DialogueEngine())
// 	{
// 		TFileName fileName;
// 		int offset, size;
// 		if (g_pGInterface->pRes->RPE_GetFileInfo(gGame->m_pDialogueEngine->m_hndDialogGeneric, TFileName(name), fileName, offset, size))
// 			return g_pGInterface->pSound->CookSample(0, size, fileName, offset, name);
// 	}


// 	return 0;
// }
bool TGO::DialogUnload(void* sample)
{
	if (sample)
	{



		g_pGInterface->pSound->FreeSample(sample, true);
	}

	return true;
}



































TReactionDescDetailed& TGO::GetDetailedReaction()
{
	return gGame->m_pUI->m_detailedReaction;
}








































































































































































void TGO::HudDrawText(const char*, const THudDrawTextParams&) { }




























#include "ILevelProperties.h"
#include "ReactionSystem.h"



TScrSequence* TGO::EnvironmentalAttack(IObject* pTarget, IObject* attacker, const char* attackName, const TVector& attackPoint, int damageType, float damageOverride, bool haltTargetVelocity)
{
	ICharacter* pDefender = rtti_cast<ICharacter>(pTarget);

	if (!pDefender)
		return 0;

	TAttackCollision data;
	data.m_pAttacker = attacker;
	data.m_pDefender = pDefender;
	data.m_forceReactionName = attackName;
	data.m_pAttackSequence = 0;

	if (damageOverride > 0)
		data.m_damageOverride = damageOverride;

	data.m_pSpecialReactionTable = ILevelProperties::s_globalInstance->m_pReactionTable;

	data.m_attackerWorldPoint = attackPoint;
	data.m_attackerWorldVelocity.Zero();
	data.m_boneData.Clear();
	data.m_damageType = damageType;
	data.m_haltTargetVelocity = haltTargetVelocity;



	pDefender->m_unconvertedMomentumAttackerMatrix = m4Identity;
	pDefender->m_unconvertedMomentumAttackerMatrix.rl = attackPoint;

	TScrSequence* pSequence = 0;
	pDefender->Reaction_Call(0, data, &pSequence);
	return pSequence;
}








void TGO::ScaleTime(float timeScale, int rampUpTicks, int holdTicks, int rampDownTicks)
{
	gGame->m_pManagerTime->ScaleTime(timeScale, rampUpTicks, holdTicks, rampDownTicks);
}



void TGO::TimeScaleReset()
{
	gGame->m_pManagerTime->ResetTimeScale();
}



void TGO::TimeScalePush(int nInterpTicks, float scaleTimeSpeed)
{

	gGame->m_pManagerTime->TimeScalePush(nInterpTicks, scaleTimeSpeed);
}



void TGO::TimeScalePop(int nInterpTicks)
{
	gGame->m_pManagerTime->TimeScalePop(nInterpTicks);
}



void TGO::TimeScaleSetOneTick(float fScale)
{
	gGame->m_pManagerTime->TimeScaleSetOneTick(fScale);
}










float TGO::TimeGetTotalElapsed()
{
	if (gGame && gGame->m_pManagerTime)
		return gGame->m_pManagerTime->totalElapsedGameTime;
	return 1.0f;
}






































bool TGO::InShellMode()
{
	if (g_pGInterface->pMapSequencer)
		return g_pGInterface->pMapSequencer->InShellMode();
	return true;
}








bool TGO::Map_QueryName(TString& dst)
{
	return gGame->m_pManager_Map->QueryName(dst);
}


bool TGO::Map_Set(const TParamsMapSet& params)
{

	static_cast<TCommandManager*>(TCommandManager::GetSingleton())->StopAllRumble();


	if (params.jumpToShell)
	{

		gGame->m_pManager_Map->Queue_MainMenu();
		return true;
	}


	if (params.mapCompleted)
		gGame->m_status.mapCompleted = true;



	return gGame->m_pManager_Map->Queue_MapChange(params.nextInSequence ? "" : params.pNewName, true, true, "", !params.nextInSequence);

}












void TGO::WakeObject(IObject* pObject)
{
	if (pObject->m_sleepData.asleep)
	{
		pObject->m_sleepData.asleep = false;
		if (gGame && gGame->m_pManagerObject)
		{
			gGame->m_pManagerObject->AddToDirtySectorList(pObject);
		}
	}
}


bool TGO::PlayerDeathReload(const char* message)
{
	TString curName;
	if (Map_QueryName(curName))
	{
		gGame->m_pManager_Map->m_sameMap = true;
		if (!gGame->m_pManager_Map->Queue_MapChange(curName, false, false, message, true))
		{
			return false;
		}
		return true;
	}
	else
	{
		return false;
	}
}
















bool TGO::RunningEngine()
{
	return g_pGInterface->pEngine != 0;
}


bool TGO::RunningEditor()
{
	return g_pGInterface->pEngine == 0;
}

bool TGO::GameShuttingDown()
{
	if (g_pGInterface->bSlayEd)
		return false;
	return !gGame->m_pManagerObject || gGame->m_pManagerObject->m_shuttingDown;
}








float TGO::Rand(float max)
{
	return (1.0f / 32767.0f) * (max * (rand() & 0x7fff));
}


float TGO::RandUnit()
{
	return (2.0f / 32767.0f) * (rand() & 0x7fff) - 1.0f;
}


int TGO::RandInt(int max)
{
	if (max <= 0) return 0;
	return rand() % max;
}



float TGO::RandInRange(float min, float max)
{
	if (min == max)
		return min;
	if (min > max)
	{
		float t = min;
		min = max;
		max = t;
	}
	return min + (max - min) * ((1.0f / 32767.0f) * (rand() & 0x7fff));
}



float TGO::RandPlusMinus(float baseline, float percent)
{

	return baseline + baseline * (percent * RandUnit());
}










TVector2 TGO::RandNormal2()
{
	for (;;)
	{
		TVector2 value(2.0f * Rand(1.0f) - 1.0f, 2.0f * Rand(1.0f) - 1.0f);
		float l = value.x * value.x + value.y * value.y;
		if (l <= 1.0f && l != 0.0f)
			return Normal(value);
	}
}

TVector TGO::RandNormal() // NONMATCHING: random component arithmetic scheduled across rand calls
{
	for (;;)
	{
		TVector value(2.0f * Rand(1.0f) - 1.0f, 2.0f * Rand(1.0f) - 1.0f, 2.0f * Rand(1.0f) - 1.0f);
		float l = value.LengthSquared();
		if (l <= 1.0f && l != 0.0f)
			return Normal(value);
	}
}


TVector2 TGO::RandInUnitCircle()
{
	for (;;)
	{
		TVector2 value(2.0f * Rand(1.0f) - 1.0f, 2.0f * Rand(1.0f) - 1.0f);
		if (value.x * value.x + value.y * value.y <= 1.0f)
			return value;
	}
}














TVector TGO::RandInUnitSphere() // NONMATCHING: MSinCos address load and vector stores are scheduled differently
{
	static float z, r, theta, _sinT, _cosT;
	static TVector vOut;

	theta = Rand(6.283185307179586f);
	z = RandUnit();
	r = MSqrt(1.0f - z * z);
	MSinCos(theta, &_sinT, &_cosT);
	vOut.Set(r * _cosT, r * _sinT, z);

	return vOut;
}













TVector TGO::InterpolateNormal(const TVector& normal1, const TVector& normal2, float t) // NONMATCHING: IsZero materializes each component comparison separately
{
	TVector cross = Cross(normal1, normal2);
	if (cross.IsZero())
		return normal2;

	TVector n1 = Normal(normal1);
	TVector n2 = Normal(normal2);
	float dot = Dot(n1, n2);
	float angle = MACos(dot);

	TAxisAngle axisAng(Normal(cross), -angle * t);
	TQuat quat = MQuatFromAxisAng(axisAng);
	TMatrix3 matrix = MMatrix3FromQuat(quat);

	return matrix * n1;
}


void TGO::Transform_GetDelta(const TMatrix4& matrixFrom, const TMatrix4& matrixTo, TVector& output_delta, TRotation& output_rotation) // NONMATCHING: rotation temporaries differ and the delta result loses its stack store
{
	TMatrix3 matrix3Current = *matrixTo.Get_Matrix3();
	TMatrix3 matrix3PrevInverse;
	Matrix3Inverse(&matrix3PrevInverse, matrixFrom.Get_Matrix3());
	TMatrix3 matrix3Delta = matrix3PrevInverse * matrix3Current;

	output_rotation.Set(matrix3Delta);
	output_delta = matrixTo.rl - matrixFrom.rl;
}



TVector TGO::L_ReboundVelocity(const TVector& velocity, const TVector& normal) // NONMATCHING: stripped diagnostic loses the final squared length comparison
{

	if (!normal.IsValid())
	{




		TVector vReturn = -velocity;
		vReturn.x *= 1.2f;
		vReturn.y *= 1.1f;
		vReturn.z *= 0.9f;
		return vReturn;
	}


	if (velocity.Length() < 0.1f)
		return TVector(0.0f, 0.0f, 0.0f);

	if (Dot(velocity, normal) > 0.0f)
	{







		return velocity;
	}

	float mag = -Dot(velocity, normal);
	if (mag <= 0.0f)
		return velocity;

	mag *= 2.0f;

	TVector newVelocity = velocity + normal * mag;
	TVector result = newVelocity + normal * (0.01f * newVelocity.Length());

	if (Dot(result, normal) <= 0.0f && result.LengthSquared() > 0.001f)
	{
		Warning(WARNING_Programming, TString("Invalid rebound velocity"));
	}




	return result;
}






float TGO::GetElapsedTimeThisFrame()
{
	if (gGame)
		return gGame->m_elapsed;
	return 0.0f;
}


float TGO::GetTotalElapsedGameTime()
{
	if (gGame)
		return gGame->m_pManagerTime->totalElapsedGameTime;
	return 0.0f;
}


float TGO::GetTotalElapsedGameTimeWithPause()
{
	if (gGame)
		return gGame->m_pManagerTime->totalElapsedGameTimeWithPause;
	return 0.0f;
}


bool TGO::InTimeFreezeMode()
{
	if (gGame)
		return gGame->m_pManagerTime->inTimeFreezeMode;
	return false;
}









float TGO::Time_GetTrueElapsed()
{
	if (gGame)
		return gGame->m_pManagerTime->GetTrueElapsed();
	return 0.0f;
}


bool TGO::FullFrameHasElapsed()
{
	return gGame->m_fullFrameElapsed;
}


float TGO::Time_GetModifiedElapsed()
{
	if (gGame)
		return gGame->m_pManagerTime->GetModifiedElapsed();
	return 0.0f;
}






































































void TGO::CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat)
{
	TManager_Object::CreateObjectTimer(pObject, handle, milisecondDelay, continuallyRepeat);
}












bool TGO::Object_IsPersistent(IObject* pObject)
{
	return gGame->m_pManagerObject->IsObjectPersistent(pObject);
}


void TGO::Object_UpdateManagerFlags(IObject* pObject)
{
	if (gGame && gGame->m_pManagerObject)
		gGame->m_pManagerObject->UpdateInstanceManagerFlags(pObject);
}
static IObject* s_dSpawnStack[32];


IObject* TGO::Object_Spawn(TTypeInfoPrim id, IObject* pOwner, const TMatrix4& matrix) // NONMATCHING: needs PushCrashDataContext and PopCrashDataContext in EGInterface.h for inlined spawn
{

	TScriptDef* pCreationDef = TInstanceManager::FindScriptDef(id);
	if (!pCreationDef)
	{
		if (id != TTypeInfoPrim())
		{
			Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", id.m_nID));
		}
		return 0;
	}
	return Object_Spawn(pCreationDef, pOwner, matrix);
}


IObject* L_ObjectSpawn(TScriptDef* pDef, IObject* pOwner, const TMatrix4& matrix)
{
	IObject* pDst = static_cast<IObject*>(TInstanceManager::CreateInstance(pDef));

	if (!pDst)
		return 0;

	pDst->Mtx_SetWorld(matrix);
	if (gGame)
	{
		if (pOwner)
		{
			s_dSpawnStack[s_nSpawnStack++] = pDst;
			bool status = gGame->m_pManagerObject->Add_Owned(pDst, pOwner);
			--s_nSpawnStack;
			if (!status)
				return 0;
		}
		else
		{
			s_dSpawnStack[s_nSpawnStack++] = pDst;
			bool status = gGame->m_pManagerObject->Add_Dynamic(pDst, true, true);
			--s_nSpawnStack;
			if (!status)
				return 0;
		}
	}
	return pDst;
}


// IObject* TGO::Object_Spawn(TScriptDef* pDef, IObject* pOwner, const TMatrix4& matrix) // NONMATCHING: needs TEInterface::PushCrashDataContext and PopCrashDataContext in EGInterface.h
// {
// 	char desc[256];

// 	sprintf(desc, "Spawn %s (from %s)", pDef->m_szScript, pOwner ? pOwner->GetScriptName() : "unowned");
// 	TCrashDataContext save = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, pOwner ? pOwner->id : 0, desc));
// 	IObject* pReturn = L_ObjectSpawn(pDef, pOwner, matrix);
// 	IStandard->base.pIF->PopCrashDataContext(save);

// 	return pReturn;
// }


IObject* TGO::Object_SpawnBegin(TTypeInfoPrim id)
{

	TScriptDef* pCreationDef = TInstanceManager::FindScriptDef(id);
	if (!pCreationDef)
	{
		if (id != TTypeInfoPrim())
		{
			Warning(WARNING_Programming, TString("Unable to create IInstance - unknown runtime ID: %d", id.m_nID));
		}
		return 0;
	}
	return static_cast<IObject*>(TInstanceManager::CreateInstance(pCreationDef));
}



IObject* TGO::Object_SpawnBegin(TScriptDef* pDef)
{
	return static_cast<IObject*>(TInstanceManager::CreateInstance(pDef));
}











// bool TGO::Object_SpawnEnd(IObject* pObject, IObject* pOwner, const TMatrix4& matrix, bool allowInitInLevel) // NONMATCHING: needs TEInterface::PushCrashDataContext and PopCrashDataContext in EGInterface.h
// {
// 	if (!gGame)
// 		return false;









// 	pObject->Mtx_SetWorld(matrix);
// 	if (pOwner)
// 	{
// 		s_dSpawnStack[s_nSpawnStack++] = pObject;

// 		char desc[256];
// 		sprintf(desc, "SpawnEnd %s (from %s)", pObject->GetScriptName(), pOwner->GetScriptName());
// 		TCrashDataContext save = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, pOwner->id, desc));


// 		bool status = gGame->m_pManagerObject->Add_Owned(pObject, pOwner);

// 		IStandard->base.pIF->PopCrashDataContext(save);

// 		--s_nSpawnStack;
// 		if (!status)
// 			return false;
// 	}
// 	else
// 	{
// 		s_dSpawnStack[s_nSpawnStack++] = pObject;

// 		char desc[256];
// 		sprintf(desc, "SpawnEnd %s (unowned)", pObject->GetScriptName());
// 		TCrashDataContext save = IStandard->base.pIF->PushCrashDataContext(TCrashDataContext(CRASH_USER, pObject->id, desc));

// 		bool status = gGame->m_pManagerObject->Add_Dynamic(pObject, true, allowInitInLevel);

// 		IStandard->base.pIF->PopCrashDataContext(save);

// 		--s_nSpawnStack;
// 		if (!status)
// 			return false;
// 	}
// 	return true;
// }


bool TGO::Object_Damage(IObject* pObject, const TGDamage& damage) // NONMATCHING: Object_Destroy stays out of line and the TGHealth copy uses word loads
{






	bool bKilled = false;

	TGHealth after = pObject->m_health;
	after.current -= damage.damage;

	TEventParams_TakeDamage params;
	params.m_pAttacker = damage.pObjectAttacker;
	params.m_pDamage = &damage;
	params.m_healthBefore = &pObject->m_health;
	params.m_healthAfter = &after;
	params.m_bDestroyObject = after.current <= 0.0f;


	pObject->Event_TakeDamage(params);
	pObject->m_health = after;










	if (params.m_bDestroyObject)
	{
		Object_Destroy(pObject, damage.pObject, damage);
		bKilled = true;
	}

	return bKilled;
}


bool TGO::Object_Destroy(IObject* pObject, IObject* pKilledBy, const TGDamage& damage, bool forceDeath)
{


	pObject->Event_ObjectRemoved();

	TEventParams_Die die;
	die.m_allowDeath = true;
	die.m_pKilledBy = pKilledBy;
	die.m_pDamage = &damage;

	if (!pObject->Disabled())
		pObject->Event_Die(die);

	if (forceDeath || die.m_allowDeath)
	{


		pObject->Event_Delete();

		gGame->m_pManagerObject->Delete(pObject);
		return true;
	}
	return false;
}


void TGO::Object_Delete(IObject* pObject)
{


	pObject->Event_Delete();
	gGame->m_pManagerObject->Delete(pObject);
}


bool TGO::Object_DestroyDelayed(IObject* pObject, float time, const TGDamage& damage)
{
	TEventParams_InitiateDeath death;


	death.m_delayTime = time;
	death.m_disallow = false;
	death.m_pDamage = &damage;
	pObject->Event_InitiateDeath(death);
	if (!death.m_disallow)
	{
		if (death.m_delayTime <= 0.0f)
			Object_Destroy(pObject, 0, damage);
		else
			TManager_Object::CreateDeathTimer(pObject, (int)(1000.0f * death.m_delayTime), damage);
		return true;
	}

	return false;
}






































































TVector TGO::GetEyeLocation(IObject* pObject) // NONMATCHING: scalar saved across the virtual GetCenter call
{


	TVector base = pObject->Mtx_GetPosition();
	if (pObject->m_pPhysics && pObject->m_pPhysics->m_dItem.Length())
	{
		TPBoundInterface* pBound = pObject->m_pPhysics->m_dItem[0].m_pBound;
		if (pBound)
			base += (pBound->GetCenter() - base) * 1.9f;
	}



	return base;
}


static float GetChestHeight(IObject* pObject)
{
	if (pObject->m_pPhysics && pObject->m_pPhysics->m_dItem.Length())
	{
		TPBoundInterface* pBound = pObject->m_pPhysics->m_dItem[0].m_pBound;
		if (pBound)
			return 1.6f * (pBound->GetCenter().y - pObject->Mtx_GetPosition().y);
	}
	return 0.0f;
}




TVector TGO::GetChestLocation(IObject* pObject)
{


	TVector chest = pObject->Mtx_GetPosition();
	chest.y += GetChestHeight(pObject);
	return chest;
}


TVector TGO::GetCenter(IObject* pObject)
{


	if (pObject->m_pPhysics && pObject->m_pPhysics->m_dItem.Length())
	{
		TPBoundInterface* pBound = pObject->m_pPhysics->m_dItem[0].m_pBound;
		if (pBound)
			return pBound->GetCenter();
	}
	return pObject->Mtx_GetPosition();
}




void TGO::GetBoundBox(IObject* pObject, TBoundBox& box)
{
	box.m_vMin = TVectorP(-1, -1, -1);
	box.m_vMax = TVectorP(1, 1, 1);
	if (pObject->m_pPhysics && pObject->m_pPhysics->m_dItem.Length())
	{
		TPBoundInterface* pBound = pObject->m_pPhysics->m_dItem[0].m_pBound;
		if (pBound)
		{
			TPBoundBox BBox = pBound->m_bound;
			box.m_vMin = BBox.min;
			box.m_vMax = BBox.max;
		}
	}
}


IObject* TGO::GetCamera()
{
	TStandardPersistent* pData = TStandardPersistent::Get(false);
	return pData ? pData->m_pMasterCamera : 0;

}


ICameraControlManager* TGO::GetCameraManager()
{
	TStandardPersistent* pData = TStandardPersistent::Get(false);
	return pData ? pData->m_pCameraManager : 0;

}


IObject* TGO::GetPlayer()
{
	IObject* pReturn = 0;

	if (IStandard->base.pIF->pStaticParams && !gGame->m_bNoPlayer)
	{
		if (TStandardPersistent* pData = TStandardPersistent::Get(false))
		{
			pReturn = pData->pCharacter;
		}
	}

	return pReturn;
}


ICharacter* TGO::GetPrimaryCharacter()
{
	return gGame->GetPrimaryCharacter();
}



ICharacter* TGO::GetSecondaryCharacter()
{
	return gGame->GetSecondaryCharacter();
}



void TGO::SetPlayer(ICharacter* player)
{
	ICharacter* pOldPlayer = TStandardPersistent::Get(false)->pCharacter;


	TStandardPersistent::Get(false)->pCharacter = player;
	TStandardPersistent::Get(false)->idCharacter = player->id;

	gGame->m_bNoPlayer = player == 0; // QUIRK: the player ID was read before this null check.

	IMasterCamera* pCam = Interface_MasterCamera();
	pCam->AttachTo(player->id);
	player->SetCamera(pCam);

	if (player)
	{
		IInstance::SetPlayerTransform(&player->Mtx_GetWorld());
	}



	if (pOldPlayer)
	{
		player->SetInputStreamId(pOldPlayer->inputId);
	}
	else
	{

		player->SetInputStreamId(IStandard->base.pIF->pDynamicParams->inputstream);
	}
}



IObject* TGO::GetObject(int id)
{









	return gGame->m_pManagerObject ? gGame->m_pManagerObject->ObjectById(id) : 0;


}


bool TGO::AIDisabled()
{
	return IStandard->base.pIF->pDynamicParams->aiDisabled;
}















bool TGO::GodMode()
{
	return IStandard->base.pIF->pDynamicParams->godMode;
}


bool TGO::UseAttackRanges()
{
	return IStandard->base.pIF->pDynamicParams->useRanges;
}



void TGO::RecomputeSceneAmbient()
{
	if (!ILevelProperties::s_globalInstance || !IStandard->base.pIF->pDynamicParams)
	{
		for (int i = 0; i < 4; ++i)
			s_ambientLightAssign[i].Set(1, 0, 0, 0);
		return;
	}

	for (int i = 0; i < 4; ++i)
	{
		switch (i)
		{
		case 0: s_ambientLightAssign[i] = ILevelProperties::s_globalInstance->m_dynamicMeshAmbientColor; break;
		case 1: s_ambientLightAssign[i] = ILevelProperties::s_globalInstance->m_playerAmbientColor; break;
		case 2: s_ambientLightAssign[i] = ILevelProperties::s_globalInstance->m_characterAmbientColor; break;
		case 3: s_ambientLightAssign[i] = ILevelProperties::s_globalInstance->m_staticMeshAmbientColor; break;
		}




		float consoleAmbient = IStandard->base.pIF->pDynamicParams->preDynamicLight;
		if (s_ambientLightAssign[i].r < consoleAmbient) s_ambientLightAssign[i].r = consoleAmbient;
		if (s_ambientLightAssign[i].g < consoleAmbient) s_ambientLightAssign[i].g = consoleAmbient;
		if (s_ambientLightAssign[i].b < consoleAmbient) s_ambientLightAssign[i].b = consoleAmbient;
	}

}





bool TGO::PlayCinematics() { return true; }






bool TGO::GetWorldBoundBox(TBoundBox& aWorldBound) // NONMATCHING: AddPoint loads the x operands in reverse order
{
	TGridSort* pGrid = TPCollisionSystem::GetPrimarySystem()->m_pGrid;
	if (pGrid)
	{
		aWorldBound.Reset();
		aWorldBound.AddPoint(pGrid->GetDeclaredMin());
		aWorldBound.AddPoint(pGrid->GetDeclaredMax());

		return true;
	}

	return false;
}


































bool TGO::InViewFrustum(const TVector& position, float radius)
{
	if (RunningEngine())
		return IStandard->base.pIF->pEngine->Context_ClipSphere(position, radius) != 1;

	return true;
}


bool TGO::InViewFrustumEntirely(const TVector& position, float radius)
{
	if (!RunningEngine())
		return false;

	unsigned int result = IStandard->base.pIF->pEngine->Context_ClipSphere(position, radius);

	return result == 0 || result == 3;
}


bool TGO::WorldToScreen(TVector2& screen, const TVector& world)
{
	if (RunningEngine())
		return IStandard->base.pIF->pEngine->Context_WorldToScreen(screen, world);

	return false;
}



bool TGO::ScreenToWorld(TVector& world, const TVector2& screen, bool clipNearDepth, float depth)
{
	if (RunningEngine())
		return IStandard->base.pIF->pEngine->Context_ScreenToWorld(world, screen, clipNearDepth, depth);

	return false;
}





// UNWRITTEN: /* static */ unsigned char TGO::Cine_IsBossCutsceneRunning()
// {
//   TArray& cines;
//   int i;






















// }



// UNWRITTEN: /* static */ unsigned char TGO::Cine_IsCutsceneRunning()
// {
//   unsigned char isM05;
//   unsigned char cacheLevel;











// }



















bool TGO::Cine_IsCutsceneSkipping()
{
	return ICutscene::IsCurrentSkipping();
}



bool TGO::Cine_IsCutsceneFastForwarding()
{
	return ICutscene::IsCurrentFastForwarding();
}






bool TGO::Cine_WasLastCutsceneSkipped() { return ICutscene::s_bLastCutsceneWasSkipped; }





























void TGO::Cine_SetStreamTime(float t) { s_streamCinematicTime = t; }





float TGO::Cine_GetStreamTime() { return s_streamCinematicTime; }








void TGO::DumpTimerHierarchy() { }



bool TGO::WasRenderedThisFrame(IObject* pObject)
{
	return pObject->m_lastFrameRendered == TRenderManager::Get()->GetFrameNumber();
}


bool TGO::WasRenderedLastFrame(IObject* pObject)
{
	return pObject->m_lastFrameRendered == TRenderManager::Get()->GetFrameNumber() - 1;
}


bool TGO::ConsideredOnscreen(IObject* pObject)
{
	return pObject->m_lastFrameRendered >= TRenderManager::Get()->GetFrameNumber() - 1;
}













void TGO::SetPauseScreenDelayCount(int count) { s_pauseScreenDelayCount = count; }

















void TGO::FreezeGame(bool bActive, bool pauseSound, bool bFreezeMusic)
{
	FreezeCamera(bActive);
	gGame->m_bFrozen = bActive;
	if (bActive)
	{

		TimeScalePush(0, 0.0f);
		if (pauseSound)
			g_pGInterface->pSound->FreezeAll(true, bFreezeMusic);
		s_soundVolumeCache = gGame->m_soundScale;
		ScaleSoundVolume(1.0f);
	}
	else
	{

		TimeScalePop(0);
		ScaleSoundVolume(s_soundVolumeCache);
		if (pauseSound)
			g_pGInterface->pSound->FreezeAll(false, true);
	}


	for (int ndx = 0; ndx < INPUT_STREAM_COUNT; ++ndx)
	{
		INPUT_DEVICE device;
		unsigned char devID;
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetStreamDeviceInfo((INPUT_STREAM)ndx, &device, &devID);
		g_pGInterface->pInput->SetMotorSpeed(device, devID, 0.0f, 0.0f);
	}
}


bool TGO::IsGameFrozen()
{
	return gGame->m_bFrozen || gGame->m_pManagerTime->inTimeFreezeMode;
}











void TGO::EnableHUD(bool enabled) { s_hudEnabled = enabled; }









bool TGO::SetRelativeObjectTickOrder(IObject* pTickFirst, IObject* pTickAfter)
{
	if (!pTickFirst || !pTickAfter || pTickFirst == pTickAfter || pTickFirst->managerSortOrder != pTickAfter->managerSortOrder)
		return false;

	return gGame->m_pManagerObject->SetTickOrder(pTickFirst, pTickAfter);
}




void TGO::FreezeCamera(bool bFreeze)
{
	IMasterCamera* pCamera = static_cast<IMasterCamera*>(GetCamera());
	if (pCamera)
		pCamera->SetPositionLocked(bFreeze);
}
void TGO::ResetCamera(TVector* dir, bool bSnap, bool bFacePlayer, float resetRate)
{
	IMasterCamera* pCamera = static_cast<IMasterCamera*>(GetCamera());

	pCamera->ResetCamera(dir, bSnap, bFacePlayer, resetRate);
}
bool TGO::CameraFrozen()
{
	IMasterCamera* pCamera = static_cast<IMasterCamera*>(GetCamera());
	if (pCamera)
		return pCamera->IsPositionLocked();

	return false;
}













void TGO::Collision_GlobalExcludeFlags(unsigned int type) { TGridSort::s_globalExcludeFlags = type; }








void TGO::Collision_SetParams(IObject* pObject, unsigned int mode, unsigned int globalIgnoreClasses)
{
	if (!s_physicsEngineEnabled)
		return;



	if (!pObject->m_pPhysics)
	{


























		pObject->m_pPhysics = new TIC_Physics(pObject, mode, TPCollisionSystem::GetPrimarySystem());
		pObject->m_pPhysics->EnableAll(!pObject->Ghosted());

	}
	else
		pObject->m_pPhysics->m_mode = mode;

	pObject->m_pPhysics->m_globalIgnoreCollisions = globalIgnoreClasses;
}
















void TGO::Object_SetMovedBy(IObject* pObject, IObject* pMovedBy)
{
	pObject->m_pPhysics->m_pMovedBy = pMovedBy;
}


void TGO::Collision_Enable(IObject* pObject, bool status, int handle)
{




	pObject->m_pPhysics->m_dItem[handle].Enable(status, pObject->m_pPhysics);
}




bool TGO::Collision_Enabled(IObject* pObject, int handle)
{
	return pObject->m_pPhysics->Enabled(handle);
}


void TGO::Collision_EnableAll(IObject* pObject, bool status)
{


	if (pObject->m_pPhysics)
	{

		pObject->m_pPhysics->EnableAll(status);
	}
}


void TGO::Collision_EnableEach(IObject* pObject, bool status)
{
	if (pObject->m_pPhysics)
	{
		for (int ii = pObject->m_pPhysics->Count() - 1; ii >= 0; --ii)
		{
			pObject->m_pPhysics->m_dItem[ii].Enable(status, pObject->m_pPhysics);
		}
	}
}


bool TGO::Collision_Enabled(IObject* pObject)
{




	if (pObject->m_pPhysics)
		return pObject->m_pPhysics->Enabled();

	return false;
}


int TGO::Collision_Create(IObject* pObject, const TCollisionParams& pParams)
{

	return s_physicsEngineEnabled ? pObject->m_pPhysics->Create(pParams) : 0;











}


TCollisionParams* TGO::Collision_Get(const IObject* pObject, int handle)
{


	if (!pObject->m_pPhysics || handle < 0 || handle >= pObject->m_pPhysics->Count())
		return 0;




	return pObject->m_pPhysics->Get(handle);

}






void TGO::Collision_InitPhysics(IObject* pObject)
{
	gGame->m_pManagerObject->Physics_InitObject(pObject);
}











bool TGO::Collision_Update(IObject* pObject, const TCollisionParams& pParams)
{
	return pObject->m_pPhysics->Update(pParams);
}

























void TGO::Collision_UpdateCapsules(IObject* pObject, int handle, const TCapsulesTrivialBoundData& trivialBound, bool bFirstTime)
{
	pObject->m_pPhysics->UpdateCapsules(handle, trivialBound, bFirstTime);
}











TVector TGO::Collision_GetCenter(IObject* pObject, int handle)
{




	TPBoundInterface* pBound = pObject->m_pPhysics->m_dItem[handle].m_pBound;



	if (pBound)
		return pBound->GetVolumeCenter();
	return pObject->Mtx_GetPosition();
}


// TTextureProperties* TGO::Collision_GetSurfaceFlags(int id, TSurfaceMini* pOutput) // NONMATCHING: needs TSurfaceMini in EGlobalSurface.h
// {


// 	if (pOutput)
// 	{
// 		if (id >= 0)
// 		{
// 			TTextureProperties* pTextureProperties = gGame->m_pManagerObject->Surface_GetMini(*pOutput, id);

// 			if (pTextureProperties)
// 				return pTextureProperties;
// 		}
// 		else
// 		{

// 			pOutput->flags = 0;
// 			pOutput->attachmentIndex = -1;
// 			pOutput->attachmentCount = 0;
// 			pOutput->textureIndex = -1;
// 		}
// 	}
// 	return 0;
// }



















TSurfaceManager* TGO::GetSurfaceManager()
{
	if (gGame && gGame->m_pManagerObject)
		return gGame->m_pManagerObject->GetSurfaceManager();
	return 0;
}



// void TGO::GetAttachments(TArray<IObject*>& dOutput, const TSurfaceMini& input) // NONMATCHING: needs TSurfaceManager and TSurfaceMini in EGlobalSurface.h
// {
// 	TSurfaceManager* pManager = gGame->m_pManagerObject->GetSurfaceManager();

// 	if (!pManager || !pManager->dSurfaceAttachmentID)
// 		return;

// 	for (int i = 0; i < input.attachmentCount; ++i)
// 	{

// 		IObject* pObj = gGame->m_pManagerObject->ObjectById(pManager->dSurfaceAttachmentID[input.attachmentIndex + i]);
// 		if (pObj)
// 			dOutput.Add(pObj);
// 	}
// }


// UNWRITTEN: /* static */ unsigned char TGO::Collision_PositionObjectInValidSpace(IObject* pObject, bool bFindClosest, bool checkY)
// {
//   TPBoundCylinder* pBound;
//   float r;
//   float h;
//   float dim;
//   TVector center;
//   TVector offset;
//   TVector closestOffset;
//   float closestDistance;
//   unsigned char bFoundClosest;
//   unsigned int startClocks;
//   float iMultiplier;
//   int iterations;
//   int i;
//   float v;
//   int a;
//   float s;
//   float m;
//   TCollision coll;
//   TMatrix4 m;
//   TVector valid;
//   TVector solid;
//   TVector impact;
//   float distance;
//   TMatrix4 m;




















































































// }


















// UNWRITTEN: /* static */ unsigned char TGO::TestCollision_LineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject*>* pdpIgnore, int* pSubHandleIndex, bool bAutomaticallyCollideWithScene)
// {
//   TCollisionStats* pStats;
//   TCollisionInterface* pInterface;
//   TPCollision output;
//   TArray dpRepIgnore;
//   int lLen;
//   int i;


























































































// }


bool TGO::TestCollision_LongLineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject*>* pdpIgnore, int* pSubHandleIndex, bool bAutomaticallyCollideWithScene, int numSegs) // NONMATCHING: numSegs stays in fp across the trace and the segment endpoint copy folds
{




	TVector dir = p2 - p1;
	float totalLen = dir.Length();
	dir.Normalize();

	float segLen = totalLen / numSegs;
	TVector p1prime = p1;
	TVector stepper = dir * segLen;
	TVector stepperScaled = dir * (1.02f * segLen);

	for (int seg = 0; seg < numSegs; ++seg)
	{
		TVector p2prime;

		if (seg == numSegs - 1)
			p2prime = p2;
		else
			p2prime = p1prime + stepperScaled;

		if (TestCollision_LineTrace(coll, p1prime, p2prime, radius, physicsClass, pHitObject, pOutput, pdpIgnore, pSubHandleIndex, bAutomaticallyCollideWithScene))
		{

			return true;
		}
		p1prime += stepper;
	}











	return false;
}



// UNWRITTEN: /* static */ unsigned char TGO::TestCollision_LineTrace(IObject* pTestAgainst, TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int nPhysicsClassesToTestFor, bool bCollideIfGhosted, int* pSubHandleIndex)
// {
//   TCollisionStats* pStats;
//   unsigned char collided;
//   int i;
//   TPCollision output;





























































// }


// UNWRITTEN: /* static */ unsigned char TGO::TestCollision_CylinderTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, float height, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, int* pSubHandleIndex, char*, int)
// {
//   TCollisionStats* pStats;
//   TPCollision output;

















































// }






































































































// UNWRITTEN: /* static */ unsigned char TGO::TestCollision_BlockedMovement(TEventParams_Bump* dst, IObject* pObject, const TVector& delta, const TMatrix4* pModifyStartingPosition, const bool& bOverideTestAgainstToSolidObject)
// {
//   TPCollisionSystem* pSystem;
//   TIC_Physics* pPhysics;
//   unsigned char collided;
//   TPCollision soonest;
//   int mySubHandle;
//   int otherSubHandle;
//   int myHandle;
//   int otherHandle;
//   int i;
//   TPBoundCylinder* pBound;
//   TCollisionStats* pStats;
//   TVector p1;
//   TVector p2;
//   TPCollision coll;
//   TMatrix4 targetMatrix;

















































// }


bool TGO::TestCollision_NearGround(TEventParams_Bump* dst, IObject* pObject, float distance, const TMatrix4* pModifyStartingPosition) // NONMATCHING: IsTypeOf arguments are scheduled in the opposite order
{


	if (TestCollision_BlockedMovement(dst, pObject, TVector(0, -distance, 0), pModifyStartingPosition, true))
	{

		if (dst)
		{
			ICharacter* pCharacter = rtti_cast<ICharacter>(pObject);

			if (pCharacter && dst->m_hitWorld)
			{


				if (!dst->m_world.m_surfaceFlags && (pCharacter->pScriptData->flags & 0x400))
					pCharacter->m_floorNormal = TVector(0, 1, 0);
				else
				{



					if (dst->m_normal.y < 0.71f)
					{
						if ((dst->m_world.m_contactPoint - pCharacter->m_lastGroundContactPoint).LengthSquared() < 0.1f)
						{
							++pCharacter->m_sameSlopedContactPointCount;
							if (pCharacter->m_sameSlopedContactPointCount >= 10)
							{

								pCharacter->m_floorNormal = TVector(0, 1, 0);
								pCharacter->m_floorSurfaceFlags = 0;
								return true;
							}
						}


						else if (dst->m_world.m_contactPointValid)
							pCharacter->m_lastGroundContactPoint = dst->m_world.m_contactPoint;
					}

					pCharacter->m_floorNormal = dst->m_normal;
				}
				pCharacter->m_sameSlopedContactPointCount = 0;
				pCharacter->m_floorSurfaceFlags = dst->m_world.m_surfaceFlags;

			}
			else
				dst->m_normal = TVector(0, 1, 0);

		}
		return true;
	}

	return false;
}
























bool TGO::TestCollision_ObjectInSolid(IObject* pObject, unsigned int type, TVector* pAdjustment) // NONMATCHING: compiler hoists both RTTI addresses out of the bound loop
{


	TIC_Physics* pPhysics = pObject->m_pPhysics;
	if (pPhysics)
	{


		for (int i = 0; i < pPhysics->m_dItem.Length(); ++i)
		{
			TPBoundCylinder* pBound = rtti_cast<TPBoundCylinder>(pPhysics->m_dItem[i].m_pBound);

			if (pBound)
			{
				if (!pBound->m_enabled || !(type & pBound->flags.m_fTestAgainst))
					continue;

				if (pAdjustment)
				{
					TMatrix4 m = pBound->m_tm;
					m.rl += *pAdjustment;
					pBound->SetTransform(m);
				}


				TArray<TPBoundInterface*> dList;
				pPhysics->m_overlapDetectionMode = 1;
				TPCollisionSystem::GetPrimarySystem()->Query_OverlappingObjects(dList, type, pBound, 0, 0, true);
				pPhysics->m_overlapDetectionMode = 0;





				for (int i = dList.Length() - 1; i >= 0; --i)
					if (dList[i] && !(dList[i]->flags.m_fClass & type))
						dList.Remove(i);


				if (pAdjustment)
				{
					TMatrix4 m = pBound->m_tm;
					m.rl -= *pAdjustment;
					pBound->SetTransform(m);
				}


				for (int i = 0; i < dList.Length(); ++i)
				{
					if (!dList[i])
						return true;

					if (!dList[i]->m_pOwner)
						return true;

					if (static_cast<TIC_Physics*>(dList[i]->m_pOwner->m_pOwner)->m_pObject->m_bCollideWithObjects)
						return true;
				}
			}
			else
			{

				TPBoundSphere* pSphere = rtti_cast<TPBoundSphere>(pPhysics->m_dItem[i].m_pBound);
				if (pSphere)
				{
					if (!pSphere->m_enabled || !(type & pSphere->flags.m_fTestAgainst))
						continue;
					TVector center = pSphere->GetCenter();

					if (pAdjustment)
						center += *pAdjustment;
					return TestCollision_PointInSolid(center, pSphere->m_radius, (type & 4) != 0, 0);
				}
			}

		}
	}
	return false;
}


bool TGO::TestCollision_PointInSolid(const TVector& location, float radius, bool testAgainstLocalBSPs, unsigned int typeOverride)
{
	return TPCollisionSystem::GetPrimarySystem()->Query_PointInSolid(location, radius, true, testAgainstLocalBSPs, typeOverride);
}




int TGO::TestCollision_GetSectorOfPoint(const TVector& location) { return g_pGInterface->pCollision->QuerySector(location); }


int TGO::Lookup_SectorToSegment(int iSector)

{
	if (!gGame)
		return -1;

	ISectorInfo* pSector = gGame->m_pManager_Map->GetSectorInfo(iSector);
	if (!pSector)
		return -1;

	return pSector->indexSegment;
}


ISectorInfo* TGO::TestCollision_GetSectorInfoOfPoint(const TVector& location)
{
	return gGame ? TestCollision_GetSectorInfoOfSector(TestCollision_GetSectorOfPoint(location)) : 0;
}

ISectorInfo* TGO::TestCollision_GetSectorInfoOfSector(int idxSector)

{
	return gGame ? gGame->m_pManager_Map->GetSectorInfo(idxSector) : 0;
}


// EPointType TGO::TestCollision_PointTest(const TVector& p, const IObject*) // NONMATCHING: needs EPointType in collision interface
// {

// 	int iSector = TestCollision_GetSectorOfPoint(p);


// 	return iSector < 0 ? SOLID_POINT : AIR_POINT;












































// }

IObject* TGO::GetObjectByName(const TIDString& name)
{
	const TArray<IObject*>& dpAll = gGame->m_pManagerObject->GetAllObjects();
	for (int j = 0, end = dpAll.Length(); j != end; ++j)
		if (dpAll[j]->m_instanceName == name)
			return dpAll[j];
	return 0;
}
































// UNWRITTEN: /* static */ unsigned char TGO::TestCollision_IsDynamicallyWalkable(TCollision* pOutput, const TVector& v1, const TVector& v2, float radius, float height)
// {
//   TCollisionStats* pStats;
//   TPCollision coll;












// }



void TGO::Collision_CalculateResponse(const TCollisionResponseParams& aParams, TVector& vVelocityResult, TRotation& rotResult) // NONMATCHING: random bounce, projection and angular velocity temporaries
{






	vVelocityResult.Set(0, 0, 0);
	rotResult.axis.Set(0, 0, 0);
	rotResult.angle = 0;


	TVector vDeltaVRandom(0, 0, 0);
	TVector vDeltaAVRandom(0, 0, 0);
	if (aParams.fRandomness > 0.001f)
	{





		const float fMaxCross = 0.5f;
		TVector vBounce;
		float fDot;
		do
		{



			vBounce = RandNormal();

			fDot = Dot(vBounce, aParams.vNormal);
			if (fDot < 0)
			{
				fDot = -fDot;






				vBounce = -(aParams.vNormal * Dot(aParams.vNormal, vBounce)) + Cross(aParams.vNormal, vBounce);
			}
		} while (fDot < fMaxCross);


		vDeltaVRandom = vBounce.Normal() * aParams.vVelocity.Length();



		TVector vAxis = RandNormal();


		float fAngle = Rand(50.0f);

		vDeltaAVRandom = vAxis * fAngle;
	}


	TVector vRadius = aParams.vCollisionPoint - aParams.vCenterOfMass;

	TVector vIncomingNormal = aParams.vNormal * Dot(aParams.vVelocity, aParams.vNormal);
	TVector vIncomingPlanar = aParams.vVelocity - vIncomingNormal;

	TVector vDeltaVNormal(0, 0, 0);
	TVector vDeltaVPlanar(0, 0, 0); // QUIRK: the planar velocity adjustment stays zero in both response paths.
	TVector vDeltaAV(0, 0, 0);

	if (aParams.fRandomness < 0.99999f)
	{
		if (vRadius.IsZero())
		{








			vDeltaVNormal = vIncomingNormal * -2.0f;





			float fDeltaSpeed = vDeltaVNormal.Length();
			float fAngle = fDeltaSpeed / 50.0f;
			TVector vAxis = Cross(vDeltaVNormal, aParams.vNormal).Normal();

			vDeltaAV = vAxis * fAngle;
		}
		else
		{


			TVector vAdjNormal = vRadius.Normal();


			TVector vAngularV0 = aParams.rotAngularVelocity.axis;
			vAngularV0 = vAngularV0.Normal();
			vAngularV0 *= 0.017453292f * aParams.rotAngularVelocity.angle;


			TVector vXAV0 = Cross(vAngularV0, vRadius);


			TVector vPointTotalV0 = aParams.vVelocity + vXAV0;


			TVector vPointParallel = Project(vPointTotalV0, vAdjNormal);
			TVector vPointPerpendicular = vPointTotalV0 - vPointParallel;










			vDeltaVNormal = vPointParallel * -2.0f;


			vDeltaAV = Cross(vPointPerpendicular, vRadius);



			vDeltaAV = -vDeltaAV.Normal() * 6.283185307179586f * vRadius.Length() * vPointParallel.Length();

			float fRatio = vDeltaAV.Length() / vAngularV0.Length();



			if (fRatio > 1)
				vDeltaAV -= vAngularV0 * 0.6f;
		}
	}













	float frictionStopEffect = aParams.fFrictionStopEffect;
	if (frictionStopEffect == -1)
		frictionStopEffect = 1.0f - aParams.fElasticity;











	TVector randProportionalRandomV = vDeltaVRandom * aParams.fElasticity * aParams.fRandomness;






	TVector normalComponent = (vIncomingNormal + vDeltaVNormal) * aParams.fElasticity;




	TVector planarComponent = (vIncomingPlanar + vDeltaVPlanar) * frictionStopEffect;


	TVector randProportionalPhysicalV = (normalComponent + planarComponent) * (1.0f - aParams.fRandomness);



	vVelocityResult = randProportionalPhysicalV + randProportionalRandomV;



	TVector vAVResult = vDeltaAV * (1.0f - aParams.fRandomness) + vDeltaAVRandom * aParams.fRandomness;
	rotResult = aParams.rotAngularVelocity;
	rotResult += TRotation(vAVResult.Normal(), 57.29578f * vAVResult.Length());
	rotResult.angle *= aParams.fElasticity;





	if (vVelocityResult.Length() > aParams.fMaxSpeed)
	{
		vVelocityResult = vVelocityResult.Normal() * aParams.fMaxSpeed;
	}

	if (rotResult.angle > aParams.fMaxAngleDegrees)
	{
		rotResult.angle = aParams.fMaxAngleDegrees;
	}
}





























IObject* TGO::Hier_GetParent(IObject* pObject) { return pObject->m_pParent; }



bool TGO::Hier_SetParent(IObject* pParent, IObject* pChild)
{


	if (pChild->m_pParent == pParent)
		return true;





	if (pChild->m_waitingForDeletion)
	{

		if (pChild->m_pParent)
			pChild->m_pParent->m_dChildren.RemoveItem(pChild);
		return false;
	}

	if (pParent)
	{


		if (pParent->m_waitingForDeletion)
			return false;
	}




	if (pChild->m_pParent)
	{
		IObject* pOldParent = pChild->m_pParent;



		{
			TEventParams_LoseParent params;
			params.m_pObject = pChild->m_pParent;
			pChild->Event_LoseParent(params);
		}

		{
			TEventParams_LoseChild params;
			params.m_pObject = pChild;
			pOldParent->Event_LoseChild(params);
		}

		pOldParent->m_dChildren.RemoveItem(pChild);
		pChild->m_pParent = 0;
	}

	if (pParent)
	{

		{
			TEventParams_GainParent params;
			params.m_pObject = pParent;
			if (!pChild->Event_GainParent(params))
				return false;
		}

		{
			TEventParams_GainChild params;
			params.m_pObject = pChild;

			pParent->Event_GainChild(params);
		}







		pParent->m_dChildren.Add(pChild);
	}

	pChild->m_pParent = pParent;
	return true;
}


void TGO::Hier_FreeChildren(IObject* pObject)
{
	while (pObject->m_dChildren.Length())
		Hier_SetParent(0, pObject->m_dChildren[pObject->m_dChildren.Length() - 1]);
}





#include "CollisionHandle.h"
class TEventParams_MovedRelative
{
public:
	TVector worldDelta;
};


void TGO::MoveRelative(IObject* pObject, float dynamicsTime, const TVector& _worldDelta, const TRotation* pExtraRotation, bool checkForCollisions) // NONMATCHING: movement and collision setup inlining
{













	if (pObject->m_beingMoved)
		return;

	TVector worldDelta(_worldDelta);





	if (!worldDelta.IsValid())
	{
		worldDelta = TVector(0, 0, 0);
	}

	if (!pObject->m_velocity.IsValid())
	{
		pObject->m_velocity = TVector(0, 0, 0);
	}



	TVector velocityDelta(0, 0, 0);

	TRotation rotation;
	if (pExtraRotation)
		rotation = *pExtraRotation;

	TIC_Physics* pPhysics = pObject->m_pPhysics;
	if (dynamicsTime != 0 && pPhysics && !pPhysics->m_ignoreDynamics)
	{
		if (pObject->m_enableGravity)
		{
			pObject->m_velocity.y += pObject->m_scaleGravity * (dynamicsTime * gGame->GetGravity());
		}

		velocityDelta = pObject->m_velocity * dynamicsTime;
	}




	if (MAbs(pObject->m_velocity.y) > 20000)
	{

		Object_Delete(pObject);
		return;
	}




	if (rotation.angle != 0)
	{
		if (pPhysics && !pPhysics->AllowNonverticalRotation())
		{
			float dot = rotation.axis.y;
			if (MAbs(dot) != 1)
			{
				if (dot > 0)
					rotation.axis.Set(0, 1, 0);
				else
					rotation.axis.Set(0, -1, 0);

				rotation.angle *= MAbs(dot);
			}
		}
	}


	TVector parentDelta = velocityDelta + worldDelta;



	const float closeToZero = 0.0001f;
	float sum = MAbs(parentDelta.x) + MAbs(parentDelta.y) + MAbs(parentDelta.z);
	bool updateRotationOnly = false;

	if (sum < closeToZero)
	{
		if (rotation.angle == 0)
		{
			if (pPhysics)
			{
				static TArray<IObject*> dSurfaceContacted;
				dSurfaceContacted.Clear();
				pPhysics->CallPostPhysics(dSurfaceContacted);
				pPhysics->ApplyContactSurfaces(dSurfaceContacted);
			}





			return;
		}

		updateRotationOnly = true;
	}


	TRotation parentRotation = rotation;









	pObject->m_beingMoved = true;
	if (pPhysics)
	{

		TPCollisionSystem* pSystem = TPCollisionSystem::GetPrimarySystem();


		pPhysics->m_tickVelocity = pObject->m_velocity;
		pPhysics->m_tickDeltaOffset = worldDelta;
		if (rotation.angle != 0)
			pPhysics->m_tickDeltaRot = rotation.ToQuat();
		else
			pPhysics->m_tickDeltaRot.Set(0, 0, 0, 1);





		TEventParams_MovedRelative movementParams;
		movementParams.worldDelta = worldDelta; // QUIRK: movement data is stored but the event is never sent.



		TMatrix4 targetMatrixStackFrame;
		pPhysics->m_pTargetMatrix = &targetMatrixStackFrame;

		TPRep* pRep = 0;




		if (!updateRotationOnly)
		{




			pRep = pPhysics->Phys_Setup(dynamicsTime, 0);
		}










		if (checkForCollisions && pRep && pRep->Enabled())
		{
			const TMatrix4& tmParentOriginal = pObject->Mtx_GetWorld();




			TCollisionHandler::m_time = dynamicsTime;
			TCollisionHandler::s_character = (pObject->managerFlags & 0x100) ? static_cast<ICharacter*>(pObject) : 0;

			bool bCollisionOccurred;
			if (pPhysics->m_globalIgnoreCollisions)
			{



				TGridSort::s_globalExcludeFlags = pPhysics->m_globalIgnoreCollisions;
				bCollisionOccurred = pSystem->Frame_Process(pRep, dynamicsTime);
				TGridSort::s_globalExcludeFlags = 0;
			}
			else
			{


				bCollisionOccurred = pSystem->Frame_Process(pRep, dynamicsTime);
			}
			TCollisionHandler::s_character = 0;




			if (bCollisionOccurred)
			{


				Transform_GetDelta(tmParentOriginal, pObject->Mtx_GetWorld(), parentDelta, parentRotation);
			}
		}
		else
		{


			TMatrix4 matrix = pObject->Mtx_GetWorld();
			if (rotation.angle != 0)
				*matrix.Get_Matrix3() *= rotation.ToMatrix();

			if (!updateRotationOnly)
				matrix.rl += parentDelta;

			pPhysics->SetMatrix(matrix);
		}
		pPhysics->m_pTargetMatrix = 0;
	}







	else
	{


		TMatrix4 matrix = pObject->Mtx_GetWorld();
		if (rotation.angle != 0)
			*matrix.Get_Matrix3() *= rotation.ToMatrix();
		matrix.rl += parentDelta;
		pObject->Mtx_SetWorld(matrix);

		TEventParams_MovedRelative movementParams;

		movementParams.worldDelta = velocityDelta + worldDelta; // QUIRK: the nonphysics path also builds the unused event.
	}


	pObject->m_beingMoved = false;














	if (pObject->m_dChildren.Length())
	{



		const TVector& parentLocation = pObject->Mtx_GetWorld().rl;
		TMatrix3 rotMatrix;
		bool identityRotation = false;

		if (parentRotation.angle != 0)
		{
			rotMatrix = parentRotation.ToMatrix();
		}
		else
		{
			rotMatrix.Identity();
			identityRotation = true;
		}



		static TArray<int> validationList;

		int start = validationList.Length();
		for (int i = 0; i < pObject->m_dChildren.Length(); ++i)
			validationList.Add(pObject->m_dChildren[i]->GetID());
		int end = validationList.Length();

		for (int i = start; i < end; ++i)
		{
			IObject* child = GetObject(validationList[i]);

			if (child)
			{
				if (pObject->m_dChildren.Contains(child))
				{
					TVector relative = child->Mtx_GetWorld().rl - (parentLocation - parentDelta);
					TVector newRelative;
					if (!identityRotation)
						newRelative = rotMatrix * relative + parentDelta;
					else
						newRelative = relative + parentDelta;

					TVector delta = newRelative - relative;

					if (child->m_pPhysics)
						child->m_pPhysics->m_ignoreDynamics = true;
					child->m_beingMovedByParent = true;
					MoveRelative(child, dynamicsTime, delta, &rotation, checkForCollisions);

					child->m_beingMovedByParent = false;
					if (child->m_pPhysics)
						child->m_pPhysics->m_ignoreDynamics = false;
				}
			}
		}
		for (int i = end - 1; i >= start; --i)
			validationList.Remove(i);
	}
}


void TGO::MoveRotate(IObject* pObject, const TRotation& rotation)
{


	MoveRelative(pObject, 0.0f, TVector(0, 0, 0), &rotation, false);
}


void TGO::MoveRotatePan(IObject* pObject, float angle)
{

	MoveRotate(pObject, TRotation(TVector(0.0f, 1.0f, 0.0f), angle));
}


bool TGO::MovePush(IObject* pObject, const TVector& delta, float borrowTime, const TEventParams_Bump* pAssociatedBump) // NONMATCHING: compiler keeps the address of the push flag in s3
{



	TEventParams_PhysicsPush push;
	push.m_pBump = pAssociatedBump;
	push.m_delta = delta;
	push.m_borrowTime = borrowTime;
	push.m_moveWithoutColliding = false;
	pObject->Event_PhysicsPush(push);

	TIC_Physics* pPhysics = pObject->m_pPhysics;
	pPhysics->m_collisionCount = 0;

	pObject->m_pPhysics->m_ignoreDynamics = true;
	if (push.m_moveWithoutColliding)
	{
		TMatrix4 mat(pObject->Mtx_GetWorld());
		mat.rl += delta;
		pObject->Mtx_SetWorld(mat);
	}
	else
	{
		MoveRelative(pObject, borrowTime, delta, 0, true);
	}
	pObject->m_pPhysics->m_ignoreDynamics = false;

	return pPhysics->m_collisionCount == 0;
}


void TGO::MoveTo(IObject* pObject, float dynamicsTime, const TMatrix4& matrix, bool checkForCollisions)
{
	TVector vDelta;
	TRotation rotation;
	Transform_GetDelta(pObject->Mtx_GetWorld(), matrix, vDelta, rotation);

	MoveRelative(pObject, dynamicsTime, vDelta, &rotation, checkForCollisions);
}

























bool TGO::RenderEnabled(IObject* pObject)
{
	if (pObject->Disabled() || pObject->m_waitingForDeletion)
		return false;

	if (pObject->Ghosted())
		return false;

	if (pObject->m_renderDisabler && pObject->m_renderDisabler->m_enabled)
		return false;


	return true;























































}



// bool TGO::RenderHUDEnabled() // NONMATCHING: needs ILetterBox::IsClosed in ILetterBox.h
// {
// 	return IStandard->base.pIF->pDynamicParams->drawHUD && s_hudEnabled &&
// 		!static_cast<ILetterBox*>(ILetterBox::GetSingleton())->IsClosed();

// }



void TGO::SetPortalBlockState(IObject* pObject, int portalId, bool isBlocked)
{
	if (!portalId)
		return;


	if (!s_hPortalBlockState->Contains(portalId))
	{
		TPortalBlockState* pNew = new TPortalBlockState;
		pNew->m_id = portalId;
		s_hPortalBlockState->Insert(portalId, pNew);
	}

	TPortalBlockState* pDst = s_hPortalBlockState->Find(portalId);
	if (isBlocked)
	{
		if (!s_dPortalBlockStateDirty.Contains(pDst))
			s_dPortalBlockStateDirty.Add(pDst);

		pDst->m_dBlocker.Add(pObject);
		pDst->m_dUnblocker.RemoveItem(pObject);
	}
	else
	{
		pDst->m_dBlocker.RemoveItem(pObject);
		pDst->m_dUnblocker.Add(pObject);

		if (!s_dPortalBlockStateDirty.Contains(pDst))
			s_dPortalBlockStateDirty.Add(pDst);
	}
}

























































































void TGO::List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, TScriptDef* pScriptDef, bool includeChildren, unsigned int requiredManagerFlags, bool bIncludeGhosted) // NONMATCHING: cylinder XZ products use opposite FP registers, first load rows differ
{
	s_dDummyList.Clear();
	IObject::Object_QueryList(s_dDummyList, pScriptDef, includeChildren);

	IObject** pScan = s_dDummyList.Begin();
	int n = s_dDummyList.Length();

	if (requiredManagerFlags == 0xffffffff)
	{
		while (n)
		{
			if (!(*pScan)->m_waitingForDeletion && !(*pScan)->Disabled() && proximity.InProximity((*pScan)->Mtx_GetPosition()))
			{
				if (bIncludeGhosted || !(*pScan)->Ghosted())
				{
					dList.Add(*pScan);
				}
			}
			--n;
			++pScan;
		}
	}
	else
	{
		while (n)
		{
			if (!(*pScan)->m_waitingForDeletion && !(*pScan)->Disabled() && ((*pScan)->managerFlags & requiredManagerFlags))
			{
				if (proximity.InProximity((*pScan)->Mtx_GetPosition()))
				{
					if (bIncludeGhosted || !(*pScan)->Ghosted())
					{
						dList.Add(*pScan);
					}
				}
			}
			--n;
			++pScan;
		}
	}
}



void TGO::List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, unsigned int managerFlag) // NONMATCHING: cylinder XZ products use opposite FP registers, first load rows differ
{
	TArray<IObject*>& dSource = gGame->m_pManagerObject->QueryGroup(managerFlag);

	if (proximity.ignoreProximity)
	{
		for (int i = 0; i < dSource.Length(); ++i)
		{
			IObject* obj = dSource[i];

			if (!obj->m_waitingForDeletion && !obj->Disabled() && !obj->Ghosted())
			{




				dList.Add(dSource[i]);
			}

		}
		return;
	}

	s_dDummyList.Clear(); // QUIRK: This overload scans dSource but still clears the shared list.

	IObject** pScan = dSource.Begin();
	int n = dSource.Length();

	while (n)
	{
		if (!(*pScan)->m_waitingForDeletion && !(*pScan)->Disabled() &&
			proximity.InProximity((*pScan)->Mtx_GetPosition()) &&
			!(*pScan)->Ghosted())
		{



			dList.Add(*pScan);
		}


		--n;
		++pScan;
	}
}


void TGO::List_GetTypeNames(TArray<TString>& dName, TTypeInfoPrim runTimeId, bool includeSlayerOnlyInstances)
{
	TScriptDef* pDef;
	if (!(pDef = TInstanceManager::FindScriptDef(runTimeId)))
		return;

	TArray<TScriptDef*> dSearch;
	dSearch.Add(pDef);
	while (dSearch.Length())
	{
		TScriptDef* pPop = dSearch.Pop();

		if (includeSlayerOnlyInstances || pPop->GetDefaultInstance()->IsEditorType())
			dName.Add(TString(pPop->m_szScript));

		for (TScriptDef* pScan = pPop->m_pScriptDefChild; pScan; pScan = pScan->m_pScriptDefNextSibling)
			dSearch.Add(pScan);
	}
}























void TGO::List_GetAllObjects(TArray<IObject*>& dOutput)
{
	dOutput.Add(gGame->m_pManagerObject->GetAllObjects());
}


void TGO::UpdateTouchList(IObject* pObject)
{
	if (!s_physicsEngineEnabled)
		return;




	pObject->m_pPhysics->ReviseTouchList();
}

























void TGO::ScaleSoundVolume(float scale)
{
	if (gGame)
		gGame->m_soundScale = scale;
}


void TGO::ScaleSFXVolume(float scale)
{
	if (gGame)
		gGame->m_SFXScale = scale;
}
















int TGO::PlaySound(void* sample, const TSoundParams& params, unsigned int slot, IObject* pAssociateWithObject)
{
	if (Cine_IsCutsceneSkipping() && !(slot & 0x80000000))
		return 0;


	if (params.eventSoundRadius > 0.0f)
	{
		IObject* pObject = GetObject(params.objectID);
		if (pObject)
			MakeNoise(pObject, params.position, params.eventSoundRadius, params.volume, 0);
	}

	int handle = g_pGInterface->pSound->Play(sample, params, slot);
	if (handle && pAssociateWithObject)
	{
		TEventParams_PlayingAssociatedSound passParams;
		passParams.m_pParams = &params;
		passParams.m_slot = slot;
		passParams.m_sample = sample;
		pAssociateWithObject->Event_PlayingAssociatedSound(passParams);
	}
	return handle;
}




bool TGO::StopSound(int handle) { return g_pGInterface->pSound->Stop(handle, -1.0f); }

















void TGO::NoiseListenerAdd(int SeveritySensitivity, const TVector* pPosition, IObject* pListener, void* pUserData, void (*pCallback)(TNoiseListener*, const TEventParams_HearNoise*))
{



	TNoiseListener* pNoiseListener = new TNoiseListener;
	pNoiseListener->m_pListener = pListener;
	pNoiseListener->m_pUserData = pUserData;
	pNoiseListener->m_pCallback = pCallback;
	pNoiseListener->m_pPosition = pPosition;
	pNoiseListener->m_SeveritySensitivity = SeveritySensitivity;
	m_dNoiseListener.Add(pNoiseListener);
}


























void TGO::NoiseMaskAdd(float Range, IObject* pObject, float severity)
{
	TNoiseMask** NoiseMaskIndex = m_dNoiseMask.Begin();
	TNoiseMask** NoiseMaskEnd = m_dNoiseMask.End();


	for (; NoiseMaskIndex != NoiseMaskEnd; ++NoiseMaskIndex)
	{


		if ((*NoiseMaskIndex)->m_pNoiseMask == pObject)
			return;


	}

	TNoiseMask* pNoiseMask = new TNoiseMask;
	pNoiseMask->m_NoiseRadiusSquared = Range * Range;
	pNoiseMask->m_NoiseSeverity = severity;
	pNoiseMask->m_pNoiseMask = pObject;
	m_dNoiseMask.Add(pNoiseMask);
}





void TGO::NoiseMaskRemove(IObject* pObject)
{
	TNoiseMask** NoiseMaskIndex = m_dNoiseMask.Begin();
	TNoiseMask** NoiseMaskEnd = m_dNoiseMask.End();

	for (; NoiseMaskIndex != NoiseMaskEnd; ++NoiseMaskIndex)
	{

		if ((*NoiseMaskIndex)->m_pNoiseMask == pObject)
		{
			m_dNoiseMask.Erase(NoiseMaskIndex, NoiseMaskIndex + 1); // QUIRK: The original erases the pointer without deleting the noise mask.
			return;
		}
	}
}




// UNWRITTEN: /* static */ void TGO::MakeNoise(IObject* pNoiseMaker, const TVector& location, float radius, float volume, int Severity)
// {
//   float RadiusSquared;
//   TNoiseMask** NoiseMaskIndex;
//   TNoiseMask** NoiseMaskEnd;
//   TNoiseMask* pNoiseMask;
//   TMatrix4& NoiseMaskWorld;
//   float DistanceSquared;
//   float elapsedTime;
//   int emptySlot;
//   int n;
//   TVector& NoiseLocation;
//   TEventParams_HearNoise params;
//   IObject* pPlayer;
//   ICharacter* pCharacterNoiseMaker;
//   TArray dList;
//   TCollision first;
//   IObject** ArrayIndex;
//   IObject** ArrayEnd;
//   ICharacter* pCharacter;
//   TAI* pAI;
//   TVector DistanceVector;
//   float DistanceSquared;
//   TNoiseListener** NoiseListenerIndex;
//   TNoiseListener** NoiseListenerEnd;
//   TNoiseListener* pNoiseListener;
//   IObject* s_dpNoisyObject[5];
//   float s_noisyTime[5];









































































































































// }





























void TGO::SetMovieVolume(float volume) { IStandard->base.pIF->pEngine->Sys_SetMovieVolume(volume); }




















unsigned int TGO::AddNewTriggerEvent(const TTriggerInfo&) { return 0; }







bool TGO::GetButton(COMMAND com, INPUT_STREAM is, bool debounce)
{
	if (is == INPUT_STREAM_INVALID)
		is = (INPUT_STREAM)IStandard->base.pIF->pDynamicParams->inputstream;

	TCommandState* lpcs;

	if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(is, &lpcs, com, false, 0))
	{
		if (lpcs->m_Info.m_on)
		{
			if (debounce)
				static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease(is, com, true);

			return true;
		}
	}

	return false;
}



float TGO::GetControl(COMMAND com, INPUT_STREAM is)
{
	if (is == INPUT_STREAM_INVALID)
		is = (INPUT_STREAM)IStandard->base.pIF->pDynamicParams->inputstream;
	TCommandState* lpcs;
	if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState(is, &lpcs, com, false, 0))
		return lpcs->m_Info.m_value;

	return 0.0f;
}







void TGO::UpdatePhysicsMatrix(IObject* pObject, const TMatrix4& matrix, bool bTranslationHappened)
{


	TIC_Physics* pPhysics = pObject->m_pPhysics;
	bool bReviseTouchList = bTranslationHappened;



	if (pPhysics)
	{
		for (int i = 0; i < pPhysics->m_dItem.Length(); ++i)
		{
			if (pPhysics->m_dItem[i].m_pBound)
			{
				pPhysics->m_dItem[i].m_pBound->SetTransform(matrix);



				if (!bReviseTouchList)
				{
					if (!pPhysics->m_dItem[i].m_pBound->IsTypeOf(TPBoundCylinder::GetRTTI()))
						bReviseTouchList = true;
				}
			}


		}

		if (bReviseTouchList)
			pPhysics->ReviseTouchList();
	}
}


void TGO::SceneShutdown()
{
	TGOLight::SceneShutdown();

	s_dLightChanged.Clear();
	s_dPortalBlockStateDirty.Clear();
	s_nRunningDirectorCount = 0;

	ICameraMod::Event_SceneShutdown();
}



void TGO::PreRender()
{

	for (int i = 0; i < s_dLightChanged.Length(); ++i)
	{
		TLightDescriptor* pDesc = TGOLight::Light_Get(s_dLightChanged[i]);
		if (pDesc)
			g_pGInterface->pEngine->Scene_LightCreateModify(pDesc);
	}
	s_dLightChanged.Clear();


	for (int i = 0; i < s_dPortalBlockStateDirty.Length(); ++i)
	{
		TPortalBlockState* pDst = s_dPortalBlockStateDirty[i];
		g_pGInterface->pEngine->Context_EnablePortal(pDst->m_id, pDst->m_dUnblocker.Length() != 0);
	}
	s_dPortalBlockStateDirty.Clear();

	TGPreRenderParams params;
	gGame->m_pManagerObject->m_traceObject.m_mode = 1;

	TArray<IObject*>& dSrcObject = gGame->m_pManagerObject->QueryGroup(0x80000);
	for (int i = 0; i < dSrcObject.Length(); ++i)
	{
		IObject* pObject = dSrcObject[i];
		gGame->m_pManagerObject->m_traceObject.m_id = pObject->id;
		pObject->PreRender(params);
	}
	gGame->m_pManagerObject->m_traceObject.m_mode = 0;
}


// UNWRITTEN: /* static */ void TGO::PostRender(const TGRenderParams& _params)
// {
//   TGRenderParams params;
//   TArray& dSrcObject;
//   int i;
//   IObject* pObject;
































































// }

// UNWRITTEN: /* static */ void TGO::RenderCollisionInfo()
// {
//   TArray dSphereRadius;
//   TArray dPoint;
//   TArray dSphere;
//   TArray dCylinder;
//   int i;
//   TMatrix4 m;
//   int i;





































// }

// UNWRITTEN: /* static */ void TGO::RenderAwakeCharacters()
// {
//   TArray dCharacter;
//   TMatrix4 mat;
//   int i;
//   ICharacter* pChar;
//   float percent;
//   float radius;
//   float height;
//   TArray dVector;
//   int i;
//   ICharacter* pChar;
//   float percent;
//   TRGBA color;


























// }



THash<IObject*>* TGO::HashedInstances()
{

	return gGame->m_pManagerObject ? &gGame->m_pManagerObject->hashedInstances : 0;

}


































































































































































































































































float TGO::InWater(const TVector&, float*, IObject**)
{
	return 0.0f;

}



















































































void TGO::AppendAudioLanguageString(TString& strFile)
{
	if (IStandard->base.pIF)
		strFile.Append(IStandard->base.pIF->pLanguageString_audio);
}
































inline void TGOFont::Init()
{
	sm_pFontNameMap = new THashString<TFontRecord*, 101>;
	sm_pFontFileMap = new THashString<TFontRecord*, 101>;
	sm_pFontIDMap = new THash<TFontRecord*>(101);
	m_AutoRegisterFontNum = 1000;
	sm_cachedFont = 0;
}






void TGOFont::Release()
{
	sm_pFontIDMap->Clear();
	sm_pFontNameMap->Clear();
	sm_pFontFileMap->ClearAndDelete();
	delete sm_pFontIDMap;
	delete sm_pFontNameMap;
	delete sm_pFontFileMap;
}

















void* TGOFont::FontCreateFromFile(TETexture* pImage, TTextReader* pFilename, float masterScale)
{
	return StdGetInterface()->base.pIF->pRenderExt->Font_CreateFromFile(pImage, pFilename, masterScale);
}



bool TGOFont::FontDestroy(void* fontHandle)
{
	return StdGetInterface()->base.pIF->pRenderExt->Font_Destroy(fontHandle);
}



namespace
{
	struct TFontRemap
	{
		const char* name;
		const char* fileName;
		float scale;
	};


	TFontRemap japaneseFontRemap[] =
	{
		{ "font_small_white", "Interfc\\Fonts\\font_kanji_ps2", 0.75f },
		{ "font_medium_white", "Interfc\\Fonts\\font_kanji_ps2", 1.0f },
		{ "font_large_white", "Interfc\\Fonts\\font_kanji_ps2", 1.25f },
		{ "font_extralarge_white", "Interfc\\Fonts\\font_kanji_ps2", 1.5f },
		{ "font_small_white_noedge", "Interfc\\Fonts\\font_kanji_ps2", 0.75f },
		{ "font_extrasmall_white", "Interfc\\Fonts\\font_kanji_ps2", 0.5f },
		{ "alienfont_small_white", "Interfc\\Fonts\\font_kanji_ps2", 0.75f }
	};
	int japaneseFontRemapSize = sizeof(japaneseFontRemap) / sizeof(japaneseFontRemap[0]);






	TFontRemap koreanFontRemap[] =
	{
		{ "font_mm_small01", "Interfc\\Fonts\\font_korean_ps2", 1.0f },
		{ "font_mm_medium01", "Interfc\\Fonts\\font_korean_ps2", 1.0f },
		{ "font_c_small01", "Interfc\\Fonts\\font_korean_ps2", 1.5f },
		{ "font_mk_large01", "Interfc\\Fonts\\font_korean_ps2", 1.5f },
		{ "font_mk_small01", "Interfc\\Fonts\\font_korean_ps2", 1.0f },
		{ "font_ms_largedot01", "Interfc\\Fonts\\font_korean_ps2", 1.0f },
		{ "font_bb_mm_medium01", "Interfc\\Fonts\\font_korean_ps2", 1.0f },
		{ "font_50l_sub_small01", "Interfc\\Fonts\\font_korean_ps2", 1.0f },
		{ "font_ip_small01", "Interfc\\Fonts\\font_korean_ps2", 1.0f },
		{ "font_hud_medium01", "Interfc\\Fonts\\font_korean_ps2", 1.0f }
	};
	int koreanFontRemapSize = sizeof(koreanFontRemap) / sizeof(koreanFontRemap[0]);



	TFontRemap chineseFontRemap[] =
	{
		{ "font_mm_small01", "Interfc\\Fonts\\font_chinese_ps2", 1.0f },
		{ "font_mm_medium01", "Interfc\\Fonts\\font_chinese_ps2", 1.0f },
		{ "font_c_small01", "Interfc\\Fonts\\font_chinese_ps2", 1.5f },
		{ "font_mk_large01", "Interfc\\Fonts\\font_chinese_ps2", 1.0f },
		{ "font_mk_small01", "Interfc\\Fonts\\font_chinese_ps2", 1.0f },
		{ "font_ms_largedot01", "Interfc\\Fonts\\font_chinese_ps2", 1.0f },
		{ "font_bb_mm_medium01", "Interfc\\Fonts\\font_chinese_ps2", 1.0f },
		{ "font_50l_sub_small01", "Interfc\\Fonts\\font_chinese_ps2", 1.0f },
		{ "font_ip_small01", "Interfc\\Fonts\\font_chinese_ps2", 1.0f },
		{ "font_hud_medium01", "Interfc\\Fonts\\font_chinese_ps2", 1.0f }
	};
	int chineseFontRemapSize = sizeof(chineseFontRemap) / sizeof(chineseFontRemap[0]);






}































bool TGOFont::RegisterFont(const char* filename, const char* name, int optID) // NONMATCHING: register allocation across the two duplicate-font lookups
{
	const char* fontFileName = filename;
	float fontScale = 1.0f;
	if (!StrCmp(IStandard->base.pIF->pLanguageString_text, "_JPN"))
	{
		for (int i = 0; i < japaneseFontRemapSize; ++i)
		{
			TFontRemap& m = japaneseFontRemap[i];
			if (!StrICmp(m.name, name))
			{
				fontFileName = m.fileName;
				fontScale = m.scale;
				break;
			}
		}
	}
	else if (!StrCmp(IStandard->base.pIF->pLanguageString_text, "_KOR"))
	{
		for (int i = 0; i < koreanFontRemapSize; ++i)
		{
			TFontRemap& m = koreanFontRemap[i];

			if (!StrICmp(m.name, name))
			{
				fontFileName = m.fileName;
				fontScale = m.scale;
				break;
			}
		}
	}
	else if (!StrCmp(IStandard->base.pIF->pLanguageString_text, "_TCH"))
	{
		for (int i = 0; i < chineseFontRemapSize; ++i)
		{
			TFontRemap& m = chineseFontRemap[i];

			if (!StrICmp(m.name, name))
			{
				fontFileName = m.fileName;
				fontScale = m.scale;
				break;
			}
		}
	}
	else
	{
		TFontRecord* pName = sm_pFontNameMap->Find(name);
		TFontRecord* pFile = sm_pFontFileMap->Find(fontFileName);
		if (pName && pFile)
		{

			return false;
		}
	}





	if (optID < 0)
		optID = m_AutoRegisterFontNum++;

	TFontRecord* pRec = new TFontRecord;
	pRec->m_filename = fontFileName;
	pRec->m_fontId = optID;
	pRec->m_pData = 0;

	sm_pFontNameMap->Insert(name, pRec);

	sm_pFontFileMap->Insert(fontFileName, pRec);

	if (optID >= 0)
	{
		sm_pFontIDMap->Insert(optID, pRec);
	}


	TGUIFont* pFont = new TGUIFont(optID, name, fontFileName, fontScale);
	pRec->m_pData = pFont;
	pFont->m_FontHandle = optID;

	if (!pFont)
	{

		pFont->m_FontHandle = 0; // BUG: retail stores through the null font pointer at 0044f974.
	}



	return true;
}










TGOFont::TFontRecord* TGOFont::GetRecord(int key)
{
	return sm_pFontIDMap->Find(key);
}



inline void* TGOFont::GetFontHandle(const char* name)
{
	TFontRecord* pRec = sm_pFontNameMap->Find(name);
	return pRec ? pRec->m_pData->m_RealFontRealHandle : 0;
}


void TGOFont::SetCurrentFont(const char* name)
{
	IStandard->base.pIF->pRenderExt->Font_SetFont(GetFontHandle(name));
}

















void* TGOFont::GetFontHandle(int id) // NONMATCHING: GetRecord is inlined
{
	TFontRecord* pRec = GetRecord(id);
	if (pRec)
		return pRec->m_pData->m_RealFontRealHandle;

	return 0;
}
















































































static inline void L_DrawString(float x, float y, const unsigned char* str, const TColor& color, float scaleX, float scaleY, float angle)
{
	int width, height;
	IStandard->base.pIF->pEngine->Draw_QueryResolution(&width, &height, 0);
	float sx = width * (1.0f / 640.0f);
	float sy = height * (1.0f / 480.0f);
	IStandard->base.pIF->pRenderExt->Font_DrawString(x * sx, y * sy, str, color, scaleX * sx, scaleY * sy, -1, angle);
}


static inline void L_DrawASCIIString(float x, float y, const char* str, const TColor& color, float scaleX, float scaleY, float angle)
{
	int width, height;
	IStandard->base.pIF->pEngine->Draw_QueryResolution(&width, &height, 0);
	float sx = width * (1.0f / 640.0f);
	float sy = height * (1.0f / 480.0f);
	IStandard->base.pIF->pRenderExt->Font_DrawASCIIString(x * sx, y * sy, str, color, scaleX * sx, scaleY * sy, -1, angle);
}



void TGOFont::DrawString(int id, float x, float y, const unsigned char* str, const TColor& color, float scaleX, float scaleY, float angle) // NONMATCHING: GetFontHandle inlines instead of calling the out-of-line lookup
{
	IStandard->base.pIF->pRenderExt->Font_SetFont(GetFontHandle(id));
	L_DrawString(x, y, str, color, scaleX, scaleY, angle);
	IStandard->base.pIF->pRenderExt->Font_SetFont(0);
}










void TGOFont::DrawStringAbsoluteCoordinate(int id, float x, float y, const unsigned char* str, const TColor& color, float scaleX, float scaleY, float angle) // NONMATCHING: GetFontHandle inlines instead of calling the out-of-line lookup
{
	IStandard->base.pIF->pRenderExt->Font_SetFont(GetFontHandle(id));
	IStandard->base.pIF->pRenderExt->Font_DrawString(x, y, str, color, scaleX, scaleY, -1, angle);
	IStandard->base.pIF->pRenderExt->Font_SetFont(0);
}






















void TGOFont::DrawASCIIString(int id, float x, float y, const char* str, const TColor& color, float scaleX, float scaleY, float angle) // NONMATCHING: GetFontHandle inlines instead of calling the out-of-line lookup
{
	IStandard->base.pIF->pRenderExt->Font_SetFont(GetFontHandle(id));
	L_DrawASCIIString(x, y, str, color, scaleX, scaleY, angle);
	IStandard->base.pIF->pRenderExt->Font_SetFont(0);
}



void TGOFont::DrawASCIIStringAbsoluteCoordinate(float x, float y, const char* str, const TColor& color, float scaleX, float scaleY, float angle)
{
	IStandard->base.pIF->pRenderExt->Font_DrawASCIIString(x, y, str, color, scaleX, scaleY, -1, angle);
}












int TGOFont::GetFontIDFromFileName(const char* filename)
{
	if (TFontRecord* pRec = sm_pFontFileMap->Find(filename))
	{
		return pRec->m_fontId;
	}
	return 0;
}




bool TGOFont::IsFontAvailableFromFileName(const char* filename)
{
	if (sm_pFontFileMap->Find(filename))
	{
		return true;
	}
	return false;
}








































float TGOFont::GetStringWidth(int id, const unsigned char* str, float scale) // NONMATCHING: GetFontHandle inlines instead of calling the out-of-line lookup
{
	void* handle = GetFontHandle(id);

	if (handle) return IStandard->base.pIF->pRenderExt->Font_GetStringWidth(handle, str, scale);

	return 0.0f;
}






















float TGOFont::GetASCIIStringWidth(int id, const char* str, float scale) // NONMATCHING: GetFontHandle inlines instead of calling the out-of-line lookup
{
	void* handle = GetFontHandle(id);

	if (handle) return IStandard->base.pIF->pRenderExt->Font_GetASCIIStringWidth(handle, str, scale);

	return 0.0f;
}





















float TGOFont::GetHeight(int id, float scale) // NONMATCHING: GetFontHandle inlines instead of calling the out-of-line lookup
{
	void* handle = GetFontHandle(id);

	if (handle) return IStandard->base.pIF->pRenderExt->Font_GetHeight(handle, scale);

	return 0.0f;
}





















float TGOFont::GetMasterScale(int id) // NONMATCHING: GetFontHandle inlines instead of calling the out-of-line lookup
{
	void* handle = GetFontHandle(id);
	if (handle)
		return IStandard->base.pIF->pRenderExt->Font_GetMasterScale(handle);

	return 0.0f;
}














bool TGOFont::Draw2D_Rectangle(const TRectangle* pRect, bool fill, TColor color, bool alphaBlend, float depth, bool ignoreDepthRead)
{
	return IStandard->base.pIF->pRenderExt->Draw2D_Rectangle(pRect, fill, color, alphaBlend, depth, ignoreDepthRead);
}
