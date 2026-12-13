#ifndef ISCRIPTPROJECTILE_H
#define ISCRIPTPROJECTILE_H

#include "projectilemacro.h"
#include "IProjectileManager.h"
#include "IEntity.h"
#include "InstanceManager.h"
#include "Types_Instance.h"
#include "StdMathVector.h"
#include "StdMathMatrix.h"
#include "StdColor.h"
#include "StdIDString.h"
#include "EGlobalTextureProperties.h"

class TScrSequence;
class TFXHandle;
class TReactionTable;
class TGMAttachment;
class TRegisterCapsule;
class IScriptProjectile;
class TStripFXTemplate
{
public:
	TStripFXTemplate()
		: useStrip(false), lifetimeFade(true), texFrames(0), texFrameTicks(10), width(4.0f), segLen(12.0f), segLifeSecs(0.25f), texLen(12.0f), uScrollSpeed(0.0f), vScrollSpeed(0.0f), fadeInRatio(0.0f), fadeOutRatio(0.0f), color(1.0f, 1.0f, 1.0f, 1.0f)
	{
	}
	bool useStrip; // +0x0
	bool lifetimeFade; // +0x1
	int texFrames; // +0x4
	int texFrameTicks; // +0x8
	float width; // +0xc
	float segLen; // +0x10
	float segLifeSecs; // +0x14
	float texLen; // +0x18
	float uScrollSpeed; // +0x1c
	float vScrollSpeed; // +0x20
	float fadeInRatio; // +0x24
	float fadeOutRatio; // +0x28
	TRGBA color; // +0x2c
	TString texture; // +0x3c
};

class TDynLightParams;
class TGRenderParams;
class TScriptProjectileCallBack;

