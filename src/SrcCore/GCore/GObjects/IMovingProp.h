#ifndef IMOVINGPROP_H
#define IMOVINGPROP_H

#include "IMesh.h"
#include "TMoverSounds.h"
#include "TKeyframe.h"
#include "ObjectLightingState.h"














// IMovingProp -- a mesh prop moved by its cinematic. Triggers start and stop it; it
// can take its lighting from local lights only, light itself as a mover, or use
// static lighting baked for its mesh.
class IMovingProp : public IMesh
{
public:

	ENTITY_RTTI(IMovingProp, IMesh)

	IMovingProp();
	virtual ~IMovingProp();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	virtual bool Lighting_UseStatic(TLightingUseStatic& aLightingUseStatic);
	virtual void Event_CineStart();
	virtual void Event_CineEnd();
	virtual void Mtx_SetWorld(const TMatrix4& input);
	virtual void LightState_Init();





	// Lets the editor's keyframe tools reach the prop's keyframes.

	virtual void UpdateKeyframeList(TKeyframeList& aKeyframeList) { aKeyframeList.Add(&m_aMovingPropKeyframe); }













	virtual bool SlayEd_CanBeStreamed() { return m_tieToSegment != 0 || m_tieToSector != 0; }

	bool m_bInitiallyMoving; // +0x370
	bool m_neverSleep; // +0x371
	bool m_applyStaticLightingInitialized; // +0x372
	bool m_applyStaticLighting; // +0x373
	bool m_LightByLocalLightsOnly; // +0x374
	bool m_UseMoverLighting; // +0x375
	int m_lightingHandle; // +0x378
	float m_storeScale; // +0x37c: the cube root of the world matrix's scale
	TMatrix4 m_StartingMatrix; // +0x380
	TMoverSounds m_aMoverSounds; // +0x3c0
	TKeyframe m_aMovingPropKeyframe; // +0x500
};

#endif // IMOVINGPROP_H









