#ifndef ICHARACTER_H
#define ICHARACTER_H
#include "IEntity.h"
#include "TGameFacialAnimation.h"
class TCharScriptData;
class TAI;
class TCollisionParams;
class ICharacterCapsules; class TGMCharMesh; class TReactionExt; class TImmunityEntry; class TAttackCollision; class TRegisterCapsule; class TGMAttachment; class TScrSequence; class IBrushPersistent; class IScriptProjectile; class ITriggerActivate; class TPushBoneData; class TEventParams_ArrivedAtPatrol; class TEventParams_LeavingPatrol; class TEventParams_BackupCalled; class TEventParams_BackupArrived; class TScriptMessage; class TCommitCharacterPhysics;
class TMeshReference
{
public:
	const char* m_Description;
	const char* m_pMeshNameHR;
	const char* m_pMeshNameLR;
	const char* m_pDialogueTag;
};

class TCharacterInformation
{
public:
	const char* Get_MeshName(unsigned int identifier, bool lowRes) const
	{
		for (unsigned int i = 0; m_dMeshData[i].m_Description; ++i)
			if (i == identifier)
				return lowRes ? m_dMeshData[identifier].m_pMeshNameLR : m_dMeshData[identifier].m_pMeshNameHR;
		return 0;
	}

	const char* m_ScriptName;
	int m_cylinderHeight;
	int m_cylinderRadius;
	int m_worldCylinderHeight;
	int m_worldCylinderRadius;
	const char* m_textureSet[5];
	const char* m_textureSet_Head[5];
	TMeshReference m_dMeshData[12];
	const char* m_globalTexturePrefix;
};






class IMasterCamera;
class TIKManager;
class TCharacterInventory;
class TAITrans;
class THideBound;
class IPickup; class IPointSpawnPlayer;































































































































































































































































































