#ifndef ITRIGGERINTERACT_H
#define ITRIGGERINTERACT_H
#include "ITriggerActivate.h"
















class ITriggerInteract : public ITriggerActivate
{
public:
	ENTITY_RTTI(ITriggerInteract, ITriggerActivate)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ITriggerInteract();
	virtual bool Init();
	virtual void UnTrigger();
	virtual void Render(const TGRenderParams& params);
	virtual void Event_Delete();
	virtual bool SerializeSaveGame(TArchive& aArchive);
	virtual void Start(ICharacter* pCharacter);
	virtual bool CanApplyTo(ICharacter* pCharacter);
	virtual void SlideCharacter(float elapsed);
	virtual TMatrix4 GetDesiredCharacterMatrix(ICharacter* pCharacter, float fElapsed);
	virtual bool InitAnimation() { return true; }
	virtual const char* GetAnimationName() { return 0; }
	virtual TMatrix4 GetMeshMatrix();

	virtual float GetPingPongSwitchTime() { return 0.0f; }
	virtual void StartAnimation();
	TVector m_vMeshOffset; // +0x400
	bool m_bPingpongMode; // +0x410
	bool m_bStartAtPong; // +0x411
	int m_pingpongState; // +0x414
	bool m_bHasCollision; // +0x418
	IObject* m_pCollisionContainer; // +0x41c
	float m_SlideTime; // +0x420
	float m_fSlideTimer; // +0x424
	float m_fSlideDelayTimer; // +0x428
	TMatrix4 m_targetCharacterMat; // +0x430
	ITriggerInteract();
};

#endif
