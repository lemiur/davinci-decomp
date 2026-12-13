#ifndef IFADETRIGGER_H
#define IFADETRIGGER_H
#include "ITrigger.h"
#include "ILight.h"
class IFadeTrigger : public ITrigger
{
public:
	ENTITY_RTTI(IFadeTrigger, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	enum FadeTriggerState { State_Inactive, State_FadingOut, State_FadedOut, State_FadingIn } m_State; // +0x250: its own enum, not ILight's (the debug info records State_Inactive at 0)
	float m_Timer; // +0x254
	float m_FadeDuration; // +0x258
	TArray<IObject*> m_FadeObjectList; // +0x25c
	bool m_Triggered; // +0x268
	IFadeTrigger();
};










class IShowMaterialTrigger : public ITrigger
{
public:
	ENTITY_RTTI(IShowMaterialTrigger, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Trigger();
	virtual void UnTrigger();
	IObject* m_objectPtr; // +0x250
	TString m_matName; // +0x254
	IShowMaterialTrigger();
};

#endif
