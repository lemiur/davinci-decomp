#ifndef IPICKUP_H
#define IPICKUP_H
#include "IMesh.h"

class ICharacter; class ICharacterCapsules; class TAIWeaponData; class TAttackCollision; class TCollisionResponseParams; class TEventOutput_Bump; class TEventParams_Bump; class TFXHandle; class TGMMeshSpec; class TGRenderParams; class TGTickParams; class TLightingDesc; class TPlane; class TReactionExt; class TReactionTable; class TRule_PickupRule; class TScrSequence; class TWeaponProperties;
enum EAccessoryType { ACC_NOTACCESSORY = -1, ACC_HAT, ACC_MASK, ACC_FAN, ACC_COUNT };
enum EPersistBetweenLevelsMode { PM_AlwaysPersist, PM_NeverPersist, PM_IfHealthNotReset };
enum SETUPMODE { SETUPMODE_PHYSICS, SETUPMODE_STOPPED, SETUPMODE_STOPONFIRSTBUMP };





































































































































// Only the members the cinematic events reach are declared; the virtuals and the rest of the layout are not yet.
class IPickup : public IMesh
{
public:

	PROPERTY_RTTI(IPickup, IMesh)
virtual void PlayAnimation(char* pszAnim, bool loop, float speed, short skipTicks, float fTweenTime);
	virtual void StopAnimation();
	virtual int GetPower() const;
	virtual bool IsAWeapon() const;
	virtual bool IsObjectTriggerActivateReady();
	virtual TWeaponProperties* GetWeaponProperties();
	virtual void SetWeaponPropertiesName(const char* pszName);
	virtual TString GetWeaponPropertiesName();
	virtual bool CanInteractFade();
	virtual bool SetAnimation(TString name, bool bLoop, float speed);
	virtual void Position();
	virtual bool HandlePickup(IPickup*);
	virtual void BePickedUp(ICharacter* pNewOwner);
	virtual void BeHeld(ICharacter* pCharacter, bool bShow);
	virtual void BeOwned(ICharacter* pCharacter);
	virtual void BeDropped();
	virtual void Attach(const TIDString& objectAttachment, const TIDString& pickUpAttachment);
	virtual void Attach(const TIDString& boneName, const TMatrix4& offSet);
	virtual void AttachToObject(IObject* pObject, const TMatrix4& attachLoc);
	virtual void AttachToCharacter(ICharacter* pCharacter, const TMatrix4& attachLoc, short boneIndex);
	virtual bool IsHeld() const;
	virtual void AddSpin(float spin);
	virtual void AddMotion(const TVector& wsVel);
	virtual bool Throw(bool, IObject*, const TVector*, float);
	virtual void Launch(const TVector& inTarget, bool bNoTarget, bool bAdjustForGeometry, float speedPortion);
	virtual bool Reaction_Handle(const TReactionExt&, const TAttackCollision*);
	virtual void UpdatePhysicsAndCollisions(const TGTickParams& params);
	virtual void SetVisible(bool bState);
	virtual void Pack();
	virtual void PlaceInWorld(const TMatrix4& tm);
	virtual bool TrajectoryValid(const TVector& trajectory, const TVector& target);
	virtual void SpecialTickCases();
	virtual void SetGravity();
	virtual bool HandAttackSticks(ICharacter*);
	virtual bool CanPickup(ICharacter*) const;
	virtual bool CanAIPickup() const;
	virtual bool HandleProcessUse(ICharacter* pCharacter) const;
	virtual void SetPickupMode(unsigned int mode);
	virtual void SetAttackerSequence(ICharacter* pCharacter);
	virtual void FireEvent(int style, const TVector&);
	virtual void PlayFireFX(int style);
	virtual void Event_UsedOnDoor();
	virtual void Event_Swing();
	virtual void Event_Manipulate();
	virtual void Event_TakeOut();
	virtual void Event_PutAway();
	virtual void UnFire(const TScrSequence*, const TVector&);
	virtual void FixupRenderPosition(TGRenderParams& params, TMatrix4& tmTemp);
	virtual bool IsVisible();
	virtual bool Inventory_Use();
	virtual bool Inventory_MeshGet(TGMMeshSpec*& _spec, TGMMesh*& _mesh);
	virtual bool ForceInstantPack(ICharacter*);
	virtual ICharacter* CharacterOwner() const;
	virtual IObject* Owner() const;
	virtual void SetOwner(IObject* pObject);
	virtual int& GetPreviousOwnerID() const;
	virtual int& GetOwnerID() const;
	virtual bool HasOwner() const;
	virtual void SnapTween();
	virtual bool AllowImpact();
	virtual void GetSafePosition();
	virtual bool IsInSolid();
	virtual void FadeUp(float rate, int delayTicks);
	virtual void FadeDown(float rate);
	virtual void SetFadePercent(float percent);
	virtual bool Faded();
	virtual TReactionTable* UseReactionTable();
	virtual bool CanProvideTargetRequirement(TTypeInfoPrim classType);
	virtual bool AllowFXImpact();
	virtual bool BlocksWeapons(int type);
	virtual bool HitWeaponTargets();
	virtual void PlayHitEnemyDialog(ICharacter* pEnemy);
	virtual char* GetPickupRuleName() const;
	virtual TMatrix4 Weapon_GetMuzzle(bool);
	virtual bool DoubleWeaponMode() const;
	virtual void Render_CustomViewport(const TGRenderParams&);
	virtual void InventoryRender(const TGRenderParams&, float, TLightingDesc&);
	virtual void SetCollision(bool bEnable, bool bIgnoreCharacters, bool bAllowSelfDamage);
	virtual void Event_MakeNoise(const TEventParams_Bump*);
	virtual void Event_BumpEnv(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual void Event_BumpOther(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual void Event_HitChar(ICharacterCapsules* pCapsules, int capsuleIndex);
	virtual void Event_ComeToRest(IObject* pRestUponObject);
	virtual void Tick_DoInSolidTest();
	virtual void HandleCollisionDecal(const TEventParams_Bump&);
	virtual bool StickToWorld(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual bool StickToCharacter(ICharacter* pCharacter, const TMatrix4& stickPoint, short boneIndex);
	virtual bool SetThrowTarget(ICharacter*, TVector*);
	virtual bool SeekHeartTarget();
	virtual void ModifyAttackData(TAttackCollision&);
	virtual void CauseReaction(ICharacter* pCharacter, int capsuleIndex);
	virtual bool GeometryOpenToOwner(IObject* pObject) const;
	virtual void RestOnPlane(IObject* pRestUponObject, const TMatrix4& tmStartMatrix, const TPlane& aPlane, float fTween);
	virtual void PersistAtLevelLoad();
	virtual void Event_MeshRendered(const TGRenderParams&);
	virtual bool AutoGhostForGiveController();
	virtual int SpecialPickupCode();
	virtual int GetHand() const;
	virtual TMatrix4 UpdateHeldPosition(float elapsedTime, bool bApplyNewMatrix);
	virtual bool CanEquip() const;
	virtual bool StayInHandUntilDead() const;
	virtual void SetCanEquip(bool bCanEquip);
	virtual bool CanPack(ICharacter*) const;
	virtual bool IsWearWhenPacked() const;
	virtual void SetWearWhenPacked(bool bState);
	virtual void SetWearAttachmentPoint(const TIDString& pName);
	virtual TIDString& GetWearAttachmentPoint() const;
	virtual void BeWorn();
	virtual bool StraightToInventory(IPickup*) const;
	virtual void IgnoreObject(IObject* pObject);
	virtual bool Ignores(const IObject* pObject) const;
	virtual bool CanPlayerDrop();
	virtual bool CanKnockLoose();
	virtual void SetDroppable(bool bDrop);
	virtual void SetCanKnockLoose(bool bCanKnockLoose);
	virtual void SetSetupMode(SETUPMODE SetupMode);
	virtual bool GetAmmoCount(int&, int&);
	virtual bool PersistBetweenLevels(bool);
	virtual bool ShowInInventory();
	virtual bool AllowStickToCharacters();
	virtual void CapsuleScale(float scaleRadius, float scaleLength);
	virtual TVector Mesh_Offset();
	virtual void Reset();
	virtual void KnockedLoose();
	virtual bool ReadyToUse();
	virtual float GetRenderAlpha(const TGRenderParams& params, const TVector&, bool, int);
	virtual void LockPosition(bool bLock);
	virtual bool MatchDialogCondition(const char* pName);
	virtual bool Unlocks(unsigned int type);
	virtual void Event_Used();
	virtual bool Condition(int);
	virtual bool ThreatToCharacter(ICharacter*);
	virtual void Event_NoRoomInInventory();
	virtual bool ExceedsMaximum(ICharacter* pOwner);
	virtual bool CountsForMaximum(IPickup* pPickup);
	virtual void Event_Grabbed(ICharacter*, bool);
	virtual void Break();
	virtual TAIWeaponData* GetWeaponData();
	virtual void SetSwitchHand(bool bState);
	virtual void AmmoRequestCollisionFX(const TVector&, const TVector&, float);
	virtual void WeaponAnimSet(TString, bool, float, short, float);
	virtual void Weapon_NoAmmoSound();
	virtual bool Weapon_AutomaticRepeatFire();
	virtual void Weapon_ReloadAnim(int);
	virtual void Weapon_ReloadAmmo(bool);
	virtual bool Weapon_ReloadReady();
	virtual bool Weapon_IsAbleToReload();
	virtual bool Weapon_FireReady();
	virtual bool Weapon_PointingAt(IObject*, float);
	virtual TVector Weapon_AimVector();
	virtual void SetWearingAcessory(bool bWear, bool);
	virtual bool IsWearingAcessory();
	virtual EAccessoryType AccessoryType();
	virtual bool UseSameWearAttachment(IPickup* pCompare);
	virtual void LoadWeaponProperties();
	virtual void CreateWeaponProperties();
	virtual bool IsRootRelForced();
	virtual void SetRootRelForced(bool bForced);
	virtual bool IsWorn();
	virtual void Inventory_Ghost();
	virtual void Inventory_UnGhost();
	virtual TRule_PickupRule* GetPickupRules();
	virtual void PlayDamageSound(const TEventParams_Bump&);
	virtual int GetPickupPriorityLevel();
	virtual int GetMaxPack();
	virtual bool MaxPackRequiresHoldOne();
	virtual bool MustStayInHand(ICharacter* pOwner);
	virtual EPersistBetweenLevelsMode GetPersistBetweenLevelsValue();
	virtual void SetPersistBetweenLevels(EPersistBetweenLevelsMode Value);
	virtual void SetCanPack(bool CanPack);
	virtual TMatrix4& GetLastRenderMatrix();
	virtual bool SpawnParticleEventProcessor(const TIDString& strAttachment, const TIDString&);
	virtual TFXHandle* GetEventProcessor();
	virtual bool DamageSelfInWalls();
	virtual void Execute_HitChar(ICharacterCapsules* pCapsules, int capsuleIndex);
	virtual void AdjustStickPoint(ICharacter*, TMatrix4& stickPoint);
	virtual TMatrix4 GetTwoHandedTransform();
	virtual void Event_Stopped();
	virtual char* GetAttackSequenceName();
	virtual TMatrix4 GetAlignmentMatrix(const TVector& path);
	virtual void UpdateCollideWithObjects();
	virtual void PrecacheOptionalMeshes();
	virtual bool DamageObject(IObject* pVictim);
	virtual void GetCollisionResponseParams(const TEventParams_Bump& bumpParams, TCollisionResponseParams& aParams);
	virtual void UpdateFX(const TMatrix4& tmWorld);
	virtual void UpdatePhysics(float fElapsed);
	virtual void SetWeaponData(TAIWeaponData& data);

	bool m_precacheVersion; // +0x370
	bool m_fIntrinsic;
	int m_moveMode; // +0x374
};
#endif
