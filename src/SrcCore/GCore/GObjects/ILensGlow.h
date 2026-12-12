#ifndef ILENSGLOW_H
#define ILENSGLOW_H

#include "ILensFlare.h"





















class TGlow : public TLens_GlowElement
{
public:
	TGlow() : m_fFadeDistance(0.0f), m_fPullDistance(0.0f), m_bEnabled(true), m_hndTexture(0), m_fFadeDistanceSq(0.0f), m_vPosition(0.0f, 0.0f, 0.0f) {}
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	void UpdateGlow(TParticleSynthBasic* pGlow, const TMatrix4& tmCamera);
	void InitParticle(TParticleSynthBasic* pGlow);
	bool Init();

	TString m_strTexture;
	float m_fFadeDistance;
	float m_fPullDistance;
	bool m_bEnabled;
	void* m_hndTexture;
	float m_fFadeDistanceSq;
	TVector m_vPosition;
};

#endif
