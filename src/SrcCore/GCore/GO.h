#ifndef GO_H
#define GO_H

#include "StdRtti.h"
#include "StdMathTrig.h"
#include "StdDynArray.h"
#include "StdColor.h"
#include "StdMathMatrix.h"
class TSurfaceMini;
class TSoundParams;
class TTextureProperties;
class TReactionDescDetailed;
class TNoiseMask;
class TNoiseListener;
class TEventParams_HearNoise;
class ISectorInfo;
class IMasterCamera;
class TDialogueEngine;
class TGO_Editor;
class TRotation;
class TScrSequence;
class TCollisionResponseParams;
#include "StdString.h"
#include "StdHash.h"
#include "StdHashString.h"
class TLightDescriptor;
class TDynLightParams;
class TTriggerInfo;
class THudDrawTextParams;
class IObject;
class TWorldParams
{
public:
	bool m_isWall;
	bool m_isGround;
	bool m_contactPointValid;
	TVector m_contactPoint;
	unsigned short m_surfaceFlags;
	unsigned char m_pad[3]; // DWARF: m_pad at +0x22, upper bound 2
	TTextureProperties* m_pTextureProperties;
	int m_nAttachedObject;
	IObject* m_dAttachedObject[6];
};

class TEventParams_Bump
{
public:
	bool m_myTick;
	float m_time;
	float m_dynamicsTime;
	TVector m_normal;
	TVector m_movement;
	TVector m_incomingVelocity;
	TMatrix4 m_targetMatrix;
	IObject* m_pTouched;
	TMatrix4 m_matrixAtCollisionTime;
	int m_handle;
	int m_subIndex;
	int m_otherHandle;
	int m_otherSubIndex;
	bool m_hitWorld;
	TWorldParams m_world;
	unsigned int m_eOtherClass;
};
class TEventOutput_Bump
{
public:
	unsigned char m_ignoreCollision;
	unsigned char m_continueProcessingThisTick;
	TVector m_newVelocity;
	TVector m_newDelta;
	unsigned char m_modifyMatrix;
	TMatrix4 m_matrixToChangeTo;
	unsigned char m_makeChildOf;
};
class TEventParams_Touch
{
public:
	bool m_myTick;
	IObject* m_pObject;
	int m_handle;
	int m_subIndex;
	int m_otherHandle;
	int m_otherSubIndex;
};
class TEventParams_UnTouch
{
public:
	bool m_myTick;
	IObject* m_pObject;
	int m_handle;
	int m_subIndex;
};
class TEventParams_PhysicsPush
{
public:
	const TEventParams_Bump* m_pBump;
	TVector m_delta;
	float m_borrowTime;
	bool m_moveWithoutColliding;
};

class TParamsMapSet
{
public:
	bool jumpToShell;
	bool nextInSequence;
	const char* pNewName;
	int spawnIndex;
	bool mapCompleted;
};

class TProximity
{
public:
	TProximity() : ignoreProximity(true) {}
	enum { CYLINDER, SPHERE, BOX } type;
	TProximity(const TVector& _location, float _radius) { type = SPHERE; ignoreProximity = false; location = _location; range.x = _radius; } // SHH go.h:110
	bool InProximity(const TVector& point) const
	{
		if (!ignoreProximity)
		{
			TVector delta = location - point;
			switch (type)
			{
			case CYLINDER:
				return MAbs(delta.y) <= range.y && delta.x * delta.x + delta.z * delta.z <= range.x * range.x;
			case SPHERE:
				return delta.LengthSquared() <= range.x * range.x;
			case BOX:
				return MAbs(delta.x) <= range.x && MAbs(delta.y) <= range.y && MAbs(delta.z) <= range.z;
			}
		}
		return true;
	}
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
class TCollision;
class TCollisionParams;
class TCapsulesTrivialBoundData;

class TGUIFont;
class TIDString;
#include "bindstrings.h"

class TTrivialMesh;
class TMeshModelInterface;
class TRectangle;
class TProjectorLight;
class TCollisionInterface;
class TLightingDesc;
class TFileName;
class TETexture;
class TTextReader;
class ICharacter;
class TGOMover
{
public:
	static TCollisionInterface* GetCollisionData(int persistentBrushHandle);
	static bool IsBrushLoaded(int handle);
	static bool MoverGetBoundSphere(int brushHandle, TVector& center, float& radius, const TMatrix4& matrix);
	static bool Render(int brushHandle, const TMatrix4& matrix, unsigned int flags, const TRGBA& color, const TLightingDesc* pDesc);
};
class TGOMovie
{
public:
	static bool Play(const TFileName& movieFile, bool async, bool, bool (*syncCallback)(void));
};
class TGOFont
{
public:
	static void* FontCreateFromFile(TETexture* pImage, TTextReader* pFilename, float masterScale);
	static bool FontDestroy(void* fontHandle);
	static void SetCurrentFont(const char* name);
	static void DrawString(int id, float x, float y, const unsigned char* str, const TColor& color, float scaleX, float scaleY, float angle);
	static void DrawStringAbsoluteCoordinate(int id, float x, float y, const unsigned char* str, const TColor& color, float scaleX, float scaleY, float angle);
	static void DrawASCIIString(int id, float x, float y, const char* str, const TColor& color, float scaleX, float scaleY, float angle);
	static void DrawASCIIStringAbsoluteCoordinate(float x, float y, const char* str, const TColor& color, float scaleX, float scaleY, float angle);
	static float GetStringWidth(int id, const unsigned char* str, float scale);
	static float GetASCIIStringWidth(int id, const char* str, float scale);
	static float GetHeight(int id, float scale);
	static float GetMasterScale(int id);
	static bool Draw2D_Rectangle(const TRectangle* pRect, bool fill, TColor color, bool alphaBlend, float depth, bool ignoreDepthRead);

