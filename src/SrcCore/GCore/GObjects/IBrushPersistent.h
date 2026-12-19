#ifndef IBRUSHPERSISTENT_H
#define IBRUSHPERSISTENT_H

#include "IBrush.h"
#include "TMoverSounds.h"
#include "BreakProperties.h"
#include "TBreakController.h"
#include "Types_Instance.h"
#include "GOTypes.h"
#include "ILensFlare.h"
class TGMMesh;
class TModelSpec;
class TCollisionInterface;
class IPortal;
class TRenderGameData;
class TPathNodeConnection;

// How a brush sorts against alpha geometry.
enum TBrushSort { BRUSHSORT_AUTOMATIC, BRUSHSORT_ASALPHA, BRUSHSORT_ASOPAQUE, BRUSHSORT_FORCE_DWORD = 0x7fffffff };
// Whether a brush renders as part of the scene.
enum TBrushPartOfScene { BRUSHSCENE_AUTOMATIC, BRUSHSCENE_INDEPENDENT, BRUSHSCENE_FORCE, BRUSHSCENE_FORCE_DWORD = 0x7fffffff };

// TMoverLighting -- how a brush that moves is lit.
class TMoverLighting
{
public:
	TMoverLighting() { m_ignoreParallelLights = false; receiveSceneShadows = false; shadowSceneFromStatic = false; indexScaleFactor = 3; }
	bool m_ignoreParallelLights;
	bool shadowSceneFromStatic;
	bool receiveSceneShadows;
	unsigned int indexScaleFactor;
	void Prop_Serialize(TScriptDef* pDef)
	{
		pDef->Prop_AddBool("Ignore parallel lights", m_ignoreParallelLights, 0);
		pDef->Prop_AddBool("Shadow Scene Static?", shadowSceneFromStatic, 0);
		pDef->Prop_AddBool("Receive Scene Shadows?", receiveSceneShadows, 0);
		const char* pScaleDesc[] = { "x 8 (large texels, coarse)", "x 4", "x 2", "x 1 (default)", "/ 2", "/ 4", "/ 8", "/ 16 (tiny texels, detailed)", 0 };
		pDef->Prop_AddDrp("Scale Lightmap Res", indexScaleFactor, 0, pScaleDesc);
	}
};












































