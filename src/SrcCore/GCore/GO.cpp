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

float TGO::s_streamCinematicTime;
bool TGO::s_hudEnabled = true;
bool TGO::s_physicsEngineEnabled = true;
bool TGORender::s_frameRenderEnabled = true;
int TGO::s_pauseScreenDelayCount;

class TNoiseMask
{
public:
	float m_NoiseRadiusSquared;
	float m_NoiseSeverity;
	IObject* m_pNoiseMask;
};

TArray<TNoiseMask*> TGO::m_dNoiseMask;


















































































































































void TGORender::FrameRender_Enable(bool status) { s_frameRenderEnabled = status; }







void TGORender::PrimSphere(const TMatrix4&, float, const TRGBA&, int, int, bool, bool) { }


























void TGORender::PrimLine(const TMatrix4&, const TVector&, const TVector&, float, const TRGBA&, bool) { }








void TGORender::PrimList(const TMatrix4&, TArray<TVector>&, unsigned int, const TRGBA&, bool, bool) { }










void TGORender::PrimMatrix(const TMatrix4&, float, float) { }



























































































// UNWRITTEN: /* static */ void TGORender::DebugText(float x, float y, const char* szStr, TColor color, float scale)
// {

// }


// UNWRITTEN: /* static */ void TGORender::CoordinateSystem(const TMatrix4&, const TVector& lengths, const TVector& negLengths, const TRGBA&, const TRGBA&, const TRGBA&)
// {
//   TArray dAxes;










// }









// UNWRITTEN: /* static */ void TGORender::DrawScreenFilter(const TRGBA& color, bool waitTillEndOfFrame, bool noOverlap)
// {


// }
void TGORender::FrameSetFOV(float fov)
{
	if (fov > 170.0f)
		fov = 170.0f;

	gGame->frameFOV = fov;
}







































void TGORender::ChangeResolution(int) { }

// UNWRITTEN: /* static */ int TGORender::GetResolution_Width()
// {
//   int w;
//   int h;

// }
// UNWRITTEN: /* static */ int TGORender::GetResolution_Height()
// {
//   int w;
//   int h;

// }








// UNWRITTEN: /* static */ unsigned char TGORender::GetResolution(int* pDstWidth, int* pDstHeight) { }





















































// UNWRITTEN: /* static */ void TGORender::GetSafeRect(TRectangle* safeRect, bool isText)
// {
















// }










// UNWRITTEN: /* static */ unsigned char TGORender::TrivialMesh_Cache(TTrivialMesh& output, const TString& path, bool (*modifyCallback)(const TString&, TString&, const char*), bool bAnySuitable, bool UseSimpleMesh, bool LoadAttachments, bool LoadGin)
// {
//   TString temp;























// }
// UNWRITTEN: /* static */ void TGORender::TrivialMesh_Uncache(TTrivialMesh& input)
// {


// }
// UNWRITTEN: /* static */ void TGORender::TrivialMesh_RenderList(const TTrivialMesh& input, const TTrivialMeshRenderList& renderList, int meshIndex)
// {
//   TTrivialMeshRenderList thisRenderOrder;
//   int numRendered;
//   int numLeftToRender;
//   int numToRenderThisLoop;
































// }




// TMeshModelInterface* TGORender::TrivialMesh_GetMeshIF(const TTrivialMesh& input) { return input.handle[1]; } // NONMATCHING: needs TTrivialMesh::handle in StdTrivialMesh.h

// UNWRITTEN: /* static */ void TGORender::QueryResolution(int* width, int* height)
// {




// }
// UNWRITTEN: /* static */ void TGORender::QueryUIVectors(TVector& screenOffset, TVector& screenScale)
// {
//   int w;
//   int h;


// }

































































// void TGORender::SetBloomEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetBloomEnable(isEnabled); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetBloomParams(float red, float green, float blue, float cutOffThreshold, unsigned char bloomScale) { IStandard->base.pIF->pEngine->Draw_SetBloomParams(red, green, blue, cutOffThreshold, bloomScale); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetBloomType(int bloomType) { IStandard->base.pIF->pEngine->Draw_SetBloomType(bloomType); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




