class TProjectileTemplateScript : public TProjectileTemplate
{
public:
	TProjectileTemplateScript()
	{
		templateId = 0;
		lifeTicks = 1200.0f;
		speed = 500.0f;
		effectId = 0;
		effectVariation = 0;
		type = 2;
		radius = 48.0f;
		length = 30.0f;
		finalRadius = 120.0f;
		finalLength = 300.0f;
		gravity = 1.0f;
		bumpObjects = false;
		growTicks = 0.0f;
		growRadiusTicks = 0.0f;
		growLengthTicks = 0.0f;
		impactAfterLife = false;
		impactGrowTicks = 0.0f;
		impactGrowRadiusTicks = 0.0f;
		impactGrowLengthTicks = 0.0f;
		impactRadius = 60.0f;
		impactLength = 30.0f;
		impactFinalRadius = 50.0f;
		impactFinalLength = 20.0f;
		impactLifeTicks = 1.0f;
		maxHits = 0;
		dieAfterHits = false;
		maxHitsPerTarget = 1;
		hitDelayTicks = 30.0f;
		impactWalls = true;
		impactWater = false;
		impactOnHit = false;
		impactLocksToTarget = false;
		impactThruCharacters = false;
		hitTargets = true;
		hitObjects = false;
		hitCharacters = true;
		hitPlayerOnly = false;
		bCollideWithObjects = false;
		largeProjectile = false;
		waitExistTicks = 0;
		waitGrowTicks = 0.0f;
		waitMoveTicks = 0.0f;
		// QUIRK: waitGravityTicks is left uninitialised (the constructor has no store for it)
		blockedByWalls = true;
		wallCollisionRadius = 0.0f;
		hitPickups = false;
		hitProjectiles = false;
		powerLevel = 1;
		homing = false;
		homingTicks = 0.0f;
		homingAcceleration = 600.0f;
		homingLockSpeed = false;
		lockSource = false;
		damage = 0.0f;
		damageType = 0;
		damageEffect = 0;
		damageObjectEffect = 0;
		damageEffectTicks = 0;
		damageOverride = false;
		renderCollision = false;
		meshRenderScale = 1.0f;
		deleteMeshOnImpact = false;
		maxHomingAngle = 0;
		bounce = false;
		bounceMinAngleOfIncidence = 0.785398185f;
		bounceThenImpact = false;
		bounceMax = 0;
		soundRange = 1000.0f;
		damageBrushes = false;
		checkSphereCenterToObjectTrace = true;
		minRampDamagePercent = 1.0f;
		burnSaturationPercent = 0.4f;
		burnType = 0;
		noHitReactingCharacter = false;
		dontCauseReactionOnReactingCharacter = false;
		range = 1200.0f;
		bLockOrientation = false;
		m_bWaterBased = false;
		hoverHeight = -1.0f;
		hoverAccelScale = 1.0f;
		m_DontTakeDamage = false;
		bAddBlendMode = false;
		bNoCollisionTillImpact = false;
		ringHeight = 12.0f;
		ringWidth = 12.0f;
		light = false;
		lightLifetime = 0.0f;
		lightRange = 500.0f;
		lightColor = TRGB(1.0f, 1.0f, 1.0f);
		lightIntensity = 1.0f;
		lightFadeInTicks = 0;
		lightFadeOutTicks = 0;
		impactLight = false;
		impactLightRange = 500.0f;
		impactLightColor = TRGB(1.0f, 1.0f, 1.0f);
		impactLightIntensity = 1.0f;
		impactLightFadeInTicks = 0;
		impactLightFadeOutTicks = 0;
		impactLightIdleTicks = 0;
		impactByMngr = false;
		magicOrb = false;
		bRandomSpeedNeverExceedsMax = true;
		minRandomNoise = 0.0f;
		maxRandomNoise = 0.0f;
		randomNoiseSpacing = 1.0f;
		randomNoiseDuration = 1.0f;
		controlAcceleration = 1000.0f;
		controlDeceleration = 0.0f;
		bControlConstantSpeed = true;
		controlMinSpeed = 0.0f;
		bControlFixedDirection = false;
		controlMaxFixedDirectionSlideSpeed = 800.0f;
	}
	unsigned int templateId; // +0x24
	float lifeTicks; // +0x28
	float speed; // +0x2c
	int effectId; // +0x30
	int effectVariation; // +0x34
	unsigned int type; // +0x38
	float radius; // +0x3c
	float length; // +0x40
	float finalRadius; // +0x44
	float finalLength; // +0x48
	float gravity; // +0x4c
	bool bumpObjects; // +0x50
	float growTicks; // +0x54
	float growRadiusTicks; // +0x58
	float growLengthTicks; // +0x5c
	bool impactAfterLife; // +0x60
	float impactGrowTicks; // +0x64
	float impactGrowRadiusTicks; // +0x68
	float impactGrowLengthTicks; // +0x6c
	float impactRadius; // +0x70
	float impactLength; // +0x74
	float impactFinalRadius; // +0x78
	float impactFinalLength; // +0x7c
	float impactLifeTicks; // +0x80
	unsigned int maxHits; // +0x84
	bool dieAfterHits; // +0x88
	unsigned int maxHitsPerTarget; // +0x8c
	float hitDelayTicks; // +0x90
	bool impactWalls; // +0x94
	bool impactWater; // +0x95
	bool impactOnHit; // +0x96
	bool impactLocksToTarget; // +0x97
	bool impactThruCharacters; // +0x98
	bool hitTargets; // +0x99
	bool hitObjects; // +0x9a
	bool hitCharacters; // +0x9b
	bool hitPlayerOnly; // +0x9c
	bool bCollideWithObjects; // +0x9d
	bool largeProjectile; // +0x9e
	int waitExistTicks; // +0xa0
	float waitGrowTicks; // +0xa4
	float waitMoveTicks; // +0xa8
	float waitGravityTicks; // +0xac
	bool blockedByWalls; // +0xb0
	float wallCollisionRadius; // +0xb4
	bool hitPickups; // +0xb8
	bool hitProjectiles; // +0xb9
	int powerLevel; // +0xbc
	bool homing; // +0xc0
	float homingTicks; // +0xc4
	float homingAcceleration; // +0xc8
	bool homingLockSpeed; // +0xcc
	bool lockSource; // +0xcd
	float damage; // +0xd0
	unsigned int damageType; // +0xd4
	unsigned int damageEffect; // +0xd8
	int damageObjectEffect; // +0xdc
	unsigned int damageEffectTicks; // +0xe0
	bool damageOverride; // +0xe4
	bool renderCollision; // +0xe5
	TString meshName; // +0xe8
	float meshRenderScale; // +0xec
	bool deleteMeshOnImpact; // +0xf0
	int maxHomingAngle; // +0xf4
	bool bounce; // +0xf8
	float bounceMinAngleOfIncidence; // +0xfc
	bool bounceThenImpact; // +0x100
	int bounceMax; // +0x104
	TString impactSound; // +0x108
	TString loopSound; // +0x10c
	TString fireSound; // +0x110
	float soundRange; // +0x114
	TString impactCharacterSound; // +0x118
	bool damageBrushes; // +0x11c
	bool checkSphereCenterToObjectTrace; // +0x11d
	float minRampDamagePercent; // +0x120
	float burnSaturationPercent; // +0x124
	int burnType; // +0x128
	bool noHitReactingCharacter; // +0x12c
	bool dontCauseReactionOnReactingCharacter; // +0x12d
	float range; // +0x130
	bool bLockOrientation; // +0x134
	bool m_bWaterBased; // +0x135
	float hoverHeight; // +0x138
	float hoverAccelScale; // +0x13c
	bool m_DontTakeDamage; // +0x140
	TIDString fxEvent; // +0x144
	bool bAddBlendMode; // +0x148
	bool bNoCollisionTillImpact; // +0x149
	float ringHeight; // +0x14c
	float ringWidth; // +0x150
	bool light; // +0x154
	float lightLifetime; // +0x158
	float lightRange; // +0x15c
	TRGB lightColor; // +0x160
	float lightIntensity; // +0x16c
	int lightFadeInTicks; // +0x170
	int lightFadeOutTicks; // +0x174
	bool impactLight; // +0x178
	float impactLightRange; // +0x17c
	TRGB impactLightColor; // +0x180
	float impactLightIntensity; // +0x18c
	int impactLightFadeInTicks; // +0x190
	int impactLightFadeOutTicks; // +0x194
	int impactLightIdleTicks; // +0x198
	bool impactByMngr; // +0x19c
	TStripFXTemplate stripFX; // +0x1a0
	bool magicOrb; // +0x1e0
	bool bRandomSpeedNeverExceedsMax; // +0x1e1
	float minRandomNoise; // +0x1e4
	float maxRandomNoise; // +0x1e8
	float randomNoiseSpacing; // +0x1ec
	float randomNoiseDuration; // +0x1f0
	float controlAcceleration; // +0x1f4
	float controlDeceleration; // +0x1f8
	bool bControlConstantSpeed; // +0x1fc
	float controlMinSpeed; // +0x200
	bool bControlFixedDirection; // +0x204
	float controlMaxFixedDirectionSlideSpeed; // +0x208