// IBrushPersistent -- a brush that lives as its own object: it can move, break, block things and be triggered.
class IBrushPersistent : public IBrush
{
public:
	ENTITY_RTTI(IBrushPersistent, IBrush)
	IBrushPersistent();
	virtual ~IBrushPersistent();
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual bool StaticMeshesCastShadows();
	virtual void Set_FadeOpacity(float opacity, TArray<IObject*>* pdLinkedObjects);
	virtual void Trigger();
	virtual void Ghost();
	virtual void UnGhost();
	virtual bool Sleep_AttemptToSleep();
	virtual bool Cine_IsEventTypeSupported(int nType);
	virtual void Cine_Tick(float fElapsed);
	virtual bool Cine_SetTime(float fTime);
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	virtual bool Reaction_IsBreakable() const;
	virtual TTextureMaterialType GetTextureMaterialType(int nSubIndex);
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params);
	virtual void Event_Die(TEventParams_Die& params);
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual void Event_Delete();
	virtual void Event_CineStart();
	virtual void Event_CineEnd();
	virtual void Mtx_SetWorld(const TMatrix4& input);
	virtual void Mtx_SetRelative(const TMatrix4& relative, bool applyDeltaToChildren);
	virtual bool Render_Init(TRenderGameData* pData);
	virtual void ModifyPath(TPathNodeConnection& connection);
	virtual bool ModifiesPath(const unsigned char& bBlocked, const TVector& v1, const TVector& v2);
	virtual unsigned int GenerateCollisionClass();
	virtual void UnblockPortals();
	virtual bool QueryMeshStatus(int& nStatus, bool& bDone);
	virtual bool Moveable() const;
	virtual bool ExportCollision() const;












	unsigned int lightingGroup; // +0x1e0
	bool bLightingGroupValid; // +0x1e4
	bool bDirty; // +0x1e5
	IObject* m_pTriggerOnEncroachPlayer; // +0x1e8
	TGMMesh* m_pMesh; // +0x1ec
	TModelSpec* m_pModelSpec; // +0x1f0
	TCollisionInterface* pCollision; // +0x1f4
	bool m_animating; // +0x1f8
	bool m_isSoundPlaying; // +0x1f9
	bool m_bDestroyOnEncroach; // +0x1fa
	bool m_bIgnoreCollisionWhenEncroaching; // +0x1fb
	bool m_bHitPlayerWhenNavigating; // +0x1fc
	float m_previousKeyTime; // +0x200
	TString m_damagerReactionName; // +0x204
	TBrushSort m_sort; // +0x208
	TBrushPartOfScene m_sceneRender; // +0x20c
	int persistentBrushHandle; // +0x210
	bool m_disableSceneRender; // +0x214
	bool invisible; // +0x215
	bool m_forceVisibleInEditor; // +0x216
	TMoverLighting m_lighting; // +0x218
	int m_unitsPerGrid; // +0x220
	IPortal* m_portalToBlock; // +0x224
	bool m_portalIsBlocked; // +0x228
	TSound m_soundData; // +0x22c
	TMoverSounds m_aMoverSounds; // +0x28c
	float boundSphereRadius; // +0x3c8
	unsigned int m_forcePhysicsClass; // +0x3cc
	unsigned int m_zBias; // +0x3d0
	unsigned int m_collideMode; // +0x3d4
	unsigned int m_collisionAction; // +0x3d8
	bool m_blockCamera; // +0x3dc
	bool m_bBlockAIVision; // +0x3dd
	bool m_blockPathNodes; // +0x3de
	bool m_bBlockProjectiles; // +0x3df
	bool m_bBlockPlayer; // +0x3e0
	bool m_bBlockNPC; // +0x3e1
	bool m_bBlockFloaters; // +0x3e2
	bool m_blockChunks; // +0x3e3
	bool m_bIgnoreLightCollision; // +0x3e4
	bool m_triggerWhenGrabbed; // +0x3e5
	bool m_triggerWhenWallHugged; // +0x3e6
	ChunkSystem::TBreakController m_breakController; // +0x3e8
	TBreakController m_aBreakController; // +0x460
	bool m_movementThisTick; // +0x474
	float m_fPreviousCinematicTime; // +0x478
	float m_fCurrentCinematicDelta; // +0x47c
	bool m_fadeWhenOccludingPlayer; // +0x480
	IObject* m_fadeWhenOccludingPlayer_Passthrough; // +0x484
	bool m_castStencilShadows; // +0x488
	bool m_bAttackCharacters; // +0x489
	bool m_bBreakWhenAttackCharacters; // +0x48a
	float m_delayDamage; // +0x48c
	float m_delayDamageTime; // +0x490
	float m_damageOverride; // +0x494
	bool m_oneWayCollision; // +0x498
	float m_oneWayCollisionAngle; // +0x49c
	TVector m_oneWayCollisionDirection; // +0x4a0
	TRenderDataBoundSphere m_boundSphere; // +0x4b0
	float m_partialTime; // +0x4c0
	bool m_collided; // +0x4c4
	float m_lastHitSoundTime; // +0x4c8
	bool m_bModifiesPathNetwork; // +0x4cc
	TArray<IObject*> m_includedInstances; // +0x4d0
	TArray<IObject*> m_excludedInstances; // +0x4dc
	TSound m_characterHitSound; // +0x4e8
	TArray<IObject*> m_dEncroachingList; // +0x548







	virtual bool CanCharactersStandUpon() { return true; }
















	virtual unsigned int GetCollisionPhysClasses() { return 0; }









	virtual bool ModifiesPaths() { return m_bModifiesPathNetwork; }


	virtual bool Hier_Allow() { return true; }






	virtual bool FadeWhenOccludingPlayer() const { return m_fadeWhenOccludingPlayer; }




	virtual bool IsHierarchical() { return true; }
























	virtual bool InitModifyNetworkOn() { return !m_ghosted; }
};





// IInvisibleBrush -- a brush that blocks and collides but is not drawn.
class IInvisibleBrush : public IBrushPersistent
{
public:

	ENTITY_RTTI(IInvisibleBrush, IBrushPersistent)
	IInvisibleBrush();
	virtual ~IInvisibleBrush();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
};
// ICameraBlocker -- a brush that only blocks the camera.
class ICameraBlocker : public IBrushPersistent
{
public:


	ENTITY_RTTI(ICameraBlocker, IBrushPersistent)
	ICameraBlocker();
	virtual ~ICameraBlocker();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
};

#endif