// void TGORender::SetHeatHazeEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetHeatHazeEnable(isEnabled); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetHeatHazeParams(float amplitudeX, float amplitudeY, float displacement, float tickScale, float velocityX, float velocityY) { IStandard->base.pIF->pEngine->Draw_SetHeatHazeParams(amplitudeX, amplitudeY, displacement, tickScale, velocityX, velocityY); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h







// void TGORender::SetFoggingEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetFoggingEnable(isEnabled); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetFoggingParams(float nearDistance, float farDistance, float red, float green, float blue, float fogDensity, bool bIncludeAlpha, bool bIncludeFarthest, void* hTexture) { IStandard->base.pIF->pEngine->Draw_SetFoggingParams(nearDistance, farDistance, red, green, blue, fogDensity, bIncludeAlpha, bIncludeFarthest, hTexture); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h







// void TGORender::SetWipeEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetWipeEnable(isEnabled); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetWipeParams(int direction, float durationSeconds) { IStandard->base.pIF->pEngine->Draw_SetWipeParams(direction, durationSeconds); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h







// void TGORender::SetXFadeEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetXFadeEnable(isEnabled); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetXFadeParams(float durationSeconds) { IStandard->base.pIF->pEngine->Draw_SetXFadeParams(durationSeconds); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h







// void TGORender::SetFeedbackEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetFeedbackEnable(isEnabled); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetFeedbackParams(float scale) { IStandard->base.pIF->pEngine->Draw_SetFeedbackParams(scale); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h

























// void TGORender::SetObjectGlowEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetObjectGlowEnable(isEnabled); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetObjectGlowState(bool on) { IStandard->base.pIF->pEngine->Draw_SetObjectGlowState(on); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetObjectGlowParams(float red, float green, float blue) { IStandard->base.pIF->pEngine->Draw_SetObjectGlowParams(red, green, blue); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h







// void TGORender::SetCCTVEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetCCTVEnable(isEnabled); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetCCTVParams(float noiseScale, float barScale, float barSpeed) { IStandard->base.pIF->pEngine->Draw_SetCCTVParams(noiseScale, barScale, barSpeed); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetCCTVTextures(void* pNoiseTexture, void* pBarsTexture) { IStandard->base.pIF->pEngine->Draw_SetCCTVTextures(pNoiseTexture, pBarsTexture); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h







// void TGORender::PauseFXCaptureScreen() { IStandard->base.pIF->pEngine->Draw_PauseFXCaptureScreen(); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::PauseFXReleaseScreen() { IStandard->base.pIF->pEngine->Draw_PauseFXReleaseScreen(); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::PauseFXBlendScreen(float blendVal) { IStandard->base.pIF->pEngine->Draw_PauseFXBlendScreen(blendVal); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h







// void TGORender::SetStillBlurEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetStillBlurEnable(isEnabled); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetStillBlurParams(float xZoom, float yZoom) { IStandard->base.pIF->pEngine->Draw_SetStillBlurParams(xZoom, yZoom); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetStillBlurTexture(void* pBlurTexture) { IStandard->base.pIF->pEngine->Draw_SetStillBlurTexture(pBlurTexture); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h







// void TGORender::SetBlurEnable(bool isEnabled) { IStandard->base.pIF->pEngine->Draw_SetBlurEnable(isEnabled); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




// void TGORender::SetBlurParams(float red, float green, float blue, float blendAmount) { IStandard->base.pIF->pEngine->Draw_SetBlurParams(red, green, blue, blendAmount); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h


































// UNWRITTEN: /* static */ void TGORender::AddProjector(TProjectorLight* light) { }




// UNWRITTEN: /* static */ void TGORender::RemoveProjector(TProjectorLight* light) { }























































































// UNWRITTEN: /* static */ TCollisionInterface* TGOMover::GetCollisionData(int persistentBrushHandle) { }











// UNWRITTEN: /* static */ unsigned char TGOMover::IsBrushLoaded(int handle) { }