class ICharacter : public IEntity
{
public:
	void Rumble(const char* pName, float time, float fadeUpTime, float fadeDownTime, bool bLoop, int rumbleSource, float range);
	INSTANCE_RTTI(ICharacter, IEntity)
	static TScriptDef* GetClassScriptDef();
	void SetInputStreamId(int inputStreamId);
	TCharacterInformation* pBaseInformation;
	bool m_bCanUseInventory;
	bool m_bDropOffLedgeGrabbing;
	bool m_lowresMesh;
	unsigned int m_MeshIdentifier;
	void SetCamera(IMasterCamera* pCamera);
	// m_TextureIndexStart, m_TextureIndexStart_Head, m_TextureIndexTrigger, m_pTextureSuffixOverride
	// m_noLagDelta, m_animationTranslationLastApplied, m_renderOffsetPosition, m_renderOffsetAnim
	// m_wallOffsetPosition, m_renderOffsetIntendedPosition, m_scriptOffsetPosition, m_animOffsetPosition
	// m_idleOffsetPositionTarget, m_idleOffsetPositionCurrent, m_renderOffsetTelemetry, m_parentMovement
	// m_targetScale, m_timeToTargetScale, m_templateForCharacterManager, m_anchored, m_anchorPoint
	// m_scriptInterpTarget, m_scriptInterpCurrent, m_scriptInterpDelta, m_nTicksInSequence, m_nTicksInLayeredSequence
	// m_castShadow, m_lightSourceShadow, m_pShadowInfo, initialized, m_className, m_meshSpec, m_pMesh
	// m_neverUpdateMesh
	unsigned char unk1EC[0x388 - 0x1ec];
	TGMCharMesh* m_pMesh; // +0x388
	unsigned char unk38C[0x390 - 0x38c];
	unsigned int m_aObjectGroup;
	// m_excludeCombatAnims, m_disallowNearFade, m_amITicking, m_firstFixedTickPassTimeElapse, m_bShutDownOptimization
	// m_shutDownOptimizeTimer, m_bShutDownWasBehindCamera, DLG, pState
	unsigned char unk394[0x434 - 0x394];
	TCharScriptData* pScriptData;
	int inputId;
	// m_debugInputMode, m_soundHandle, m_pTriggerWhenHit, m_pTriggerWhenDying, m_pTriggerWhenDyingFromPlayer
	// m_pTriggerWhenNoHealth, m_pTriggerWhenStunned, m_lowHealthLevel, m_fCriticalHealth, m_bDrown
	// m_rAir, m_rAirMax, m_rAirIncrementPerSec, m_rAirDecrementPerSec, m_rAirHealthDamageDelayTime
	// m_rAirHealthDamageTimer, m_rAirHealthDamage, m_ddScriptTriggerEventList, m_lastSoundPlayed
	// m_lastSoundPlayedHandle
	unsigned char unk43C[0x45c - 0x43c]; float m_fCriticalHealth; unsigned char unk460[0x4c4 - 0x460];
	bool m_bIsPlayer;
	// m_rPitch, m_lastLocalHitVelocity, m_bFallingDeath, m_AllowPhysicsControllerToDelete
	// m_DeletePhysicsController, m_pPhysicsControl, m_PrevPhysicsControl, m_physicsControlDone
	// m_forcedTrajectory, m_applyGravity, m_nTickZeroTranslation, m_cineSaveInfo
	// m_bTickDisabledViaCinematics, m_bExternalCineControlled, m_bExternalCineControlledOnSpline
	// m_enabledEnvironCollisions, m_pDerivedClassAssignRenderMatrix, m_dNonprimaryHitSurface
	// m_targetCylinderRadius, m_targetCylinderHeight, m_onMaterialType, pCapsules, m_bSpawned
	// m_hiddenFromScript, m_verticalLagPercentComplete, m_unconvertedMomentumBlockValue
	// m_unconvertedMomentumVector, m_unconvertedMomentumAttackerMatrix, m_unconvertedMomentumAttacker
	// m_randomMomentumDirection, m_elapsedSinceTick, m_lastHitBy, m_lastGuyIHit, m_bHitByFallingBody
	// m_forceShadowsOn, m_healthRegenRate, m_healthChangeType, m_pBodyPartRenderer, m_classHint
	// m_lastReaction, m_lastReactionPowerLevel, m_timeStandingStillWithEnemy, m_bCinematicDeath
	// m_bCinematicApplySpeedScale, m_bInvincible, m_deathCountdown, m_delayDestroy, m_percentDestroyWipe
	// m_ticksSinceInit, m_lastAppliedMomentum, m_onSceneGeometryLastFrame, m_pLocalBrushStandingOn
	// m_localBrushStandingOnIndex
	unsigned char unk4C5[0x4e4 - 0x4c5]; TCommitCharacterPhysics* m_pPhysicsControl; unsigned char unk4E8[0x540 - 0x4e8];
	ICharacterCapsules* pCapsules; // +0x540
	unsigned char unk544[0x560 - 0x544];
	TMatrix4 m_unconvertedMomentumAttackerMatrix;
	unsigned char unk5A0[0x610 - 0x5a0];
	TVector m_floorNormal;
	TVector m_lastGroundContactPoint;
	unsigned short m_floorSurfaceFlags;
	float m_DistanceToGround;
	int m_sameSlopedContactPointCount;
	IPointSpawnPlayer* m_pPointSpawnPlayer;
	int m_minTween;
	bool m_applyAutoMinTween;
	bool m_peekingTargets; unsigned char unk646[0x824 - 0x646]; // m_bLoadedDefaultInventory, m_desttorsoIKPosition
	// m_lastTorsoIKPosition, m_bTorsoIK, m_bTurnIK, m_bFloating, m_dynamicHeightData, m_dItems, m_alwaysOnGroundHack, m_saveHoming, m_antiHoming, m_bWallAnimationsRotated, m_wallDistance
	// bAddedVerticalVelocityThisTick, m_dDelayedScripts, m_bIgnoreCharacterCollisions, m_bAutoResetDefensiveCapsules, m_hackInitialized, m_allowCharacterOverlap, m_bDisableRootRelHold
	// m_bUpdateProspects, m_lastPositionOnGround, m_saveDebugPosition, m_cameraOffset, m_cameraNoticeable
	// m_bBossCharacter, m_bNoGetUp, m_setAttackPowerLevel, m_shiftAttackPowerLevel
	// m_shiftDefensePowerLevel, m_shiftDefenseBlockPowerLevel, m_shiftAttackBlockPowerLevel
	// m_setAttackRankFlags, m_throwTargetCapsule, m_throwTargetOffset, m_lastWallPushDirection
	// m_wallPushEnabled, m_bCharacterPushEnabled, m_initialHealthPercent, m_timeUntilCollisionRemoved
	// m_openLevel, m_fadeTime, m_timeSinceDeathInitiated, m_pLoadBalancer, m_smoothUpdate, m_borrowLight
	// m_counterFeeezeTicks, m_freezeScriptTicks, m_nextDamageBurnType, m_hitScriptExecute
	// m_preventAutoUnfadeHeldItemTime, m_bBlockCarryRuleThisTick, m_animateHead, m_animateHeadMaxCamDist
	bool m_headTrack; // +0x824
	unsigned char unk825[0x852 - 0x825]; bool m_bForceHeadTarget; // m_checkHeadTrackLOS, m_spineBoneIndex, m_spine2BoneIndex, m_torsoTweenPercent, m_renderDisabledTickCount, m_headPosition, m_headBoneIndex, m_bForceHeadTarget
	int m_headTarget; // +0x854
	// m_headTween, m_headTargetTimer, m_headZ, m_intendedHeadZ, m_talkY, m_intendedTalkY, m_talkTargetTimer
	// m_lastPhonemeFrame, m_minDepthToSwim, m_swimSurfaceOffset, m_lastDieDialogThread
	// m_cutSceneUnTriggered, m_blurEffect, m_bInitialCapsuleDefensiveEnabled, m_bOverrideTargetImmunity
	// m_initialAnimationDesc, m_ikAimTargetPrimary, m_ikAimTargetSecondary, m_WallSplatHeightTopCylinder
	// m_WallSplatHeightBottomCylinder, m_WallSplatHeightStep, m_WallSplatMaterialType, m_isPlayerOne
	// m_defaultTableSoundVolume, m_defaultTableSoundRange, m_sightModifier, m_hiddenBoundSightRange
	// m_hiddenBoundNoiseRange, m_dHiddenBoundUnaffectedCharacters, m_hideBounds, m_pCharScriptEvents
	// m_pUsePrecachedCSVTable, m_bAIEnabledDuringCutscenes, m_facialAnimation, m_intendedFacingDir
	// m_eventManagers, m_pLoadInfo, m_pIKManager, m_primaryBoundType, m_pFootstepManager
	// m_nIdleTransitionCountdown, m_pSysAttractor, m_attractToBoneIndex, m_buddyCharacterID
	// m_bUseBuddySystem, m_bAllowRumble, m_bHordeShutdown, m_pHordeManager, m_deleteInventory
	// m_activateInventory, m_animPreview, m_dImmunity, m_dSeqBoundTriggers, m_dynamicHealth
	// m_pCharLighting, m_timeSinceLastUpdate, m_lod, m_notifiedKillerOfDeath, m_lightProfile
	// m_dFadeSequence, m_bScriptTicked, m_timeSinceScriptTicked, m_pInventory, m_nTeleportBehavior
	// m_dTeleportTarget, m_nLastTeleportIx, m_pTriggerSequence
	float m_headTween; float m_headTargetTimer; TVector m_headZ; TVector m_intendedHeadZ; unsigned char unk880[0x8b4 - 0x880]; // m_talkY through m_lastDieDialogThread
	bool m_cutSceneUnTriggered; // +0x8b4
	unsigned char unk8b5[0x918 - 0x8b5]; TGameFacialAnimation m_facialAnimation; unsigned char unk960[0xa50 - 0x960]; // m_blurEffect through m_bAIEnabledDuringCutscenes; m_intendedFacingDir onward
	TAI* ai;
	// m_pAIData, m_speakerTag, m_pSpeakerName, m_dBumpList, m_bFrictionSnap, m_friction, m_hitsThisSequence
	// m_testAgainstFlags, m_bCollideWithStatics, m_bReactionsInCinematics, impactWallSoundDelay, m_slideOffEdges
	// m_slideOffLedgeTimer, m_slideOffRailingTimer, m_wallBumpDelay, m_fallingHitDelay, m_powerLevel, m_maxPowerLevel
	// m_bTickedThisFrame, m_preventWallSplatTimer, m_aTeleportTargetRelativeData, m_idledTime, m_idleTransitionTime
	// m_idleMinTransitionTime, m_idleMaxTransitionTime, m_bSerializedData, m_defaultAddBlendMode, m_delayCylinderUpdate
	// m_pPowerSlide
	unsigned char unkA54[0xae0 - 0xa54];
	// Virtual functions in vtable order: the overrides, then the slots ICharacter adds (129 to 271).
	float Health_Get() const; float Health_GetMax() const;
	IObject* GetHeadTracking(); void SetHeadTracking(IObject* trackObject, float timeToTrack);
	void ResetHeadTracking(float delayBeforeTrackAgain); void PlayExpression(const char* name, float duration, float interpTime);
	bool GetHeadBoneWorldMatrix(TMatrix4& m);
	TCollisionParams* GetPrimaryBound() const;
	float GetPrimaryBoundHeight() const;
	float GetPrimaryBoundRadius() const;
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_ConstructDefaults();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ICharacter();
	virtual bool Init();
	virtual int QueryInputStreamId();
	virtual float QueryRenderAlpha(bool applyNearFade);
	virtual void Trigger();
	virtual void Ghost();
	virtual void UnGhost();
	virtual void InstantKill(IObject* pKilledBy);
	virtual bool Sleep_AttemptToSleep();
	virtual bool Cine_IsEventTypeSupported(int nType);
	virtual void Cine_Tick(float fElapsed);
	virtual bool Cine_IsPlaying();
	virtual bool Cine_IsOnSpline();
	virtual const char* Cine_GetScriptName();
	virtual void Tick(const TGTickParams& params);
	virtual void FixedTick(const TGTickParams&);
	virtual void Render(const TGRenderParams&);
	virtual float Render_ComputeAlphaFadeDistance(const TMatrix4& cameraMatrix);
	virtual bool Mesh_Get(TGMMeshSpec*&, TGMMesh*&);
	virtual int GetLight(TArray<unsigned int>&);
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject*, const TGTargeterTransform& aTransform) const;
	virtual ICharacter* GetAttackOwningCharacter() const;
	virtual unsigned int ObjGroup_Get() const;
	virtual bool QueryReactionClassify(TArray<TString>&) const;
	virtual bool QueryAttackerClassify(TArray<TString>&) const;
	virtual TTextureMaterialType GetTextureMaterialType(int);
	virtual void Event_HearNoise(TEventParams_HearNoise&);
	virtual void Event_TakeDamage(TEventParams_TakeDamage&);
	virtual void Event_InitiateDeath(TEventParams_InitiateDeath& params);
	virtual void Event_Die(TEventParams_Die&);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual bool Event_Timer(const TEventParams_Timer&);
	virtual void Event_LoseParent(const TEventParams_LoseParent&);
	virtual void Event_PostPhysics(TEventParams_PostPhysics&);
	virtual void Event_Delete();
	virtual void Event_PlayingAssociatedSound(const TEventParams_PlayingAssociatedSound&);
	virtual void Event_CineStart();
	virtual void Event_CineEnd();
	virtual void Event_PhysicsPush(TEventParams_PhysicsPush&);
	virtual void Mtx_SetWorld(const TMatrix4& _input);
	virtual TVector GetVelocityCenterPosition() const;
	virtual void Interpolate(const TGInterpolateParams&);
	virtual void Object_Remove();
	virtual void DelayedInit();
	virtual bool InitRequest();
	virtual void InitInLevel();
	virtual bool Render_Init(TRenderGameData* pData);
	virtual void GatherSequences(TSequenceUsageTracker*);
	virtual void SerializeCheckpoint(TArchive& aArchive);
	virtual bool SerializeSaveGame(TArchive& aArchive);
	virtual void ApplySoundPosOffset(TVector&);
	virtual TAnimPreview* GetAnimPreview();
	virtual void ActivateAINavigation(unsigned int NavigationFlags);
	virtual bool DoIK_Tick(const TGTickParams&);
	virtual TIKManager* IK_Spawn();
	virtual void UpdateCarryRule(int tween, bool bForceLayer);
	virtual bool HandleFallingDeath();
	virtual TCharacterInventory* SpawnInventory();
	virtual TMatrix4 GetFuturePositionEstimate(float time) const;
	virtual bool CharRequiresFixedTick();
	virtual void Prop_Serialize_InventoryItems();
	virtual void SpawnPrecacheItems();
	virtual int SearchForHeadTarget();
	virtual bool SpecialHandleTrans(const TAITrans&);
	virtual void Event_EnterHideBound(const THideBound* bound);
	virtual void Event_ExitHideBound(const THideBound* bound);
	virtual TCharacterInventory* Inventory();
	virtual void LoadInventory();
	virtual IPickup* LoadInventoryItem(TTypeInfoPrim inventoryID, unsigned int state, bool bDrop);
	virtual IPickup* LoadEntityIDInventoryItem(int, unsigned int, bool);
	virtual IPickup* LoadInventoryItem(IObject* object, unsigned int state, bool bDrop);
	virtual bool CanHitCharacter(ICharacter* pDefender);
	virtual bool ExecuteScript(const char* pScript, float delayTime);
	virtual bool CanProcessUse() const;
	virtual void DismemberEvent();
	virtual const char* ClassName();
	virtual float GetDefaultHeight();
	virtual float GetDefaultRadius();
	virtual float GetDefaultWorldHeight();
	virtual float GetDefaultWorldRadius();
	virtual bool Set_Mesh(int index);
	virtual ICharacter* GetEnemy(bool bIncludeSearchEnemy);
	virtual bool IsMoving(bool ignoreParent);
	virtual void Teleport(const TMatrix4& matrix, bool affectRotation, bool affectCamera, bool bClearSequence, bool removeController, bool);
	virtual int GetAlertLevel() const;
	virtual void SetAlertLevel(int);
	virtual bool Reaction_Call(const TEventParams_Bump* params, class TAttackCollision& data, class TScrSequence** ppSequence);
	virtual bool Reaction_Handle(const TEventParams_Bump* params, const TReactionExt& reaction, unsigned int hitLocation, const TAttackCollision* pAttackCollision, TImmunityEntry* pImmunity, int damageType);
	virtual void ModifyDamage(float&, IObject*, ICharacter*, int);
	virtual unsigned int Reaction_QueryHitLocation(ICharacter*, const TVector& defenderLocalHitPos, const TVector& defenderLocalHitVelocity, const TRegisterCapsule* pCapsule);
	virtual bool ShouldUpdateBonesEvenWhenOffscreen();
	virtual void TickScript(const TGTickParams& params);
	virtual TGMAttachment* Attachment_Add(const TIDString& strName, const TMatrix4& worldPosition);
	virtual void ApplyAnimationDelta(TVector& translation, float& rotationAngle, float t);
	virtual TVector GetChestPosition();
	virtual TVector GameAdjustQueuedMotion(const TVector& incoming, float);
	virtual void TickPhysics(const TGTickParams& params);
	virtual bool BlockVelocityChanges();
	virtual bool ClimbOffLedge();
	virtual void SlideOffLedge();
	virtual bool SlideOffRailing();
	virtual void Phys_RemoveController();
	virtual void PrimaryBound_Scale(float scaleRadius, float scaleHeight, bool forceUpdate);
	virtual bool UpdatePrimaryBoundSize();
	virtual bool ShouldCombatCamTrack();
	virtual bool GetBoneWorldMatrixByName(const TIDString& pBoneName, TMatrix4& m);
	virtual bool GetBoneWorldMatrixByIndex(short index, TMatrix4& m);
	virtual bool SetHeadBoneIndex();
	virtual bool AttemptTalkToCharacter(ICharacter** listener, TIDString* speakerTag, bool justCheckIfAvailable);
	virtual bool CanTalkToCharacter() const;
	virtual bool IsValidTalkToCharacter(ICharacter* pFriend);
	virtual bool OnConversation(bool);
	virtual unsigned int GetDisposition();
	virtual void GenerateBroadcastCommand(int);
	virtual void Dynamic_Spawn(ICharacter* pSource);
	virtual void Render_GetCustomAmbient(TRGBA& ambient, const TGRenderParams&);
	virtual TVector Render_GetOffset();
	virtual TVector Render_GetPosition();
	virtual int GetStalkTargetOverride() const;
	virtual void Health_Setup(float health);
	virtual void Health_Change(float delta, bool, IObject* pAttacker);
	virtual float ScaleDamageForDifficultyLevel(float damage);
	virtual void Power_Change(float delta);
	virtual bool InitMinimal();
	virtual void DynamicSpawnSetIndex(int);
	virtual void InformEnteringSequence(const TScrSequence* pSequence, int tweenTicks, int);
	virtual void InformLeavingSequence(const TScrSequence* pSequence);
	virtual void InformEnteredSequence(const TScrSequence* pSequence);
	virtual void InformLoopedSequence(const TScrSequence* pSequence);
	virtual bool CanUseDoor() const;
	virtual void Event_ArrivedAtPatrol(TEventParams_ArrivedAtPatrol&);
	virtual void Event_LeavingPatrol(TEventParams_LeavingPatrol&);
	virtual void Event_ScriptSpawnedProjectile(IScriptProjectile*);
	virtual void Event_PlayStreamedCinematic();
	virtual void Event_HitByProjectile(IScriptProjectile*, TImmunityEntry*);
	virtual void Event_DestroyedObject(IObject*);
	virtual void Event_KilledEnemy(ICharacter* pEnemy);
	virtual void Event_ReducedEnemyHealthToZero(ICharacter*);
	virtual void Event_Grabbed();
	virtual void Event_TriggerActivate(ITriggerActivate*);
	virtual void Event_StartSwimming();
	virtual void Event_BumpObject(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual void Event_BoneBump(TArray<TPushBoneData>& dPushBoneData, int numcheck, float deltaTime);
	virtual void Event_PreHitReactingCharacter(const TEventParams_Bump&, TAttackCollision&, ICharacter*);
	virtual void Event_HitReactingCharacter(const TEventParams_Bump&, TAttackCollision&, ICharacter*);
	virtual bool Event_WallSplat(const TEventParams_Bump& params, TEventOutput_Bump&, float distanceToWall);
	virtual void Event_InitiateDeathFade();
	virtual void Event_CutSceneStart();
	virtual void Event_CutSceneStop();
	virtual void Event_InWater();
	virtual void Event_Footstep(unsigned int);
	virtual void Event_HitByReactingCharacter(ICharacter*);
	virtual void Event_HitBy(ICharacter*);
	virtual void Event_HitBy(const TAttackCollision&);
	virtual void Event_FriendWasAttacked(ICharacter*, ICharacter*);
	virtual void Event_PulledAlarm(IObject*, ICharacter*, bool);
	virtual void Event_HeldItemPutAway(IPickup*);
	virtual void Event_GaveHit(const TScrSequence*, ICharacter*);
	virtual bool Event_PlayReaction(const TAttackCollision*, const TScrSequence*);
	virtual void Event_ReactionTrans(const TScrSequence*);
	virtual void Event_ReceivedMessage_Script(TScriptMessage*);
	virtual void Event_CallForBackup(TEventParams_BackupCalled& params);
	virtual void Event_BackupArrived(TEventParams_BackupArrived&);
	virtual void Event_SetInteractionPosition(const TMatrix4&);
	virtual bool Movement_Drop(const TVector& position, TArray<IObject*>& dSurface, TTextureMaterialType& onMaterial);
	virtual void UpdateDistanceToGround();
	virtual void HandleBumpWorld(const TEventParams_Bump& params, TEventOutput_Bump& output, bool bHitWall);
	virtual bool HandleBumpWorldLedgeCheck(const TEventParams_Bump& params, TEventOutput_Bump& output, const TVector& wallNormal);
	virtual bool IgnoreBrushBump(const TEventParams_Bump& params, IBrushPersistent* pBrush) const;
	virtual void DieAsPlayer(TEventParams_Die&);
	virtual bool IsAffectedByPain(unsigned int) const;
	virtual bool IsSwimmingOnSurface() const;
	virtual void SetFriction(float friction);
	virtual void SnapFriction();
	virtual void FX_Init();
	virtual void SendTriggerEvent(int idx, bool untrigger);
	virtual TMatrix4 GetSightMatrix();
	virtual void DefineControllers();
	virtual TAI* AI();
	virtual void RunAway(float);
	virtual void SetCanCallForBackup(bool);
	virtual void SetCharacterWasCalledForBackup(bool);
	virtual TVector GetAIRopePosition(const TVector&, const TVector&) const;
	virtual int PlayDialogLine(char* type, char* tag, bool bForceTime, bool bPlayDuringCine, char* conditionOverride);
	virtual bool IsPlayingDieDialog();
	virtual bool IsMatchForDialogName(const char* pName);
	virtual TString GetAlarmSequence();
	virtual bool HeadBoneIsNotVertical();
	virtual void GetSecondaryHeadTrackingTargets(TArray<IObject*>&, float);
	virtual void AnimateHead(float elapsed);
	virtual void InitPhysics();
	virtual bool VerticalIntersection(ICharacter* pCharacter, TVector& horizontalDelta);
	virtual void DumpData();
	virtual void HandleOldFormatInitialSequence();
	virtual void TeleportNotify();
	bool IsCategory(unsigned int seq) const;
	bool IsCategory(unsigned int nCategory1, unsigned int nCategory2) const;
};

#endif