	struct TFontRecord
	{
		TString m_filename;
		int m_fontId;
		TGUIFont* m_pData;
	};
	static void Init();
	static int m_AutoRegisterFontNum;
	static void* sm_cachedFont;
	static THash<TFontRecord*>* sm_pFontIDMap;
	static THashString<TFontRecord*, 101>* sm_pFontFileMap;
	static THashString<TFontRecord*, 101>* sm_pFontNameMap;
	static void Release();
	static bool RegisterFont(const char* filename, const char* name, int optID);
	static int GetFontIDFromFileName(const char* filename);
	static bool IsFontAvailableFromFileName(const char* filename);
	static void* GetFontHandle(int id);
	static void* GetFontHandle(const char* name);
	static TFontRecord* GetRecord(int key);
};

class TGORender
{
public:
	static void DebugText(float x, float y, const char* szStr, TColor color, float scale);
	static void DrawScreenFilter(const TRGBA& color, bool waitTillEndOfFrame, bool noOverlap);
	static int GetResolution_Width();
	static int GetResolution_Height();
	static bool GetResolution(int* pDstWidth, int* pDstHeight);
	static void GetSafeRect(TRectangle* safeRect, bool isText);
	static void TrivialMesh_Uncache(TTrivialMesh& input);
	static TMeshModelInterface* TrivialMesh_GetMeshIF(const TTrivialMesh& input);
	static void QueryResolution(int* width, int* height);
	static void QueryUIVectors(TVector& screenOffset, TVector& screenScale);
	static void SetBloomEnable(bool isEnabled);
	static void SetBloomParams(float red, float green, float blue, float cutOffThreshold, unsigned char bloomScale);
	static void SetBloomType(int bloomType);
	static void SetHeatHazeEnable(bool isEnabled);
	static void SetHeatHazeParams(float amplitudeX, float amplitudeY, float displacement, float tickScale, float velocityX, float velocityY);
	static void SetFoggingEnable(bool isEnabled);
	static void SetFoggingParams(float nearDistance, float farDistance, float red, float green, float blue, float fogDensity, bool bIncludeAlpha, bool bIncludeFarthest, void* hTexture);
	static void SetWipeEnable(bool isEnabled);
	static void SetWipeParams(int direction, float durationSeconds);
	static void SetXFadeEnable(bool isEnabled);
	static void SetXFadeParams(float durationSeconds);
	static void SetFeedbackEnable(bool isEnabled);
	static void SetFeedbackParams(float scale);
	static void SetObjectGlowEnable(bool isEnabled);
	static void SetObjectGlowState(bool on);
	static void SetObjectGlowParams(float red, float green, float blue);
	static void SetCCTVEnable(bool isEnabled);
	static void SetCCTVParams(float noiseScale, float barScale, float barSpeed);
	static void SetCCTVTextures(void* pNoiseTexture, void* pBarsTexture);
	static void PauseFXCaptureScreen();
	static void PauseFXReleaseScreen();
	static void PauseFXBlendScreen(float blendVal);
	static void SetStillBlurEnable(bool isEnabled);
	static void SetStillBlurParams(float xZoom, float yZoom);
	static void SetStillBlurTexture(void* pBlurTexture);
	static void SetBlurEnable(bool isEnabled);
	static void SetBlurParams(float red, float green, float blue, float blendAmount);
	static void AddProjector(TProjectorLight* light);
	static void RemoveProjector(TProjectorLight* light);