// UNWRITTEN: /* static */ unsigned char TGOMover::MoverGetBoundSphere(int brushHandle, TVector& center, float& radius, const TMatrix4& matrix) { }



// UNWRITTEN: /* static */ unsigned char TGOMover::Render(int brushHandle, const TMatrix4& matrix, unsigned int flags, const TRGBA& color, const TLightingDesc* pDesc) { }





// UNWRITTEN: /* static */ unsigned char TGOMovie::Play(const TFileName& movieFile, bool async, bool, bool (*syncCallback)(void))
// {
//   TMovieCallbacks callbacks;


// }













































// UNWRITTEN: /* static */ void TGOLight::Term()
// {
//   TArray dDesc;
//   int i;






// }


// UNWRITTEN: /* static */ void TGOLight::SceneShutdown()
// {
//   TArray dDesc;




// }



// UNWRITTEN: /* static */ TLightDescriptor* TGOLight::Light_Get(unsigned int handle)
// {


// }


TLightDescriptor* TGOLight::Light_ForceGet(unsigned int handle)
{
	TLightDescriptor* pDst = Light_Get(handle); return pDst;
}





// UNWRITTEN: /* static */ unsigned int TGOLight::Light_Allocate()
// {
//   int debug;









// }


// UNWRITTEN: /* static */ unsigned char TGOLight::Light_Free(unsigned int handle)
// {






















// }



// UNWRITTEN: /* static */ TLightDescriptor* TGOLight::DynLight_Spawn(void*,bool (*)(TDynLightParams& pAppData),float,const TVector&,float,unsigned int,const TRGB&,float,const TVect
// {
//   TLightDescriptor desc;
//   TLightDescriptor* pDesc;



















// }


bool TGOLight::DynLight_Delete(TLightDescriptor* pLight)
{
	if (gGame->m_pManagerLight)
		return gGame->m_pManagerLight->DeleteDynamicLight(pLight);
	return true;
}

















// UNWRITTEN: /* static */ void TGOLight::Light_CreateModify(TLightDescriptor* pDescriptor)
// {


// }


// UNWRITTEN: /* static */ void TGOLight::Light_GatherInRange(TArray<unsigned int>& dDst, unsigned int mask, const TVector& center, float radius, bool objectIsStatic, bool moveableLightsOnly, bool excludeDynamic)
// {


// }





// UNWRITTEN: unsigned char L_CollisionTrace(const TVector& p1, const TVector& p2)
// {
//   TCollision output;
//   TSurfaceMini surface;











// }



// UNWRITTEN: /* static */ void TGO::Init()
// {




















































































// }


// UNWRITTEN: /* static */ void TGO::Term()
// {






































// }













IMasterCamera* TGO::Interface_MasterCamera()
{
	return TStandardPersistent::GetMasterCamera();
}

TDialogueEngine* TGO::Interface_DialogueEngine()

{
	return gGame ? gGame->m_pDialogueEngine : 0;
}




// UNWRITTEN: /* static */ char* TGO::Interface_GetGameName()
// {





// }




unsigned int TGO::GetSceneVersion()
{
	return gGame ? gGame->m_sceneVersion : 0;
}




















// UNWRITTEN: /* static */ void* TGO::DialogLoad(const char* name)
// {
//   TFileName fileName;
//   int offset;
//   int size;














// }
// UNWRITTEN: /* static */ unsigned char TGO::DialogUnload(void* sample)
// {









// }



































TReactionDescDetailed& TGO::GetDetailedReaction()
{
	return gGame->m_pUI->m_detailedReaction;
}








































































































































































void TGO::HudDrawText(const char*, const THudDrawTextParams&) { }

































// UNWRITTEN: /* static */ TScrSequence* TGO::EnvironmentalAttack(IObject* pTarget, IObject* attacker, const char* attackName, const TVector& attackPoint, int damageType, float damageOverride, bool haltTargetVelocity)
// {
//   TAttackCollision data;
//   TScrSequence* pSequence;




























// }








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






































// UNWRITTEN: /* static */ unsigned char TGO::InShellMode()
// {



// }








