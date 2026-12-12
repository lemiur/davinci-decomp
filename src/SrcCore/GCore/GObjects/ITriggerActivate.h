#ifndef ITRIGGERACTIVATE_H
#define ITRIGGERACTIVATE_H
#include "ITrigger.h"
#include "GotoPt.h"
#include "GMMeshSpec.h"
class TGMAnimMesh;
class IPickup;














class ITriggerActivate : public ITriggerBound
{
public:
	ENTITY_RTTI(ITriggerActivate, ITriggerBound)
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ITriggerActivate();
	virtual bool Init();
	virtual void Trigger();
	virtual void Ghost();
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	virtual bool Mesh_Get(TGMMeshSpec*& spec, TGMMesh*& mesh);
	virtual void GetAsTarget(TGTargetProspect& aProspect, const IObject* pTriggerer, const TGTargeterTransform& aTransform) const;
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_Delete();
	virtual void Mtx_SetWorld(const TMatrix4& input);
	virtual void GatherSequences(TSequenceUsageTracker* pSequences);
	virtual const char* GetIconName();
	virtual void Start(ICharacter* pCharacter);
	virtual bool CanApplyTo(ICharacter* pCharacter);
	virtual void Completed();
	virtual TScrSequence* GetSequence(ICharacter* pCharacter);
	virtual TString GetSequenceName();
	virtual void RestoreItem(IPickup* pPickup);
	virtual TString GetDefaultSequenceName() { return ""; }
	virtual void SetMeshToTriggerMat(const TMatrix4& input);
	virtual void Execute(ICharacter* pCharacter);
	virtual IPickup* ItemToEquip(ICharacter* pCharacter);
	virtual bool SatisfyInventoryRequirements(ICharacter* pCharacter);
	virtual void SlideCharacter(float deltaTime);
	virtual bool SerializeSaveGame(TArchive& aArchive);
	float m_requiredRange; // +0x290
	TArray<TTypeInfoPrim> m_requiredItemList; // +0x294
	TTypeInfoPrim m_tiRequiredHeldItem; // +0x2a0
	TGMMeshSpec m_meshSpec; // +0x2a4
	TVector m_offset; // +0x310
	TGMAnimMesh* m_pMesh; // +0x320
	TMatrix4 m_meshToTriggerMat; // +0x330
	bool m_bAlwaysActivate; // +0x370
	TSequenceController controller; // +0x374
	TSequenceController controllerDeactivate; // +0x384
	bool m_bUseDirection; // +0x394
	TArray<IPickup*> m_dSpecificObjects; // +0x398
	bool m_bAutomatic; // +0x3a4
	bool m_bTriggeredFromScript; // +0x3a5
	TTypeInfoPrim m_tiSwapHeldItemFor; // +0x3a8
	float m_moveSpeed; // +0x3ac
	float m_turnSpeed; // +0x3b0
	bool m_bEquipItem; // +0x3b4
	bool m_bPutHeldItemAway; // +0x3b5
	bool m_bCheckRequiredItemIsReady; // +0x3b6
	bool m_LockInput; // +0x3b7
	float m_delayTime; // +0x3b8
	float m_waitTime; // +0x3bc
	bool m_bGhostAfterTrigger; // +0x3c0
	float m_lastDistance; // +0x3c4
	bool m_bActivated; // +0x3c8
	int m_restoreItemID; // +0x3cc
	bool m_bRestoreOriginalItem; // +0x3d0
	bool m_bUseUpItem; // +0x3d1
	IPickup* m_pLastUsedItem; // +0x3d4
	ICharacter* m_pSlideCharacter; // +0x3d8
	ICharacter* m_pLastUseCharacter; // +0x3dc
	float m_preventTime; // +0x3e0
	TString m_strTypeSuccess; // +0x3e4
	TString m_strLineTagSuccess; // +0x3e8
	TString m_strTypeFailure; // +0x3ec
	TString m_strLineTagFailure; // +0x3f0
	bool m_bImediateSequenceTrans; // +0x3f4
	IPickup* RequireTakeOut(ICharacter* pCharacter);
	bool FadeHeldItem(ICharacter* pCharacter);
	ITriggerActivate();
};

#endif
