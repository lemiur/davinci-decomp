#ifndef ILIGHT_H
#define ILIGHT_H

#include "IEntity.h"
#include "InstanceManager.h"
#include "GameAPIScene.h"
#include "LightTypesDef.h"
#include "TLensEffectTraitController.h"
enum FadeTriggerState { State_Inactive, State_FadingOut, State_FadedOut, State_FadingIn };





































class ILight : public IEntity
{
public:
	PROPERTY_RTTI(ILight, IEntity) virtual bool IsEditorType() const { return true; }
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ILight();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams&);
	virtual int GetLight(TArray<unsigned int>& dLight);
	virtual bool QualifiedForDynamicLighting();
	virtual void SetIntensity(float intensity);
	virtual void SetColor(const TRGB& color);
	TLightDef def;
	TLightHandle m_handle;
	bool bUpdateInTheEditor;
	int m_colormodHandle;
	bool m_bToggleGlowOnTrigger;
	bool m_bNormalTriggerOperation;
	bool m_bFade;
	float m_FadeDuration;
	float m_FadeTimer;
	FadeTriggerState m_State;
	bool m_dirty;
	TMatrix4 m_oldMatrix;
	TLensEffectTraitController m_aGlowController;
	ILight();


















	virtual float IntensityScale() { return 1.0f; }
};










class ILightStatic : public ILight
{
public:
	PROPERTY_RTTI(ILightStatic, ILight) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ILightStatic();
	ILightStatic();
};
































class ISunlight : public ILight
{
public:
	PROPERTY_RTTI(ISunlight, ILight) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ISunlight();
	ISunlight();
};

#endif