	virtual void XML_Serialize(TXMLPropertyFormatter& formatter); // +0x8
	virtual unsigned char PreCache(); // +0xc
	virtual IObject* Spawn(IObject* pobjOrigin, const TProjectileInfo& origin, IObject* pobjTarget, const TProjectileInfo& target, int lFXType, IObject* pobjOwner, IProjectileFX* pExplosion); // +0x10
};

class TProjectileLight
{
public:
	enum State
	{
		FADE_IN = 0,
		IDLE = 1,
		FADE_OUT = 2,
		DEAD = 3
	};

	int m_projID; // +0x0
	float m_lifetime; // +0x4
	float m_range; // +0x8
	float m_intensity; // +0xc
	float m_fadeInTime; // +0x10
	float m_idleTime; // +0x14
	float m_fadeOutTime; // +0x18
	TRGB m_color; // +0x1c
	float m_fadeOutTimeLeft; // +0x28
	float m_idleTimeLeft; // +0x2c
	float m_fadeInTimeLeft; // +0x30
	State m_state; // +0x34

	void FadeOut() // name reconstructed: the debug info records no symbol for this inline helper
	{
		m_fadeOutTimeLeft = m_fadeOutTime;
		m_state = (m_fadeOutTime > 0.0f) ? FADE_OUT : DEAD;
	}

	static TProjectileLight* Spawn(IScriptProjectile* pProjectile, float lifetime, float range, TRGB color, float intensity, float fadeInTime, float fadeOutTime, float idleTime);
	void Update(TDynLightParams& params);
};

unsigned char L_DynLightUpdate(TDynLightParams& params);
class TProjectileScriptHitData
{
public:
	IObject* pObject; // +0x0
	unsigned int numHits; // +0x4
	float waitHit; // +0x8
};
class TScriptProjectileCallBack
{
public:
	TScriptProjectileCallBack() : m_pProjectile(0) { }





















































































































































































































































	virtual void Tick(float) { }
	virtual void Render(const TGRenderParams&) { }
	virtual void Event_Delete() { }
	virtual unsigned char PreCache() { return 0; }
	IScriptProjectile* GetProjectile() { return m_pProjectile; }

	IScriptProjectile* m_pProjectile; // +0x4
};

class IScriptProjectile : public IEntity
{
public:




































