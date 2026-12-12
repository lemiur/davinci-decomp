#ifndef IDYNAMICPROJECTOR_H
#define IDYNAMICPROJECTOR_H

#include "IEntity.h"
#include "InstanceManager.h"
#include "LightTypesDef.h"

#define PROJECTOR_SCRIPT(Type, Parent) \
	PROPERTY_RTTI(Type, Parent) \
	virtual bool IsEditorType() const { return true; } \
	virtual void Prop_Serialize(); \
	virtual TScriptDef* GetScriptDef(); \
	virtual unsigned int GetScriptSize(); \
	virtual const char* GetScriptName() const;

#include "stdGlobalProjectorLight.h"
class TInstRenderData;

class TLightProjector
{
public:
	unsigned int m_nType;
	float m_fNearDistance;
	float m_fFarDistance;
	float m_fWidth;
	float m_fAspectRatio;
	TRGB m_rgbColor;
	TString m_strCustomTexture;
	bool m_bUseCustomTexture;
	bool m_bIsStatic;
	bool m_bIsBoundSector;
	float m_fTextureAlpha;
	TArray<IObject*> m_dExclusionObjects;
	TArray<TBrushSurfacePtrs> m_dExclusionSurfs;
	void* m_hndTexture;

	TLightProjector()
		: m_nType(1), m_fNearDistance(1.0f), m_fFarDistance(256.0f),
		  m_fWidth(100.0f), m_fAspectRatio(1.0f), m_bUseCustomTexture(true),
		  m_bIsStatic(false), m_bIsBoundSector(false), m_fTextureAlpha(0.5f),
		  m_hndTexture(0) {}
};
class IDynamicProjector : public IEntity
{
public:
	PROJECTOR_SCRIPT(IDynamicProjector, IEntity)
	virtual ~IDynamicProjector();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Ghost();
	virtual void UnGhost();
	virtual void Tick(const TGTickParams& params);
	TLightProjector m_aProjProps;
	TString m_textureName;
	TString m_slayEdTextureName;
	float m_fovInDegrees;
	float m_attenuateNear;
	float m_attenuateFar;
	bool m_bAttenuate;
	TVector m_offset;
	bool m_bConsiderShadow;
	TProjectorLight* m_pLight;
	IDynamicProjector();
	static TScriptDef* GetClassScriptDef();












	virtual bool SlayEd_CanBeStreamed() { return true; }

	void SetColor(const TRGB& color)
	{
		m_aProjProps.m_rgbColor = color;
		m_pLight->m_colour = TRGBA(1.0f, color.r, color.g, color.b);
	}
};

















class IDynamicProjectorEffect : public IEntity
{
public:
	PROJECTOR_SCRIPT(IDynamicProjectorEffect, IEntity)
	virtual bool Init();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	IDynamicProjector* m_projector;
	IDynamicProjectorEffect();
};



class IDynamicProjectorEffectChangeColor : public IDynamicProjectorEffect
{
public:
	PROJECTOR_SCRIPT(IDynamicProjectorEffectChangeColor, IDynamicProjectorEffect)
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	TRGB m_startColor;
	TRGB m_endColor;
	float m_time;
	float m_elapsed;
	IObject* m_triggerWhenDone;
	IDynamicProjectorEffectChangeColor();
};


class IDynamicProjectorEffectPulseColor : public IDynamicProjectorEffect
{
public:
	PROJECTOR_SCRIPT(IDynamicProjectorEffectPulseColor, IDynamicProjectorEffect)
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	TRGB m_startColor;
	TRGB m_endColor;
	float m_rate;
	bool m_bInterpolate;
	float m_elapsed;
	IDynamicProjectorEffectPulseColor();
};


class IDynamicProjectorEffectFlicker : public IDynamicProjectorEffect
{
public:
	PROJECTOR_SCRIPT(IDynamicProjectorEffectFlicker, IDynamicProjectorEffect)
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	bool m_on;
	bool m_shift;
	float m_elapsed;
	float m_time;
	float m_shiftDistance;
	int m_flickers;
	float m_flickerAmount;
	float m_onDurationMin;
	float m_onDurationMax;
	float m_offDurationMin;
	float m_offDurationMax;
	TRGB m_originalColor;
	TVector m_offset;
	TVector m_originalPosition;
	IDynamicProjectorEffectFlicker();
	static TScriptDef* GetClassScriptDef();
};

#undef PROJECTOR_SCRIPT

#endif