bool TGO::Map_QueryName(TString& dst)
{
	return gGame->m_pManager_Map->QueryName(dst);
}


// UNWRITTEN: /* static */ unsigned char TGO::Map_Set(const TParamsMapSet& params)
// {



















// }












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


// UNWRITTEN: /* static */ unsigned char TGO::PlayerDeathReload(const char* message)
// {
//   TString curName;













// }
















// UNWRITTEN: /* static */ unsigned char TGO::RunningEngine()
// {

// }


// UNWRITTEN: /* static */ unsigned char TGO::RunningEditor()
// {

// }

// UNWRITTEN: /* static */ unsigned char TGO::GameShuttingDown()
// {



// }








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

TVector TGO::RandNormal() // NONMATCHING: needs inline TVector::LengthSquared in ps2StdMathVector.h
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













// UNWRITTEN: /* static */ TVector TGO::InterpolateNormal(const TVector& normal1, const TVector& normal2, float t)
// {
//   TVector cross;
//   TVector n1;
//   TVector n2;
//   float dot;
//   float angle;
//   TAxisAngle axisAng;
//   TQuat quat;
//   TMatrix3 matrix;






// }


// UNWRITTEN: /* static */ void TGO::Transform_GetDelta(const TMatrix4& matrixFrom, const TMatrix4& matrixTo, TVector& output_delta, TRotation& output_rotation)
// {
//   TMatrix3 matrix3Current;
//   TMatrix3 matrix3PrevInverse;
//   TMatrix3 matrix3Delta;




// }



// UNWRITTEN: /* static */ TVector TGO::L_ReboundVelocity(const TVector& velocity, const TVector& normal)
// {

//   TVector vReturn;
//   float mag;
//   TVector newVelocity;
//   TVector result;











































// }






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



// UNWRITTEN: /* static */ IObject* TGO::Object_Spawn(TTypeInfoPrim id, IObject* pOwner, const TMatrix4& matrix)
// {
//   TScriptDef* pCreationDef;










// }


// UNWRITTEN: IObject* L_ObjectSpawn(TScriptDef* pDef, IObject* pOwner, const TMatrix4& matrix)
// {
//   IObject* pDst;
//   unsigned char status;
//   unsigned char status;























// }


// UNWRITTEN: /* static */ IObject* TGO::Object_Spawn(TScriptDef* pDef, IObject* pOwner, const TMatrix4& matrix)
// {
//   char desc[256];
//   TCrashDataContext save;
//   IObject* pReturn;





// }


// UNWRITTEN: /* static */ IObject* TGO::Object_SpawnBegin(TTypeInfoPrim id)
// {
//   TScriptDef* pCreationDef;










// }



IObject* TGO::Object_SpawnBegin(TScriptDef* pDef)
{
	return static_cast<IObject*>(TInstanceManager::CreateInstance(pDef));
}











// UNWRITTEN: /* static */ unsigned char TGO::Object_SpawnEnd(IObject* pObject, IObject* pOwner, const TMatrix4& matrix, bool allowInitInLevel)
// {
//   char desc[256];
//   TCrashDataContext save;
//   unsigned char status;
//   char desc[256];
//   TCrashDataContext save;
//   unsigned char status;








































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






































































