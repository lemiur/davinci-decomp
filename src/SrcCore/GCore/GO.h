#ifndef GO_H
#define GO_H

#include "StdDynArray.h"
#include "StdColor.h"
#include "StdMathMatrix.h"

class TReactionDescDetailed;
class TNoiseMask;
class ISectorInfo;
class IMasterCamera;
class TDialogueEngine;
class TRotation;
class TString;
class TLightDescriptor;
class TTriggerInfo;
class THudDrawTextParams;
class TProximity
{
public:
	TProximity() : ignoreProximity(true) {}
	enum { } type;
	bool ignoreProximity;
	TVector location;
	TVector range;
};

class TBoundBox;
class TGDamage;
class ICameraControlManager;
class TScriptDef;
class TSurfaceManager;
class IObject;
class ICharacter;
class TVector;
class TCollisionParams;
class TCapsulesTrivialBoundData;

class TGORender
{
public:
	static void FrameSetFOV(float fov);
	static void FrameRender_Enable(bool status);
	static void PrimSphere(const TMatrix4&, float, const TRGBA&, int, int, bool, bool);
	static void PrimLine(const TMatrix4&, const TVector&, const TVector&, float, const TRGBA&, bool);
	static void PrimList(const TMatrix4&, TArray<TVector>&, unsigned int, const TRGBA&, bool, bool);
	static void PrimMatrix(const TMatrix4&, float, float);
	static void ChangeResolution(int);
private:
	static bool s_frameRenderEnabled;
};

class TGOLight
{
public:
	static bool DynLight_Delete(TLightDescriptor* pLight);
	static TLightDescriptor* Light_Get(unsigned int handle);
	static TLightDescriptor* Light_ForceGet(unsigned int handle);
};

