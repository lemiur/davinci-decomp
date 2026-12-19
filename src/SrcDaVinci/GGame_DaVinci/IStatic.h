#ifndef ISTATIC_H
#define ISTATIC_H
#include "IMesh.h"

// The debug info places IStatic in IStaticPC.cpp; this header is created here
// because every user of the class reaches it from the DaVinci units.
class IStatic : public IMesh
{
public:
	TMeshBoundInfo::TBox m_generatedBound; // +0x370 DWARF: recorded as unqualified TBox
	float m_fLightIntensity; // +0x3b0
	unsigned char m_isVisible; // +0x3b4
	unsigned char m_bAllowMeshOccluding; // +0x3b5
	unsigned char m_applyStaticLighting; // +0x3b6
	unsigned char m_applyStaticLightingInitialized; // +0x3b7
	unsigned char m_LightByLocalLightsOnly; // +0x3b8
	int m_staticLightingHandle; // +0x3bc
	float m_alphaCutoff; // +0x3c0
	TRGB m_boostAmbient; // +0x3c4
	float m_fFadeOutStart; // +0x3d0
	float m_fFadeOutEnd; // +0x3d4
	float m_fDistanceFade; // +0x3d8
	unsigned char m_bFadeMode; // +0x3dc
	unsigned char m_autoGenerateBound; // +0x3dd
	float m_fUScrollingSpeed; // +0x3e0
	float m_fVScrollingSpeed; // +0x3e4
	unsigned char m_bManagementAllowed; // +0x3e8
	unsigned int m_targetedByTeamFlags; // +0x3ec
	virtual bool SlayEd_CanBeManaged();
	virtual bool SlayEd_CanBeManaged(TString& name);
	virtual void UnGhost();
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	PROPERTY_RTTI(IStatic, IMesh)
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void LightState_Init();
	virtual void Event_Die(TEventParams_Die& params);
	IStatic();
	virtual ~IStatic();
};

#endif // ISTATIC_H