TVector TGO::GetEyeLocation(IObject* pObject) // NONMATCHING: needs inline TVector arithmetic in ps2StdMathVector.h
{


	TVector base = pObject->Mtx_GetPosition();
	if (pObject->m_pPhysics && pObject->m_pPhysics->m_dItem.Length())
	{
		TPBoundInterface* pBound = pObject->m_pPhysics->m_dItem[0].m_pBound;
		if (pBound)
			base = base + (pBound->GetCenter() - base) * 1.9f;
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


// UNWRITTEN: /* static */ IObject* TGO::GetPlayer()
// {
//   IObject* pReturn;
//   TStandardPersistent* pData;









// }


ICharacter* TGO::GetPrimaryCharacter()
{
	return gGame->GetPrimaryCharacter();
}



ICharacter* TGO::GetSecondaryCharacter()
{
	return gGame->GetSecondaryCharacter();
}



// UNWRITTEN: /* static */ void TGO::SetPlayer(ICharacter* player)
// {
//   ICharacter* pOldPlayer;
//   IMasterCamera* pCam;


























// }



IObject* TGO::GetObject(int id)
{









	return gGame->m_pManagerObject ? gGame->m_pManagerObject->ObjectById(id) : 0;


}


// UNWRITTEN: /* static */ unsigned char TGO::AIDisabled()
// {

// }















// UNWRITTEN: /* static */ unsigned char TGO::GodMode()
// {

// }


// UNWRITTEN: /* static */ unsigned char TGO::UseAttackRanges()
// {

// }


// UNWRITTEN: /* static */ void TGO::RecomputeSceneAmbient()
// {
//   int i;
//   int i;
//   float consoleAmbient;
























// }





bool TGO::PlayCinematics() { return true; }






// UNWRITTEN: /* static */ unsigned char TGO::GetWorldBoundBox(TBoundBox& aWorldBound)
// {











// }


































// UNWRITTEN: /* static */ unsigned char TGO::InViewFrustum(const TVector& position, float radius)
// {




// }


// UNWRITTEN: /* static */ unsigned char TGO::InViewFrustumEntirely(const TVector& position, float radius)
// {
//   unsigned int result;





// }


// UNWRITTEN: /* static */ unsigned char TGO::WorldToScreen(TVector2& screen, const TVector& world)
// {




// }



// UNWRITTEN: /* static */ unsigned char TGO::ScreenToWorld(TVector& world, const TVector2& screen, bool clipNearDepth, float depth)
// {




// }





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

















// UNWRITTEN: /* static */ void TGO::FreezeGame(bool bActive, bool pauseSound, bool bFreezeMusic)
// {
//   int ndx;
//   INPUT_DEVICE device;
//   unsigned char devID;

























// }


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


// UNWRITTEN: /* static */ TTextureProperties* TGO::Collision_GetSurfaceFlags(int id, TSurfaceMini* pOutput)
// {
//   TTextureProperties* pTextureProperties;




















// }



















TSurfaceManager* TGO::GetSurfaceManager()
{
	if (gGame && gGame->m_pManagerObject)
		return gGame->m_pManagerObject->GetSurfaceManager();
	return 0;
}



// UNWRITTEN: /* static */ void TGO::GetAttachments(TArray<IObject*>& dOutput, const TSurfaceMini& input)
// {
//   TSurfaceManager* pManager;
//   int i;
//   IObject* pObj;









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


// UNWRITTEN: /* static */ unsigned char TGO::TestCollision_LongLineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject*>* pdpIgnore, int* pSubHandleIndex, bool bAutomaticallyCollideWithScene, int numSegs)
// {
//   TVector dir;
//   float totalLen;
//   float segLen;
//   TVector p1prime;
//   TVector stepper;
//   TVector stepperScaled;
//   int seg;
//   TVector p2prime;

































// }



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


// UNWRITTEN: /* static */ unsigned char TGO::TestCollision_NearGround(TEventParams_Bump* dst, IObject* pObject, float distance, const TMatrix4* pModifyStartingPosition)
// {
//   ICharacter* pCharacter;




















































// }
























// UNWRITTEN: /* static */ unsigned char TGO::TestCollision_ObjectInSolid(IObject* pObject, unsigned int type, TVector* pAdjustment)
// {
//   TIC_Physics* pPhysics;
//   int i;
//   TPBoundCylinder* pBound;
//   TMatrix4 m;
//   TArray dList;
//   int i;
//   TMatrix4 m;
//   int i;
//   TPBoundSphere* pSphere;
//   TVector center;



































































// }


// UNWRITTEN: /* static */ unsigned char TGO::TestCollision_PointInSolid(const TVector& location, float radius, bool testAgainstLocalBSPs, unsigned int typeOverride)
// {

// }




// UNWRITTEN: /* static */ int TGO::TestCollision_GetSectorOfPoint(const TVector& location) { }


// UNWRITTEN: /* static */ int TGO::Lookup_SectorToSegment(int iSector)
// {









// }


// UNWRITTEN: /* static */ ISectorInfo* TGO::TestCollision_GetSectorInfoOfPoint(const TVector& location)
// {

// }

ISectorInfo* TGO::TestCollision_GetSectorInfoOfSector(int idxSector)

{
	return gGame ? gGame->m_pManager_Map->GetSectorInfo(idxSector) : 0;
}


// UNWRITTEN: /* static */ EPointType TGO::TestCollision_PointTest(const TVector& p, const IObject*)
// {
//   int iSector;
















































// }


// UNWRITTEN: /* static */ IObject* TGO::GetObjectByName(const TIDString& name)
// {
//   TArray& dpAll;
//   int j;
//   int end;

// }
































// UNWRITTEN: /* static */ unsigned char TGO::TestCollision_IsDynamicallyWalkable(TCollision* pOutput, const TVector& v1, const TVector& v2, float radius, float height)
// {
//   TCollisionStats* pStats;
//   TPCollision coll;












// }



// UNWRITTEN: /* static */ void TGO::Collision_CalculateResponse(const TCollisionResponseParams& aParams, TVector& vVelocityResult, TRotation& rotResult)
// {
//   TVector vDeltaVRandom;
//   TVector vDeltaAVRandom;
//   float fMaxCross;
//   TVector vBounce;
//   float fDot;
//   TVector vAxis;
//   float fAngle;
//   TVector vRadius;
//   TVector vIncomingNormal;
//   TVector vIncomingPlanar;
//   TVector vDeltaVNormal;
//   TVector vDeltaVPlanar;
//   TVector vDeltaAV;
//   float fDeltaSpeed;
//   float fAngle;
//   TVector vAxis;
//   TVector vAdjNormal;
//   TVector vAngularV0;
//   TVector vXAV0;
//   TVector vPointTotalV0;
//   TVector vPointParallel;
//   TVector vPointPerpendicular;
//   float fRatio;
//   float frictionStopEffect;
//   TVector randProportionalRandomV;
//   TVector randProportionalPhysicalV;
//   TVector normalComponent;
//   TVector planarComponent;
//   TVector vAVResult;

















































































































































































// }





























IObject* TGO::Hier_GetParent(IObject* pObject) { return pObject->m_pParent; }



// UNWRITTEN: /* static */ unsigned char TGO::Hier_SetParent(IObject* pParent, IObject* pChild)
// {
//   TEventParams_LoseParent params;
//   TEventParams_LoseChild params;
//   TEventParams_GainParent params;
//   TEventParams_GainChild params;










































































// }


void TGO::Hier_FreeChildren(IObject* pObject)
{
	while (pObject->m_dChildren.Length())
		Hier_SetParent(0, pObject->m_dChildren[pObject->m_dChildren.Length() - 1]);
}













// UNWRITTEN: /* static */ void TGO::MoveRelative(IObject* pObject, float dynamicsTime, const TVector& _worldDelta, const TRotation* pExtraRotation, bool checkForCollisions)
// {
//   TVector worldDelta;
//   TVector velocityDelta;
//   TRotation rotation;
//   TIC_Physics* pPhysics;
//   float dot;
//   TVector parentDelta;
//   float sum;
//   unsigned char updateRotationOnly;
//   TRotation parentRotation;
//   TPCollisionSystem* pSystem;
//   TEventParams_MovedRelative movementParams;
//   TMatrix4 targetMatrixStackFrame;
//   TPRep* pRep;
//   TMatrix4& tmParentOriginal;
//   unsigned char bCollisionOccurred;
//   TMatrix4 matrix;
//   TMatrix4 matrix;
//   TEventParams_MovedRelative movementParams;
//   TVector& parentLocation;
//   TMatrix3 rotMatrix;
//   unsigned char identityRotation;
//   int start;
//   int i;
//   int end;
//   int i;
//   IObject* child;
//   TVector relative;
//   TVector newRelative;
//   TVector delta;
//   int i;
//   TArray validationList;
//   signed char @39430;
//   TArray dSurfaceContacted;
//   signed char @39383;
































































































































































































































































































// }


void TGO::MoveRotate(IObject* pObject, const TRotation& rotation)
{


	MoveRelative(pObject, 0.0f, TVector(0, 0, 0), &rotation, false);
}


void TGO::MoveRotatePan(IObject* pObject, float angle)
{

	MoveRotate(pObject, TRotation(TVector(0.0f, 1.0f, 0.0f), angle));
}


// UNWRITTEN: /* static */ unsigned char TGO::MovePush(IObject* pObject, const TVector& delta, float borrowTime, const TEventParams_Bump* pAssociatedBump)
// {
//   TEventParams_PhysicsPush push;
//   TIC_Physics* pPhysics;
//   TMatrix4 mat;
























// }


// UNWRITTEN: /* static */ void TGO::MoveTo(IObject* pObject, float dynamicsTime, const TMatrix4& matrix, bool checkForCollisions)
// {
//   TVector vDelta;
//   TRotation rotation;



// }

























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



// UNWRITTEN: /* static */ unsigned char TGO::RenderHUDEnabled()
// {



// }



// UNWRITTEN: /* static */ void TGO::SetPortalBlockState(IObject* pObject, int portalId, bool isBlocked)
// {
//   TPortalBlockState* pDst;



























// }

























































































// UNWRITTEN: /* static */ void TGO::List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, TScriptDef* pScriptDef, bool includeChildren, unsigned int requiredManagerFlags, bool bIncludeGhosted)
// {
//   IObject** pScan;
//   int n;





































// }



// UNWRITTEN: /* static */ void TGO::List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, unsigned int managerFlag)
// {
//   TArray& dSource;
//   int i;
//   IObject* obj;
//   IObject** pScan;
//   int n;





































// }


// UNWRITTEN: /* static */ void TGO::List_GetTypeNames(TArray<TString>& dName, TTypeInfoPrim runTimeId, bool includeSlayerOnlyInstances)
// {
//   TScriptDef* pDef;
//   TArray dSearch;
//   TScriptDef* pScan;













// }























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
















// UNWRITTEN: /* static */ int TGO::PlaySound(void* sample, const TSoundParams& params, unsigned int slot, IObject* pAssociateWithObject)
// {
//   int handle;
//   TEventParams_PlayingAssociatedSound passParams;



















// }




// UNWRITTEN: /* static */ unsigned char TGO::StopSound(int handle) { }

















// UNWRITTEN: /* static */ void TGO::NoiseListenerAdd(int SeveritySensitivity, const TVector* pPosition, IObject* pListener, void* pUserData, void (*pCallback)(TNoiseListener*, const TEventParams_HearNoise*))
// {
//   TNoiseListener* pNoiseListener;









// }


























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





void TGO::NoiseMaskRemove(IObject* pObject) // NONMATCHING: needs a typed TArray<T*>::Erase overload in StdDynArray.hpp
{
	TNoiseMask** NoiseMaskIndex = m_dNoiseMask.Begin();
	TNoiseMask** NoiseMaskEnd = m_dNoiseMask.End();

	for (; NoiseMaskIndex != NoiseMaskEnd; ++NoiseMaskIndex)
	{

		if ((*NoiseMaskIndex)->m_pNoiseMask == pObject)
		{
			m_dNoiseMask.Remove(NoiseMaskIndex - m_dNoiseMask.Begin()); // QUIRK: The original erases the pointer without deleting the noise mask.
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





























// void TGO::SetMovieVolume(float volume) { IStandard->base.pIF->pEngine->Sys_SetMovieVolume(volume); } // NONMATCHING: needs TEInterface::pEngine in EEngine.h




















unsigned int TGO::AddNewTriggerEvent(const TTriggerInfo&) { return 0; }







// UNWRITTEN: /* static */ unsigned char TGO::GetButton(COMMAND com, INPUT_STREAM is, bool debounce)
// {
//   TCommandState* lpcs;
















// }



// UNWRITTEN: /* static */ float TGO::GetControl(COMMAND com, INPUT_STREAM is)
// {
//   TCommandState* lpcs;






// }







// UNWRITTEN: /* static */ void TGO::UpdatePhysicsMatrix(IObject* pObject, const TMatrix4& matrix, bool bTranslationHappened)
// {
//   TIC_Physics* pPhysics;
//   unsigned char bReviseTouchList;
//   int i;



























// }


// UNWRITTEN: /* static */ void TGO::SceneShutdown()
// {







// }



// UNWRITTEN: /* static */ void TGO::PreRender()
// {
//   int i;
//   TLightDescriptor* pDesc;
//   int i;
//   TPortalBlockState* pDst;
//   TGPreRenderParams params;
//   TArray& dSrcObject;
//   int i;
//   IObject* pObject;




















// }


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


// UNWRITTEN: /* static */ THash* TGO::HashedInstances()
// {




// }


































































































































































































































































float TGO::InWater(const TVector&, float*, IObject**)
{
	return 0.0f;

}



















































































// UNWRITTEN: /* static */ void TGO::AppendAudioLanguageString(TString& strFile)
// {


// }














































// UNWRITTEN: /* static */ void TGOFont::Release()
// {






// }

















// UNWRITTEN: /* static */ void* TGOFont::FontCreateFromFile(TETexture* pImage, TTextReader* pFilename, float masterScale)
// {

// }



// UNWRITTEN: /* static */ unsigned char TGOFont::FontDestroy(void* fontHandle)
// {

// }



































































































// UNWRITTEN: /* static */ unsigned char TGOFont::RegisterFont(const char* filename, const char* name, int optID)
// {
//   char* fontFileName;
//   float fontScale;
//   int i;
//   TFontRemap& m;
//   int i;
//   TFontRemap& m;
//   int i;
//   TFontRemap& m;

















































































// }










// UNWRITTEN: /* static */ TFontRecord* TGOFont::GetRecord(int key)
// {

// }










// UNWRITTEN: /* static */ void TGOFont::SetCurrentFont(const char* name)
// {

// }

















// UNWRITTEN: /* static */ void* TGOFont::GetFontHandle(int id)
// {
//   TFontRecord* pRec;




// }





































































































// UNWRITTEN: /* static */ void TGOFont::DrawString(int id, float x, float y, const unsigned char* str, const TColor& color, float scaleX, float scaleY, float angle)
// {



// }










// UNWRITTEN: /* static */ void TGOFont::DrawStringAbsoluteCoordinate(int id, float x, float y, const unsigned char* str, const TColor& color, float scaleX, float scaleY, float angle)
// {



// }






















// UNWRITTEN: /* static */ void TGOFont::DrawASCIIString(int id, float x, float y, const char* str, const TColor& color, float scaleX, float scaleY, float angle)
// {



// }



// UNWRITTEN: /* static */ void TGOFont::DrawASCIIStringAbsoluteCoordinate(float x, float y, const char* str, const TColor& color, float scaleX, float scaleY, float angle)
// {

// }












// UNWRITTEN: /* static */ int TGOFont::GetFontIDFromFileName(const char* filename)
// {





// }




// UNWRITTEN: /* static */ unsigned char TGOFont::IsFontAvailableFromFileName(const char* filename)
// {





// }








































// UNWRITTEN: /* static */ float TGOFont::GetStringWidth(int id, const unsigned char* str, float scale)
// {
//   void* handle;




// }






















// UNWRITTEN: /* static */ float TGOFont::GetASCIIStringWidth(int id, const char* str, float scale)
// {
//   void* handle;




// }





















// UNWRITTEN: /* static */ float TGOFont::GetHeight(int id, float scale)
// {
//   void* handle;




// }





















// UNWRITTEN: /* static */ float TGOFont::GetMasterScale(int id)
// {
//   void* handle;




// }














// UNWRITTEN: /* static */ unsigned char TGOFont::Draw2D_Rectangle(const TRectangle* pRect, bool fill, TColor color, bool alphaBlend, float depth, bool ignoreDepthRead)
// {

// }
