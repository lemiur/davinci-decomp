#ifndef IOBJECT_H
#define IOBJECT_H

#include "IInstance.h"
#include "GOTypes.h"
#include "StdMathMatrix.h"
#include "StdColor.h"
#include "StdString.h"

class TObjectPathData;
class TIC_Physics;
class ISectorInfo;
class IStreamSegment;
class TBindSectorChild;
class TObjectTickData;
class TObjectLightingState;
class TCinematics;
class IEnabler;
class IRenderDisabler;
class TCollisionInterface;
class TMeshWorld;
class TCinematic;
enum CINESTATE { CINESTATE_STOP, CINESTATE_PLAY, CINESTATE_DIRECTOR_PLAYING };

class TOwnership
{
public:
	IObject* child;
	IObject* parent;
	IObject* sibling;
};

class TSleepMode
{
public:
	short inSector;
	bool neverSleep;
	bool asleep;
};

class TInstRenderData;



class TTriggerMessage;
class TGTickParams;
class TGPreRenderParams;
class TGRenderParams;
class TGMMeshSpec;
class TGMMesh; class TGMAttachment; class TIDString;
class TLightingUseStatic { public: int* m_pHandle; }; // where Lighting_UseStatic reports the object's static lighting handle
class TGTargetProspect;
class TGTargeterTransform;
class TTargetAttackInfo;
class ICharacter;
class TEventParams_Bump;
class TEventOutput_Bump;
class TEventParams_HearNoise;
class TEventParams_TakeDamage;
class TEventParams_InitiateDeath;
class TEventParams_Die;
class TEventParams_Touch;
class TEventParams_UnTouch;
class TEventParams_Timer;
class TEventParams_GainParent;
class TEventParams_LoseParent;
class TEventParams_GainChild;
class TEventParams_LoseChild;
class TPhysicsChunk;
class TEventParams_ChunkBump;
class TEventOutput_ChunkBump;
class TEventParams_PostPhysics;
class TEventParams_PlayingAssociatedSound;
class TEventParams_PhysicsPush;
class TGInterpolateParams;
class TSequenceUsageTracker;
class TPathNodeConnection;
enum TTargetAttackType {};
#include "EGlobalTextureProperties.h"
namespace ChunkSystem
{
	class TPhysicsBody;
	class TEventParams_ChunkBump;
	class TEventOutput_ChunkBump;
}
class TRotationVelocity;
class TRotVelocity : public TControllerInterface<unsigned int, TRotationVelocity>
{
public:
	TRotVelocity() { SetTrait(0); }
	~TRotVelocity() { SetTrait(-1); }
	void SetTrait(unsigned int nTrait);
	void Prop_Serialize(TScriptDef* pScriptDef);
};
class TOverlapData // one of this object's bounds overlapping another object's (IObject::m_dTouching)
{
public:
	int myBoundIndex, otherBoundIndex, objectId;
};
class IObject;
class TEventParams_GainParent { public: IObject* m_pObject; };
class TEventParams_LoseParent { public: IObject* m_pObject; };
class TEventParams_GainChild { public: IObject* m_pObject; };
class TEventParams_LoseChild { public: IObject* m_pObject; };

class TDListFields
{
public:
	IObject* pNext;
	IObject* pPrev;
	bool inList;
	bool listBack;
	unsigned char pad[2]; // DWARF: pad at +0xa, TDListFields size 0xc
};


class TBindSectorChild
{
public:
	TArray<IObject*> dChild;
};













































class TObjectTickData
{
public:
	TObjectTickData();
	TVector m_instantaniousVelocity;
	TVector m_averagevelocity;
	TVector m_oldLocation;
};
class TLightEffectInfo;
class TObjectPathData
{
public:
	TObjectPathData() : m_bApply(true), m_bInitialized(false) {}
	TArray<int> m_dConnections;
	bool m_bApply;
	bool m_bInitialized;
};