class TGO
{
public:
	static TReactionDescDetailed& GetDetailedReaction();
	static void WakeObject(IObject* pObject);
	static bool IsGameFrozen();
	static ISectorInfo* TestCollision_GetSectorInfoOfSector(int idxSector);
	static void NoiseMaskAdd(float Range, IObject* pObject, float severity);
	static void NoiseMaskRemove(IObject* pObject);
	static IMasterCamera* Interface_MasterCamera();
	static TDialogueEngine* Interface_DialogueEngine();
	static bool Map_QueryName(TString& dst);
	static float Rand(float max);
	static float RandUnit();
	static int RandInt(int max);
	static float RandInRange(float min, float max);
	static float RandPlusMinus(float baseline, float percent);
	static TVector2 RandNormal2();
	static TVector RandNormal();
	static TVector2 RandInUnitCircle();
	static TVector RandInUnitSphere();
	static void MoveRelative(IObject* pObject, float dynamicsTime, const TVector& worldDelta, const TRotation* pExtraRotation, bool checkForCollisions);
	static void MoveRotate(IObject* pObject, const TRotation& rotation);
	static void MoveRotatePan(IObject* pObject, float angle);
	static void HudDrawText(const char*, const THudDrawTextParams&);
	static void CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat);
	static IObject* Object_SpawnBegin(TScriptDef* pDef);
	static void SetPauseScreenDelayCount(int count);
	static void Collision_GlobalExcludeFlags(unsigned int type);
	static TVector Collision_GetCenter(IObject* pObject, int handle);
	static TSurfaceManager* GetSurfaceManager();
	static void List_GetAllObjects(TArray<IObject*>& dOutput);
	static void UpdateTouchList(IObject* pObject);
	static unsigned int AddNewTriggerEvent(const TTriggerInfo&);
	static void RecomputeSceneAmbient();
	static unsigned int GetSceneVersion();
	static void ScaleTime(float timeScale, int rampUpTicks, int holdTicks, int rampDownTicks);
	static void TimeScaleReset();
	static void TimeScalePush(int nInterpTicks, float scaleTimeSpeed);
	static void TimeScalePop(int nInterpTicks);
	static void TimeScaleSetOneTick(float fScale);
	static float TimeGetTotalElapsed();
	static float GetElapsedTimeThisFrame();
	static float GetTotalElapsedGameTime();
	static float GetTotalElapsedGameTimeWithPause();
	static bool InTimeFreezeMode();
	static float Time_GetTrueElapsed();
	static bool FullFrameHasElapsed();
	static float Time_GetModifiedElapsed();
	static bool Object_IsPersistent(IObject* pObject);
	static IObject* GetPlayer();
	static IObject* GetObject(int id);
	static void List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, TScriptDef* pScriptDef, bool includeChildren, unsigned int requiredManagerFlags, bool bIncludeGhosted);
	static TVector GetEyeLocation(IObject* pObject);
	static TVector GetChestLocation(IObject* pObject);
	static TVector GetCenter(IObject* pObject);
	static void GetBoundBox(IObject* pObject, TBoundBox& box);
	static bool Object_Damage(IObject* pObject, const TGDamage& damage);
	static bool Object_Destroy(IObject* pObject, IObject* pKilledBy, const TGDamage& damage, bool forceDeath = false);
	static bool Object_DestroyDelayed(IObject* pObject, float time, const TGDamage& damage);
	static void Object_Delete(IObject* pObject);
	static IObject* GetCamera();
	static ICameraControlManager* GetCameraManager();
	static void FreezeCamera(bool bFreeze);
	static void ResetCamera(TVector* dir, bool bSnap, bool bFacePlayer, float resetRate);
	static bool CameraFrozen();
	static bool SetRelativeObjectTickOrder(IObject* pTickFirst, IObject* pTickAfter);
	static bool Hier_SetParent(IObject* pParent, IObject* pChild);
	static void Hier_FreeChildren(IObject* pObject);
	static void ScaleSoundVolume(float scale);
	static void ScaleSFXVolume(float scale);
	static ICharacter* GetPrimaryCharacter();
	static ICharacter* GetSecondaryCharacter();
	static bool PlayCinematics();
	static bool Cine_IsCutsceneSkipping();
	static bool Cine_IsCutsceneFastForwarding();
	static bool Cine_WasLastCutsceneSkipped();
	static void Cine_SetStreamTime(float t);
	static float Cine_GetStreamTime();
	static void DumpTimerHierarchy();
	static bool WasRenderedThisFrame(IObject* pObject);
	static bool WasRenderedLastFrame(IObject* pObject);
	static bool ConsideredOnscreen(IObject* pObject);
	static void EnableHUD(bool enabled);
	static IObject* Hier_GetParent(IObject* pObject);
	static bool RenderEnabled(IObject* pObject);
	static float InWater(const TVector&, float*, IObject**);

	static void Collision_SetParams(IObject* pObject, unsigned int mode, unsigned int globalIgnoreClasses);
	static void Object_UpdateManagerFlags(IObject* pObject);
	static void Object_SetMovedBy(IObject* pObject, IObject* pMovedBy);
	static void Collision_Enable(IObject* pObject, bool status, int handle);
	static bool Collision_Enabled(IObject* pObject, int handle);
	static void Collision_EnableAll(IObject* pObject, bool status);
	static void Collision_EnableEach(IObject* pObject, bool status);
	static bool Collision_Enabled(IObject* pObject);
	static int Collision_Create(IObject* pObject, const TCollisionParams& pParams);
	static TCollisionParams* Collision_Get(const IObject* pObject, int handle);
	static void Collision_InitPhysics(IObject* pObject);
	static bool Collision_Update(IObject* pObject, const TCollisionParams& pParams);
	static void Collision_UpdateCapsules(IObject* pObject, int handle, const TCapsulesTrivialBoundData& trivialBound, bool bFirstTime);

private:
	static TArray<TNoiseMask*> m_dNoiseMask;
	static int s_pauseScreenDelayCount;
	static bool s_physicsEngineEnabled;
	static float s_streamCinematicTime;
	static bool s_hudEnabled;
};

#endif