	INSTANCE_RTTI(IScriptProjectile, IEntity)

	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IScriptProjectile();
	virtual bool Init();

	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	virtual ICharacter* GetAttackOwningCharacter() const;
	virtual bool QueryReactionClassify(TArray<TString>& dList) const;
	virtual bool QueryAttackerClassify(TArray<TString>& dList) const;
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params);
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual void Event_ChangeSector(const ISectorInfo*, const ISectorInfo*);
	virtual void Event_PostPhysics(TEventParams_PostPhysics&);
	virtual void Event_Delete();

	virtual unsigned char Ignores(IObject* pObject);





























	virtual TVector GetTargetDirection() const { return m_target.vDirection; }
	virtual void ExecuteHitObject(IObject* pObject);
	virtual void ExecuteHitCharacter(ICharacter* pCharacter, TRegisterCapsule* pCapsule, const char* pUseLabel);
	virtual void AttachMesh(IObject* pMesh);
	virtual void InitImpact(const TEventParams_ProjImpact& params);

	TTypeInfoPrim m_ownerclassid; // +0x1e0
	TString m_attackerLabel; // +0x1e4
	TScrSequence* m_pAttackerSequence; // +0x1e8
	float m_scale; // +0x1ec
	TProjectileTemplateScript m_data; // +0x1f0
	TProjectileInfo m_origin; // +0x400
	TProjectileInfo m_target; // +0x440
	int m_owner; // +0x480
	int m_secondaryOwner; // +0x484
	int m_victim; // +0x488
	TReactionTable* m_pReactionTable; // +0x48c
	float m_length; // +0x490
	float m_radius; // +0x494
	bool m_bImpacting; // +0x498
	TVector m_stickOffset; // +0x4a0
	int m_stickID; // +0x4b0
	bool m_bDeleteMe; // +0x4b4
	TVector m_oldPosition; // +0x4c0
	TVector m_lastVelocity; // +0x4d0
	IObject* m_pMesh; // +0x4e0
	float m_scaleTime; // +0x4e4
	TVector m_originalPath; // +0x4f0
	bool m_bIsInWater; // +0x500
	TSound m_fireSound; // +0x504
	TSound m_loopSound; // +0x564
	TSound m_impactSound; // +0x5c4
	TSound m_impactCharacterSound; // +0x624
	TGMAttachment* m_pSourceAttachment; // +0x684
	TVector m_pushVector; // +0x690
	bool m_bProjectileIsControlled; // +0x6a0
	TProjectileLight* m_pIdleLight; // +0x6a4
	TProjectileLight* m_pImpactLight; // +0x6a8
	unsigned int m_nTestAgainstFlags; // +0x6ac
	TArray<TProjectileScriptHitData> m_dHits; // +0x6b0
	TFXHandle* m_pFXEvent; // +0x6bc
	unsigned int m_stripID; // +0x6c0
	float m_controlRandomNoiseSpacingTrack; // +0x6c4
	float m_controlRandomNoiseDurationTrack; // +0x6c8
	TVector m_controlRandomNoise; // +0x6d0
	TScriptProjectileCallBack* m_pScriptProjectileCallBack; // +0x6e0
	TVector m_applyFixedDirectionVelocity; // +0x6f0

	static TScriptDef* GetClassScriptDef();
	void HitWall(const TVector& hitPoint, const TVector& hitNormal, const TVector& hitVelocity, TTextureMaterialType materialType);
	void SetBounds(bool bFirst);
	void HitTarget(const TMatrix4& collMat, const TVector& collNormal, IObject* pobjTarget, TRegisterCapsule* pCapsule, TTextureMaterialType materialType, int SubIndex);
	static unsigned char GetBonePosition(IObject* pObject, const TIDString& boneName, TVector& position);
	void Orientate(const TVector& path, bool bFirst);
	TVector GetTargetPosition();
	TVector GetSourcePosition();
	void LoadMesh();
	TMatrix4 MeshMatrix();
	void SetData(const TProjectileTemplateScript& data, const TProjectileInfo& origin, const TProjectileInfo& pobjTarget, IObject* pOwner, IObject* pVictim, int, float scale, IProjectileFX*, TGMAttachment* pSourceAttachment, IObject* pSecondaryOwner);
	void HandleGrowth(float deltaTime);
	void HandleLife(float deltaTime);
	void HandleHover(float deltaTime);
	void TickProjectileControl(float deltaTime);
	unsigned char DeleteIfCinematicStarts();
	void RampDamage(float& damage, IObject* pobjTarget);

	IScriptProjectile();
};

#endif