class IObject : public IInstance
{
public:
	INSTANCE_RTTI(IObject, IInstance)
	IObject();
	enum { UpdateHierarchy = 0x40000 };
	bool Hier_IsChild(IObject* pChild) const { return pChild && m_dChildren.Contains(pChild); }
	void SetAverageVelocity(const TVector& v);
	unsigned char Disabled() const { return m_disabled; }
	bool Ghosted() const { return m_ghosted; }
	IObject* Hier_GetParent() const { return m_pParent; }
	TMatrix4 m_matrix;
	TVector m_velocity;
	TVector m_prvCenter;
	TRGBA m_ambient;
	TObjectPathData* m_pPathData;
	IObject* m_pParent;
	TIC_Physics* m_pPhysics;
	TArray<IObject*> m_dChildren;
	IObject* m_pObjectPrev;
	IObject* m_pObjectNext;
	IObject* m_tieToSector;
	ISectorInfo* m_pTieToSector_Secondary;
	IStreamSegment* m_tieToSegment;
	TBindSectorChild* m_bindSector;
	TObjectTickData* m_pObjectTickData;
	TObjectLightingState* pLightingState;
	TCinematics* m_pCinematics;
	IObject* m_pTriggerWhenDead;
	IEnabler* m_pEnabler;
	IRenderDisabler* m_renderDisabler;
	const char* m_pClassSpawnedBy;
	IObject* m_pPassthroughTrigger;
	IObject* m_pPreviousTrigger;
	TRenderGameData* m_pRenderData;
	TOwnership m_ownership;
	TCollisionInterface* m_pExportTimeCollisionInterface;
	TMeshWorld* m_pExportTimeMeshWorld;
	unsigned char unkEC[4]; // m_pExportTimeSaveList
	TString strUnit;
	TString m_strTargetCinematicSequence;
	TString m_DialogueTag;
	TString m_SpeakerTag;
	TArray<IObject*> m_dPassthroughTrigger;
	TArray<TOverlapData> m_dTouching; // +0x10c
	TArray<int> m_dLinkedFadingObjects; unsigned char unk124[12]; // m_dParentSurface
	TArray<TLightEffectInfo> m_dLightEffects;
	TDListFields m_lPrioritized_Tick;
	TDListFields m_lPrioritized_FixedTick;
	TDListFields m_lInSector;
	float m_fadeOpacity;
	float m_scaleGravity;
	float m_sortData;
	unsigned int m_triggerFlags;
	int m_objectSpawnedBy;
	short m_renderInSector;
	short m_defaultRenderGroupPriority;
	unsigned char spawnCategory;
	unsigned char managerSortOrder;
	unsigned char m_timerGroup;
	unsigned char m_defaultRenderSortGroup;
	unsigned char m_renderClassify;
	int m_lastFrameRendered;
	int m_assignedToSegment;
	unsigned char unk188[8]; // m_staticLightMask
	unsigned char m_ambientLightClass;
	TSleepMode m_sleepData;
	bool m_defaultRenderAsBackdrop;
	signed char m_nInputID;
	bool m_useTouchLists;
	bool m_reportInitializeFailureAsWarning;
	bool m_sectorLocked;
	bool m_bCanSleep;
	bool bObjectsLinked;
	bool m_bCollideWithObjects;
	bool m_bTransformCinematics;
	bool m_bOverrideTransformCinematics;
	bool m_bCinematicTriggerRelative;
	bool m_enableGravity;
	bool m_beingMovedByParent;
	bool m_bDelayedInit;
	bool m_canDeleteIfStatic;
	bool m_fTickDuringStreamedCinematic;
	bool m_fTeleportedDuringCinematic;
	bool m_isSoundPlaying;
	bool m_beingMoved;
	bool m_isDeathInitiated;
	bool m_renderEnabled;
	bool m_useTickVelocities;
	bool m_dontSegment;
	bool m_fuckingSpawned;
	TGHealth m_health;
	float m_objectScale;
	unsigned int managerFlags_Registered;
	CINESTATE m_nCineState;
	bool m_registeredWithObjectManager;
	unsigned char m_disabled;
	bool m_ghosted;
	bool m_fPlayingCinematic;
	bool m_waitingForDeletion;
	bool m_tickDisabled;
	bool m_renderingMirrored;
	bool m_autoCheckpointSave;
	static bool GlobalSendTrigger(IObject* pObject, bool unTrigger, IObject* pFrom, bool bCinematicsTrigger, const TString* pCinematicName, bool bRelative);
	static void Object_QueryList(TArray<IObject*>& aObjectList, TScriptDef* pDef, bool includeChildren);
	void SetWaitingForDeletion();
	void SetDisabled(unsigned char state);
	void UpdateObjectLinks();
	void SetManagerFlags(unsigned int newManagerFlags);
	static void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	void Sleep_Set(bool state);
	void Sleep_Allow(bool status);
	bool EnablerEnabled() const;
	void TickOrFixedTick(unsigned int managerFlag, const TGTickParams& params);
	TMatrix4& Mtx_GetAbsolute() const;
	TMatrix4& Mtx_GetOriginalWorld() const;
	void SetVelocity(const TVector& incoming);
	void Hier_SetParent(IObject* pParent);
	static TScriptDef* GetClassScriptDef();
	void SetPlayingCinematic(bool status);
	void UpdateTickDisabled()
	{
		m_tickDisabled = m_ghosted || m_disabled || (m_fPlayingCinematic && !m_fTickDuringStreamedCinematic) || m_waitingForDeletion;
	}
	bool SendTrigger(IObject* pObject, bool unTrigger = false);
	virtual void Serialize(TArchive& aArchive);
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	void CheckDelayedInit();
	virtual ~IObject();
	virtual bool Init();
	virtual void SerializeClass(TArchive& aArchive);
	virtual void SerializeHierarchy(TArchive& aArchive);
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash, unsigned int nUpdateTypes);
	virtual bool IsInstanceRef(IInstance* pInstance, unsigned int nUpdateTypes);
	virtual void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew, unsigned int nUpdateTypes);
	virtual void AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray, unsigned int nUpdateTypes);
	virtual void Set_FadeOpacity(float opacity, TArray<IObject*>* pdLinkedObjects);
	virtual float QueryRenderAlpha(bool applyNearFade);
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void CinematicsTrigger(const TString& strSequence, bool bRelative);
	virtual void Ghost();
	virtual void UnGhost();
	void SetModifiesPaths(bool bModifies, bool bUpdateNetwork);
	float CinematicsAlpha();
	void AllocateTickData() { if (!m_pObjectTickData) m_pObjectTickData = new TObjectTickData; }
	void SetInstantanousVelocity(const TVector& v) { AllocateTickData(); m_pObjectTickData->m_instantaniousVelocity = v; }









	const TVector& GetVelocity() const { return m_velocity; }



















	virtual void Event_Sleep() { }
	virtual void Event_Wake() { }


















	virtual void ReceiveMessage(TTriggerMessage*) { }
	virtual void QueryMessages(TArray<TString>&) { }
	virtual void InstantKill(IObject* pKilledBy);
	virtual bool Sleep_AttemptToSleep();
	virtual bool Cine_IsEventTypeSupported(int nType);
	virtual void Cine_Tick(float fElapsed);
	virtual bool Cine_IsPlaying();
	virtual bool Cine_IsOnSpline();
	virtual CINESTATE Cine_Play(CINESTATE nNewState, bool bRelative);
	virtual bool Cine_SetTime(float fTime);
	virtual float Cine_GetLastEventTime();
	virtual bool Cine_IsFinished();
	virtual const char* Cine_GetScriptName();
	virtual void Tick(const TGTickParams& params);
	virtual void FixedTick(const TGTickParams&);
	float Cine_GetTime();
	TMatrix4 Mtx_GetKeyframeHierarchyRelative(float fTime, TCinematic* pCinematic) const;
	CINESTATE Cine_GetState() { return m_nCineState; }
	bool Cine_Select(int nIndex);
	float Cine_GetTimeScale();
	bool Cine_SetTimeScale(float fScale);

	// Hier_GetChildren -- Appends the hierarchy children to dList (SHH iobject.h:502).
	int Hier_GetChildren(TArray<IObject*>& dList) { dList.Add(m_dChildren); return dList.Length(); }
	bool Cine_Select(const TString& desc);
	TMatrix4 Mtx_GetKeyframeWorld(float fTime) const;

















	virtual void PreRender(const TGPreRenderParams&) { }
	virtual void MirroredRender(const TMatrix4& reflectMtx, const TGRenderParams& params);
	virtual void Render(const TGRenderParams&) { }

	virtual void PostRender(const TGRenderParams&) { }
	virtual void RenderAsSectorManager(int, bool, bool, float) { }
	virtual float Render_ComputeAlphaFadeDistance(const TMatrix4& cameraMatrix);







	virtual bool Mesh_Get(TGMMeshSpec*&, TGMMesh*&) { return false; }
	virtual TGMMesh* Mesh();




	virtual int GetLight(TArray<unsigned int>&) { return 0; }
	virtual bool Lighting_UseStatic(TLightingUseStatic&) { return false; }

	virtual bool UpdateCamera(TMatrix4&) { return false; }












	virtual bool SlayEd_CanBeStreamed() { return false; }

	virtual const char* GetName() const { return GetScriptName() + 1; }
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject*, const TGTargeterTransform& aTransform) const;


	virtual void GetTargetInfo(TTargetAttackInfo&, TTargetAttackType, const TMatrix4&) const { }











	virtual ICharacter* GetAttackOwningCharacter() const { return 0; }

	virtual TObjectLightingState* GetLightingState() { return pLightingState; }





	virtual unsigned int ObjGroup_Get() const { return 1; }

	virtual bool QueryReactionClassify(TArray<TString>&) const { return false; }
	virtual bool QueryAttackerClassify(TArray<TString>&) const { return false; }


	virtual void AttackerModifyDamage(IObject*, float&) { }









	virtual void Rsp_Response(const TEventParams_Bump&, TEventOutput_Bump&) { }
	virtual bool Reaction_IsBreakable() const { return false; }
	virtual TTextureMaterialType GetTextureMaterialType(int);

	static TTextureMaterialType GetTextureMaterialType(const TEventParams_Bump& params);
	static TTextureMaterialType GetTextureMaterialType(const TEventParams_Touch& params);





	virtual void Event_HearNoise(TEventParams_HearNoise&) { }
	virtual void Event_TakeDamage(TEventParams_TakeDamage&) { }
	virtual void Event_InitiateDeath(TEventParams_InitiateDeath& params);
	virtual void Event_Die(TEventParams_Die&);

	virtual void Event_ObjectRemoved() { }
	virtual void Event_Touch(const TEventParams_Touch&) { }
	virtual void Event_UnTouch(const TEventParams_UnTouch&) { }
	virtual void Event_Bump(const TEventParams_Bump& params, TEventOutput_Bump& output);
	virtual bool Event_Timer(const TEventParams_Timer&) { return true; }
	virtual bool Event_GainParent(const TEventParams_GainParent& params);
	virtual void Event_LoseParent(const TEventParams_LoseParent&);
	virtual void Event_GainChild(const TEventParams_GainChild&) { }
	virtual void Event_LoseChild(const TEventParams_LoseChild&);
	virtual void Event_ChunkBump(TPhysicsChunk*, const TEventParams_ChunkBump&, TEventOutput_ChunkBump&) { }
	virtual void Event_ChunkBump(ChunkSystem::TPhysicsBody*, const ChunkSystem::TEventParams_ChunkBump&, ChunkSystem::TEventOutput_ChunkBump&) { }
	virtual void Event_ChangeSector(const ISectorInfo*, const ISectorInfo*) { }
	virtual void Event_PostPhysics(TEventParams_PostPhysics&) { }
	virtual void Event_Delete();
	virtual void Event_PlayingAssociatedSound(const TEventParams_PlayingAssociatedSound&) { }
	virtual void Event_CineStart() { }
	virtual void Event_CineEnd() { }
	virtual void Event_PhysicsPush(TEventParams_PhysicsPush&) { }
	virtual void Mtx_SetWorld(const TMatrix4& _input);
	virtual void Mtx_SetRelative(const TMatrix4& relative, bool applyDeltaToChildren);
	virtual TVector GetVelocityCenterPosition() const;
	virtual void Interpolate(const TGInterpolateParams&);
	virtual void Object_Remove();
	virtual void DelayedInit();
	virtual bool InitRequest();
	virtual void InitInLevel();
	virtual bool Render_Init(TRenderGameData* pData);












	TGMAttachment* Attachment_Get(const TIDString& name, bool fCreateIfNotFound);
	TGMAttachment* Attachment_Add(const TIDString& strName, const TMatrix4& worldPosition);
	void Attachment_Release(TGMAttachment* pAttachment);

	TMatrix4& Mtx_GetWorld() const;
	const TVector& Mtx_GetPosition() const { return m_matrix.rl; }
	const TVector& Mtx_GetAxis(unsigned int axis) const;
	static void MatrixNormalize(TMatrix4& matrix);
	TRGBA GetAmbient() const;









































	virtual void Render_Term(TRenderGameData*) { }
	virtual void PreFirstFrame();
	virtual void GatherSequences(TSequenceUsageTracker*);
	virtual void SerializeCheckpoint(TArchive& aArchive);
	virtual bool SerializeSaveGame(TArchive& aArchive);








	virtual void PostSerializeSaveGame() { }












	virtual bool GetThreatInfo(TVector&, TCollisionBound&, ICharacter*) { return false; }


	virtual bool GetDynamicNodes(TVector*, TVector*, unsigned int*) { return false; }
	virtual bool CanAIDoConnection(ICharacter*, const TPathNodeConnection&) { return true; }











	virtual void ApplySoundPosOffset(TVector&) { }


	virtual void CleanupSingleton() { }
	virtual void ModifyPath(TPathNodeConnection& connection);













	virtual bool ModifiesPaths() { return false; }
	virtual bool ModifiesPath(const unsigned char&, const TVector&, const TVector&) { return false; }

	virtual bool InitModifyNetworkOn() { return true; }
	virtual void ApplyPathModify();









};

#endif
