#ifndef ILIGHTEFFECTSMANAGER_H
#define ILIGHTEFFECTSMANAGER_H

#include "ILensFlare.h"
#include "StdIDString.h"
#include "stdGlobalProjectorLight.h"

class ILightEffectsManager;
class TGMAttachment;

enum { INVALID_LIGHT_EFFECT_ID = 999999 };

// No separate fan header is recorded. The effect template embeds the fan and flare.
class TLightFanProjector
{
public:
	TString m_strSpotLightTexture;
	float m_fFOV;
	float m_fNearClip;
	float m_fFarClip;
	bool m_bEffectShadows;
};

class TLightFan
{
public:
	void* m_hndTexture;
	int m_nVerts;
	TString m_strTexture;
	TRGB m_rgbColor;
	float m_fAlpha;
	float m_fStartWidth;
	float m_fEndWidth;
	float m_fLength;
	int m_nWidthSegments;
	int m_nLengthSegments;
	bool m_bEnableProjector;
	bool m_bEnableCollisionChecks;
	TVector m_collsionPoint;
	TLightFanProjector m_aProjector;
	float m_fLengthWidth;
	float m_fLastLength;

	TLightFan();
	void Render(const TGRenderParams& params, const TMatrix4& tmWorld, const TRGB& color);
	void Prop_Serialize(TScriptDef* pDef);
};

class TLightFanFlare
{
public:
	TLightFan m_aFan;
	TLensFlare m_aLensflare;
	bool m_bEnableFan;
	bool m_bEnableFlare;
	bool m_bTurnedOn;
	void Init();
	void Prop_Serialize(TScriptDef* pDef);
	TLightFanFlare();
};

class TLightEffectTemplate
{
public:
	TString m_strTemplateName;
	TLightFanFlare m_aLightEffect;
	float m_fBoundingSphere;
	void Prop_Serialize(TScriptDef* pDef);
	TLightEffectTemplate();
};

class TLightEffectInstance
{
public:
	unsigned int m_instanceID;
	ILightEffectsManager* m_pLightManager;
	IObject* m_pObject;
	TString m_templateName;
	TLightEffectTemplate* m_pTemplate;
	TIDString m_attachmentName;
	TGMAttachment* m_pAttachment;
	TIDString m_boneName;
	short m_boneIndex;
	bool m_bUseOffset;
	TMatrix4 m_matOffset;
	bool m_bEnabled;
	bool m_bGhosted;
	unsigned int m_state;
	TProjectorLight* m_pProjectorLight;
	TRGB m_color;
	TRGB m_currentColor;
	float m_timer;
	float m_time;
	float m_minAlpha;
	float m_maxAlpha;
	float m_cycleTimer;
	float m_halfCycleTime;
	bool ChangeTemplate(const TString& TemplateName);
	bool Init();
	void Prop_Serialize(TScriptDef* pDef);
	TLightEffectInstance();
	void Ghost()
	{
		m_bGhosted = true;
		if (m_pProjectorLight)
			m_pProjectorLight->m_bIsActive = false;
	}
	void UnGhost() { m_bGhosted = false; }
};

class TLightEffectInfo
{
public:
	TString m_templateName;
	TIDString m_attachmentName;
	TIDString m_boneName;
	ILightEffectsManager* m_pLightManager;
	unsigned int m_instanceID;
	IObject* m_pObject;

	TLightEffectInfo();
	void Prop_Serialize(TScriptDef* pDef);
	void Ghost();
	void UnGhost();
	bool Init();
	void Event_Delete();
};
















class ILightEffectsManager : public IEntity
{
public:
	PROPERTY_RTTI(ILightEffectsManager, IEntity) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Prop_Serialize();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Ghost();
	virtual void UnGhost();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams& params);
	virtual void InitInLevel();
	virtual bool Render_Init(TRenderGameData* pData);
	virtual void FadeOut(const float& time);
	virtual bool AddInstanceToAttachment(IObject* pObject, const TIDString& AttachmentName, const TString& TemplateName, unsigned int& instanceID);
	virtual bool AddInstanceToBone(IObject* pObject, const TIDString& BoneName, const TString& TemplateName, unsigned int& instanceID);
	virtual bool AddInstance(IObject* pObject, const TString& TemplateName, unsigned int& instanceID);
	virtual void DeleteInstance(const unsigned int& instanceID);
	virtual TLightEffectInstance* GetInstance(const unsigned int& instanceID);
	virtual TLightEffectTemplate* GetTemplate(const char* pszTemplateName);
	int m_nRenderTemplateIndex;
	unsigned int m_nextInstanceID;
	TArray<TLightEffectTemplate> m_dLightEffectTemplates;
	TArray<TLightEffectInstance> m_dLightEffectInstances;
	ILightEffectsManager();
};

#endif
