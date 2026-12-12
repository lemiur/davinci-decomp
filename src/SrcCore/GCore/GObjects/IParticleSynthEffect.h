#ifndef IPARTICLESYNTHEFFECT_H
#define IPARTICLESYNTHEFFECT_H

#include "TProperty.h"
#include "StdIDString.h"
#include "StdString.h"

class TScriptDef;

enum { FX_TRAIT_KEY, FX_TRAIT_FILE };














class TFXDataTrait : public TRTTI
{
public:
	PROPERTY_RTTI(TFXDataTrait, TRTTI)
	virtual void Prop_Serialize(TScriptDef* pScriptDef) = 0;
};



class TFXKeyTrait : public TFXDataTrait, public TControllerItemInterface<TFXKeyTrait>
{
public:
	PROPERTY_RTTI(TFXKeyTrait, TFXDataTrait)
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	TIDString m_data;
};




class TFXFileTrait : public TFXDataTrait, public TControllerItemInterface<TFXFileTrait>
{
public:
	PROPERTY_RTTI(TFXFileTrait, TFXDataTrait)
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	TString m_data;
};

class TFXDataController : public TControllerInterface<unsigned int, TFXDataTrait>
{
public:
	TFXDataController();
	~TFXDataController();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void SetTrait(unsigned int trait);
};


#include "IFXGroup.h"
#include "IFXHandleManager.h"














class IParticleSynthEffect : public IFXGroup
{
public:
	PROPERTY_RTTI(IParticleSynthEffect, IFXGroup) virtual bool IsEditorType() const { return true; }
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IParticleSynthEffect();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Render(const TGRenderParams& params);
	virtual void PostRender(const TGRenderParams&);
	virtual void Mtx_SetWorld(const TMatrix4& input);
	virtual void InitInLevel();
	bool m_ghostWhenInactive;
	bool m_glowEffect;
	IObject* m_pChildOf;
	TVector m_localParentOffset;
	TIDString m_parentAttachmentName;
	TFXDataController m_fxDataController;
	unsigned char unk3A0[0xe0]; // m_audio, TAudioObject needs NewAudio.h
	bool m_triggered;
	TFXHandle* m_pFX;
	TGMAttachment* m_pAttachment;
	bool m_updateDraw;
	bool m_selected;
	bool m_loaded;
	bool m_triggerOnlyEffect;
	bool m_hasLocalParentOffset;
	float m_effectActiveCheckDelay;
	IParticleSynthEffect();
};

#endif
