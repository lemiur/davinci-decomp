#ifndef ITRIGGERINFO_H
#define ITRIGGERINFO_H
#include "ITrigger.h"
#include "StdGlobalLocalizedText.hpp"
class TNewScreenItem;
class TTextScreenItem;
class TLineWrappedTextScreenItem;



class ITriggerInfo : public ITriggerBound
{
public:
	ENTITY_RTTI(ITriggerInfo, ITriggerBound)
	virtual const char* XML_GetInstName() const { return "TLineWrappedTextScreenItem"; }
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams&);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	TArray<localization::TText> m_infoTextList; // +0x290
	TNewScreenItem* m_NextButton; // +0x29c
	TNewScreenItem* m_ExitButton; // +0x2a0
	TTextScreenItem* m_NextButtonText; // +0x2a4
	TTextScreenItem* m_ExitButtonText; // +0x2a8
	TString m_InfoTextIDBase; // +0x2ac
	TTextScreenItem* m_headerText; // +0x2b0
	TLineWrappedTextScreenItem* m_TextItem; // +0x2b4
	IObject* m_triggerWhenComplete; // +0x2b8
	IObject* m_triggerWhenCancelled; // +0x2bc
	float m_headerAlphaFadeAmount; // +0x2c0
	bool m_IsPaused; // +0x2c4
	bool m_fadeDown; // +0x2c5
	float m_fadeTime; // +0x2c8
	bool m_IsActive; // +0x2cc
	int m_InfoCounter; // +0x2d0
	ITriggerInfo();
};

#endif
