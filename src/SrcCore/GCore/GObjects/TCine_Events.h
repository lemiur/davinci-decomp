#ifndef TCINE_EVENTS_H
#define TCINE_EVENTS_H

#include "TCine_EventsDef.h"
#include "StdMathVector.h"

class IEnabler;
class TCineEventPool {};

// Event-specific virtual overrides are not yet reconstructed.































class TCine_EventRoot : public TCine_Event
{
public:
	PROPERTY_RTTI(TCine_EventRoot, TCine_Event)
};













class TCine_Interp : public TCine_EventRoot
{
public:
	PROPERTY_RTTI(TCine_Interp, TCine_EventRoot)
	float m_fTimeInterp;
	bool m_bHoldToNextEvent;
};




















class TCine_Phase : public TCine_EventRoot
{
public:
	PROPERTY_RTTI(TCine_Phase, TCine_EventRoot)
};








class TCine_Instant : public TCine_EventRoot
{
public:
	PROPERTY_RTTI(TCine_Instant, TCine_EventRoot)
};









class TCine_Position : public TCine_Interp, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_Position, TCine_Interp)
	TVector m_vPosition;
	float m_fContinuity;
	unsigned int m_nUpdateMode;
};


























class TCine_Orientation : public TCine_Interp
{
public:
	PROPERTY_RTTI(TCine_Orientation, TCine_Interp)
};














class TCine_Rotation : public TCine_Orientation, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_Rotation, TCine_Orientation)
	TVector m_vRotation;
	unsigned int m_nUpdateMode;
};
























class TCine_LocalRotation : public TCine_Orientation, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_LocalRotation, TCine_Orientation)
	TVector m_vRotation;
};

























class TCine_LookAt : public TCine_Orientation, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_LookAt, TCine_Orientation)
	IObject* m_pLookAtObject;
	bool m_bObjectPointerContainsID;
};




























class TCine_Scale : public TCine_Interp, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_Scale, TCine_Interp)
	TVector m_vScale;
};


























class TCine_Trigger : public TCine_Instant, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_Trigger, TCine_Instant)
	TArray<IObject*> m_dTriggerObjects;
	bool m_bObjectArrayContainsIDs;
	bool m_bUntrigger;
	bool m_bDontTriggerWhenSkipping;
	bool m_bUntriggerAtEndOfCutscene;
};



























class TCine_SequenceTrigger : public TCine_Instant, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_SequenceTrigger, TCine_Instant)
	TString m_strSequenceName;
	IObject* m_pTriggerObject;
	bool m_bObjectPointerContainsID;
	bool m_bRelative;
};



























class TCine_AnimationTrigger : public TCine_Phase, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_AnimationTrigger, TCine_Phase)
	TString m_strAnimationName;
	float m_fTweenSecs;
	int m_nSkipFrames;
	float m_fScriptSpeedScale;
	bool m_bDisableAutomaticPlaybackSpeedAdjustment;
	// m_aAnimationArray element type not yet reconstructed.
};

























































































































class TCine_FOV : public TCine_Interp, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_FOV, TCine_Interp)
	float m_fFOV;
};


























class TCine_TimeScale : public TCine_Interp, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_TimeScale, TCine_Interp)
	float m_fTimeScale;
};


























class TCine_Alpha : public TCine_Interp, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_Alpha, TCine_Interp)
	float m_fAlpha;
};


























class TCine_Fade : public TCine_Interp, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_Fade, TCine_Interp)
	TRGBA m_rgbaColor;
};


























class TCine_CharInterpReset : public TCine_Instant, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_CharInterpReset, TCine_Instant)
};


















class TCine_Dialog : public TCine_Instant, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_Dialog, TCine_Instant)
	TString m_strType;
	TString m_strSpeakerTag;
	TString m_strListenerTag;
	TString m_strLineTag;
	bool m_bFreezeCinematic;
	bool m_bUseDialogueEngineCamera;
	int m_nPlayingThread;
};











































class TCine_Ghost : public TCine_Instant, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_Ghost, TCine_Instant)
	bool m_bUnghost;
};























class TCine_SequenceSwitch : public TCine_Instant, public TCineEventPool
{
public:
	PROPERTY_RTTI(TCine_SequenceSwitch, TCine_Instant)
	TString m_strSequence;
	float m_fProbability;
	bool m_bResetSplineTime;
	IEnabler* m_pEnabler;
	bool m_bObjectPointerContainsID;
	// m_aSequenceArray element type not yet reconstructed.
};








#endif
