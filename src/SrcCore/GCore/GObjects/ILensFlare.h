#ifndef ILENSFLARE_H
#define ILENSFLARE_H

#include "IEntity.h"
#include "InstanceManager.h"
#include "StdColor.h"

class TParticleSynthBasic;

// GOTypes.h forward declares the sphere used by Render_Init.
class TRenderDataBoundSphere
{
public:
	TVectorP m_currentCenter;
	float m_currentRadius;
};

enum lensType { ltGlow = 1, ltReflection = 2 };

class TLens_GlowElement
{
public:
	float m_fSize;
	float m_fAspect;
	float m_fAngle;
	int m_nFrame;
	TRGB m_rgbTint;
	float m_fAlpha;


















	TLens_GlowElement()
		: m_fSize(1.0f), m_fAspect(1.0f), m_fAngle(0.0f), m_nFrame(0), m_fAlpha(1.0f)
	{
		m_rgbTint.Set(1.0f, 1.0f, 1.0f);
	}

	virtual lensType GetType() { return ltGlow; }
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
};

class TLens_ReflectElement : public TLens_GlowElement
{
public:
	float m_fPosition;





	TLens_ReflectElement() : m_fPosition(0.5f) {}

	virtual lensType GetType() { return ltReflection; }
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
};




class TLensGlow
{
public:
	TString m_strGlowTxr;
	float m_fPullDistance;
	float m_fFadeDistance;
	TArray<TLens_GlowElement> m_dGlowElements;
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	TLensGlow() : m_fPullDistance(0.0f), m_fFadeDistance(0.0f) {}
};









class TLensReflect
{
public:
	TString m_strReflectionsTxr;
	TArray<TLens_ReflectElement> m_dReflectElements;
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
};









class TLensFlare_RenderOpts
{
public:
	float m_fFadeInTimeInv;
	float m_fFadeOutTimeInv;
	float m_fWashoutAngleInv;
	float m_fDistanceFadeBeginSq;
	float m_fDistanceFadeEndSq;
	float m_fVisibilityTestTime;
	float m_fFadeInTime;
	float m_fFadeOutTime;
	float m_fDistanceFadeBegin;
	float m_fDistanceFadeEnd;
	float m_fViewFadeAngleBegin;
	float m_fViewFadeAngleEnd;
	float m_fEdgeFadeDistance;
	float m_fBoundSphere;
	float m_fWashoutAngle;
	float m_fMaxWashAlpha;
	unsigned int m_flgOptions;
	virtual void Init();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);

	TLensFlare_RenderOpts()
		: m_fVisibilityTestTime(0.3333f), m_fFadeInTime(0.1f), m_fFadeOutTime(0.25f),
		  m_fViewFadeAngleBegin(65.0f), m_fViewFadeAngleEnd(90.0f),
		  m_fEdgeFadeDistance(2.5f), m_fBoundSphere(0.0f), m_fWashoutAngle(30.0f),
		  m_fMaxWashAlpha(0.8f), m_flgOptions(0)
	{
		m_fDistanceFadeEnd = m_fDistanceFadeBegin = 0.0f;
	}
};























class TLensFlare
{
public:
	TString m_strLensFlareName;
	TLensGlow m_aGlow;
	TLensReflect m_aReflect;
	unsigned int m_flgOptions;
	TLensFlare_RenderOpts m_aRenderOptions;
	void* m_hndGlowTxr;
	unsigned short m_usGlowTxrCount;
	unsigned short m_usGlowCount;
	TParticleSynthBasic* m_pGlowList;
	void* m_hndReflectionsTxr;
	unsigned short m_usReflectTxrCount;
	unsigned short m_usReflectCount;
	TParticleSynthBasic* m_pReflectionList;
	float m_fTimeToCheckVisibility;
	unsigned int m_uCollisionTestFlags;
	enum EState { EOn, EOff, EFadeIn, EFadeOut } m_aState;
	unsigned short m_aGlowRenderType;
	float m_fStateTime;
	float m_fFadeValue;
	float m_fAngle;
	float m_fFadeAngleInv;
	bool m_bIsPositionDirty;
	TMatrix4 m_tmMatrix;
	virtual ~TLensFlare();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	void Render(const TGRenderParams& params, const TMatrix4& tmCamera, const TRGBA& washOutColor);
	void Render(const TGRenderParams& params, const TMatrix4& tmCamera);
	void UpdatePosition(const TMatrix4& tmMatrix);
	void UpdateLens(float fTimeElapsed, const TMatrix4& tmCamera);
	bool Apply_ScreenEdgeFade();
	void CalculateTextureFrameCounts();
	bool Init_PoolProperties();
	bool Init();
	void Cleanup();
	TLensFlare(const TLensFlare& aSrc);
	TLensFlare& operator=(const TLensFlare& aSrc);
	TLensFlare();
};




























































class ILensFlare : public IEntity
{
public:
	PROPERTY_RTTI(ILensFlare, IEntity) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ILensFlare();
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Tick(const TGTickParams&);
	virtual void PreRender(const TGPreRenderParams&);
	virtual void Render(const TGRenderParams& params);
	virtual void PostRender(const TGRenderParams&);
	virtual bool Render_Init(TRenderGameData* pData);
	virtual void Render_ModifyBoundSphere(const TVector&, float);
	TString m_strLensFlareName;
	TLensFlare m_aLensFlare;
	TLensFlare* m_pLensFlare;
	TRenderDataBoundSphere m_boundSphere;
	float m_fLength;
	int m_nQuantity;
	bool m_bLockToWorld;
	TRGBA m_washOutColor;
	static bool Init_Pool(TParticleSynthBasic*& pPool, int nCount);
	void Cleanup();
	ILensFlare();
};

#endif