	static void CoordinateSystem(const TMatrix4&, const TVector&, const TVector&, const TRGBA&, const TRGBA&, const TRGBA&);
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
	static THash<TLightDescriptor*>* hLight;
	static unsigned int handleCounter;
	static void Init();
	static void Term();
	static void SceneShutdown();
	static void Light_GatherInRange(TArray<unsigned int>& dDst, unsigned int mask, const TVector& center, float radius, bool objectIsStatic, bool moveableLightsOnly, bool excludeDynamic);
	static bool Light_Free(unsigned int handle);
	static unsigned int Light_Allocate();
	static void Light_CreateModify(TLightDescriptor* pDescriptor);
	static TLightDescriptor* DynLight_Spawn(void* pAppData, bool (*updateCallback)(TDynLightParams&), float lifeTime, const TVector& location, float range, unsigned int type, const TRGB& color, float intensity, const TVector& direction);
	static bool DynLight_Delete(TLightDescriptor* pLight);
	static TLightDescriptor* Light_Get(unsigned int handle);
	static TLightDescriptor* Light_ForceGet(unsigned int handle);
};

class TGO
{
public:
	static const char* Interface_GetGameName();
	static bool DialogUnload(void* sample);
	static bool InShellMode();
	static bool RunningEngine();
	static bool RunningEditor();
	static bool GameShuttingDown();
	static IObject* Object_Spawn(TTypeInfoPrim id, IObject* pOwner, const TMatrix4& matrix);
	static IObject* Object_Spawn(TScriptDef* pDef, IObject* pOwner, const TMatrix4& matrix);
	static bool Object_SpawnEnd(IObject* pObject, IObject* pOwner, const TMatrix4& matrix, bool allowInitInLevel);
	static void SetPlayer(ICharacter* player);
	static bool AIDisabled();
	static bool GodMode();
	static bool UseAttackRanges();
	static bool InViewFrustum(const TVector& position, float radius);
	static bool InViewFrustumEntirely(const TVector& position, float radius);
	static bool WorldToScreen(TVector2& screen, const TVector& world);
	static bool ScreenToWorld(TVector& world, const TVector2& screen, bool clipNearDepth, float depth);
	static int TestCollision_GetSectorOfPoint(const TVector& location);
	static ISectorInfo* TestCollision_GetSectorInfoOfPoint(const TVector& location);
	static bool RenderHUDEnabled();
	static bool StopSound(int handle);
	static int PlaySound(void* sample, const TSoundParams& params, unsigned int slot, IObject* pAssociateWithObject);
	static void MakeNoise(IObject* pNoiseMaker, const TVector& location, float radius, float volume, int Severity);
	static void SetMovieVolume(float volume);
	static bool GetButton(COMMAND com, INPUT_STREAM is, bool debounce);
	static float GetControl(COMMAND com, INPUT_STREAM is);
	static void AppendAudioLanguageString(TString& strFile);
	static bool Cine_IsCutsceneRunning();
	static TReactionDescDetailed& GetDetailedReaction();
	static void WakeObject(IObject* pObject);
	static bool IsGameFrozen();
	static void FreezeGame(bool bActive, bool pauseSound, bool bFreezeMusic);
	static int Lookup_SectorToSegment(int iSector);
	static bool Map_Set(const TParamsMapSet& params);
	static bool TestCollision_IsDynamicallyWalkable(TCollision* pOutput, const TVector& v1, const TVector& v2, float, float);
	static bool TestCollision_ObjectInSolid(IObject* pObject, unsigned int type, TVector* pAdjustment);
	static bool TestCollision_PointInSolid(const TVector& location, float radius, bool testAgainstLocalBSPs, unsigned int typeOverride);
	static ISectorInfo* TestCollision_GetSectorInfoOfSector(int idxSector);
	static void NoiseListenerAdd(int SeveritySensitivity, const TVector* pPosition, IObject* pListener, void* pUserData, void (*pCallback)(TNoiseListener*, const TEventParams_HearNoise*));
	static void NoiseMaskAdd(float Range, IObject* pObject, float severity);
	static void NoiseMaskRemove(IObject* pObject);
	static IMasterCamera* Interface_MasterCamera();
	static TDialogueEngine* Interface_DialogueEngine();
	static TArray<unsigned int> s_dLightChanged;
	static void SceneShutdown();
	static void Init();
	static void Term();
	static int s_nRunningDirectorCount;
	static int s_userCineIsRunningLock;
	static bool s_bPlayerOnly;
	static TGO_Editor* s_pEditor;
	static bool s_loadContainsWaterSectors;
	static bool s_loadContainsWaterUnknown;
	static float s_soundVolumeCache;
	static void SetPortalBlockState(IObject* pObject, int portalId, bool isBlocked);
	static TTextureProperties* Collision_GetSurfaceFlags(int id, TSurfaceMini* pOutput);
	static bool PlayerDeathReload(const char* message);
	static THash<IObject*>* HashedInstances();
	static IObject* GetObjectByName(const TIDString& name);
	static bool Map_QueryName(TString& dst);
	static float Rand(float max);
	static float RandUnit();
	static int RandInt(int max);
	static float RandInRange(float min, float max);
	static float RandPlusMinus(float baseline, float percent);
	static TVector2 RandNormal2();
	static TVector RandNormal();
	static TScrSequence* EnvironmentalAttack(IObject* pTarget, IObject* attacker, const char* attackName, const TVector& attackPoint, int damageType, float damageOverride, bool haltTargetVelocity);
	static void Collision_CalculateResponse(const TCollisionResponseParams& aParams, TVector& vVelocityResult, TRotation& rotResult);
	static TVector L_ReboundVelocity(const TVector& velocity, const TVector& normal);
	static TVector InterpolateNormal(const TVector& normal1, const TVector& normal2, float t);
	static TVector2 RandInUnitCircle();
	static TVector RandInUnitSphere();
	static bool MovePush(IObject* pObject, const TVector& delta, float borrowTime, const TEventParams_Bump* pAssociatedBump);
	static void MoveRelative(IObject* pObject, float dynamicsTime, const TVector& worldDelta, const TRotation* pExtraRotation, bool checkForCollisions);
	static void MoveRotate(IObject* pObject, const TRotation& rotation);
	static void MoveRotatePan(IObject* pObject, float angle);
	static void HudDrawText(const char*, const THudDrawTextParams&);
	static void CreateObjectTimer(IObject* pObject, int handle, int milisecondDelay, bool continuallyRepeat);
	static IObject* Object_SpawnBegin(TTypeInfoPrim id);
	static void UpdatePhysicsMatrix(IObject* pObject, const TMatrix4& matrix, bool bTranslationHappened);
	static void MoveTo(IObject* pObject, float dynamicsTime, const TMatrix4& matrix, bool checkForCollisions);
	static void Transform_GetDelta(const TMatrix4& matrixFrom, const TMatrix4& matrixTo, TVector& output_delta, TRotation& output_rotation);
	static IObject* Object_SpawnBegin(TScriptDef* pDef);
	static void SetPauseScreenDelayCount(int count);
	static void Collision_GlobalExcludeFlags(unsigned int type);
	static TVector Collision_GetCenter(IObject* pObject, int handle);
	static TSurfaceManager* GetSurfaceManager();
	static void List_GetAllObjects(TArray<IObject*>& dOutput);
	static void List_GetTypeNames(TArray<TString>& dName, TTypeInfoPrim runTimeId, bool includeSlayerOnlyInstances);
	static void UpdateTouchList(IObject* pObject);
	static unsigned int AddNewTriggerEvent(const TTriggerInfo&);
	static void RecomputeSceneAmbient();
	static void PreRender();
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
	static void List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, unsigned int managerFlag);
	static void List_GetNearObject(TArray<IObject*>& dList, const TProximity& proximity, TScriptDef* pScriptDef, bool includeChildren, unsigned int requiredManagerFlags, bool bIncludeGhosted);
	static TVector GetEyeLocation(IObject* pObject);
	static TVector GetChestLocation(IObject* pObject);
	static TVector GetCenter(IObject* pObject);
	static bool TestCollision_BlockedMovement(TEventParams_Bump* dst, IObject* pObject, const TVector& delta, const TMatrix4* pModifyStartingPosition, const bool& bOverideTestAgainstToSolidObject);
	static bool TestCollision_NearGround(TEventParams_Bump* dst, IObject* pObject, float distance, const TMatrix4* pModifyStartingPosition);
	static bool GetWorldBoundBox(TBoundBox& aWorldBound);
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
	static bool TestCollision_LineTrace(IObject* pTestAgainst, TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int nPhysicsClassesToTestFor, bool bCollideIfGhosted, int* pSubHandleIndex);
	static bool TestCollision_LineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject*>* pdpIgnore, int* pSubHandleIndex, bool bAutomaticallyCollideWithScene);
	static bool TestCollision_LongLineTrace(TCollision& coll, const TVector& p1, const TVector& p2, float radius, unsigned int physicsClass, IObject** pHitObject, TSurfaceMini* pOutput, TArray<IObject*>* pdpIgnore, int* pSubHandleIndex, bool bAutomaticallyCollideWithScene, int numSegs);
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
	static TRGBA s_ambientLightAssign[4];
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
	static TArray<IObject*> s_dDummyList;
	static TArray<TNoiseListener*> m_dNoiseListener;
	static TArray<TNoiseMask*> m_dNoiseMask;
	static int s_pauseScreenDelayCount;
	static bool s_physicsEngineEnabled;
	static float s_streamCinematicTime;
	static bool s_hudEnabled;
};

#endif
