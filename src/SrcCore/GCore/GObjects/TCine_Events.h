#ifndef TCINE_EVENTS_H
#define TCINE_EVENTS_H

#include "TCine_EventsDef.h"
#include "StdMathVector.h"

class IEnabler; class IEntity; class TCinematic;


enum CINE_UPDATEMODE { CINE_UPDATEMODE_FREE, CINE_UPDATEMODE_RELATIVE, CINE_UPDATEMODE_LOCKED, CINE_UPDATEMODE_COUNT };

// Events come from per-type pools of 32 (TCine_Event::NewEvent, Duplicate's copies use new).
template <class T> class TCineEventPool
{
public:
	enum { PoolChunkSize = 32 };
	static T* Alloc()
	{
		if (!m_pCurrentPool || m_numAllocated >= PoolChunkSize)
		{
			m_pCurrentPool = new T[PoolChunkSize];
			m_numAllocated = 0;
		}
		return &m_pCurrentPool[m_numAllocated++];
	}
	static T* m_pCurrentPool;
	static int m_numAllocated;
};
template <class T> T* TCineEventPool<T>::m_pCurrentPool;
template <class T> int TCineEventPool<T>::m_numAllocated;











class TCine_EventRoot : public TCine_Event
{
public:
	PROPERTY_RTTI(TCine_EventRoot, TCine_Event)
};













class TCine_Interp : public TCine_EventRoot
{
public:
	PROPERTY_RTTI(TCine_Interp, TCine_EventRoot)


	TCine_Interp() : m_fTimeInterp(0.0f), m_bHoldToNextEvent(false) {}
	TCine_Interp(const TCine_Interp& aInterp) : TCine_EventRoot(aInterp) { m_fTimeInterp = aInterp.m_fTimeInterp; m_bHoldToNextEvent = aInterp.m_bHoldToNextEvent; }
	static const char* GetModeDesc(CINE_UPDATEMODE nMode) { const char* pszDesc; switch (nMode) { case CINE_UPDATEMODE_FREE: pszDesc = "Free"; break; case CINE_UPDATEMODE_RELATIVE: pszDesc = "Relative"; break; case CINE_UPDATEMODE_LOCKED: pszDesc = "Locked"; break; default: pszDesc = "[Invalid Update Mode]"; break; } return pszDesc; }
	virtual bool IsInterpolatedEvent() { return true; }
	virtual void Serialize(TArchive& aArchive);
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	float m_fTimeInterp;
	bool m_bHoldToNextEvent;
};












class TCine_Phase : public TCine_EventRoot
{
public:
	PROPERTY_RTTI(TCine_Phase, TCine_EventRoot)


	TCine_Phase() {}
	TCine_Phase(const TCine_Phase& aPhase) : TCine_EventRoot(aPhase) {  }

	virtual bool IsPhaseEvent() { return true; }
};


class TCine_Instant : public TCine_EventRoot
{
public:
	PROPERTY_RTTI(TCine_Instant, TCine_EventRoot)


	TCine_Instant() {}
	TCine_Instant(const TCine_Instant& aInstant) : TCine_EventRoot(aInstant) {  }

	virtual bool IsInstantEvent() { return true; }
	virtual TRGB GetColor() { return TRGB(1.0f, 1.0f, 0.0f); }
};


class TCine_Position : public TCine_Interp, public TCineEventPool<TCine_Position>
{
public:
	PROPERTY_RTTI(TCine_Position, TCine_Interp)


	TCine_Position() { m_vPosition.Set(0.0f, 0.0f, 0.0f); m_fContinuity = 0.0f; m_nUpdateMode = CINE_UPDATEMODE_LOCKED; }
	TCine_Position(const TCine_Position& aPosition) : TCine_Interp(aPosition) { m_vPosition = aPosition.m_vPosition; m_fContinuity = aPosition.m_fContinuity; m_nUpdateMode = aPosition.m_nUpdateMode; }

	virtual TCine_Event* Duplicate() { return new TCine_Position(*this); }
	virtual void Serialize(TArchive& aArchive);

	virtual int GetEventType() { return 1001; }
	virtual TRGB GetColor() { return TRGB(1.0f, 0.0f, 0.0f); }

	virtual TString GetDescription() { return TString("Position"); }
	virtual TString GetValue();

	virtual bool IsJoggable() { return true; }
	virtual TVector GetPosition() { return m_vPosition; }
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	TVector m_vPosition;
	float m_fContinuity;
	unsigned int m_nUpdateMode;
};









class TCine_Orientation : public TCine_Interp
{
public:
	PROPERTY_RTTI(TCine_Orientation, TCine_Interp)


	TCine_Orientation() {}

	virtual int GetEventType() { return 0; }
	virtual TRGB GetColor() { return TRGB(0.0f, 0.0f, 1.0f); }

	virtual bool IsJoggable() { return true; }
	virtual TVector GetOrientation() { return TVector(0.0f, 0.0f, 0.0f); }

	virtual TString GetDescription() { return TString(""); }
	virtual TString GetValue() { return TString(""); }
};


class TCine_Rotation : public TCine_Orientation, public TCineEventPool<TCine_Rotation>
{
public:
	PROPERTY_RTTI(TCine_Rotation, TCine_Orientation)


	TCine_Rotation() { m_vRotation.Zero(); m_nUpdateMode = CINE_UPDATEMODE_LOCKED; }
	TCine_Rotation(const TCine_Rotation& aCineRotation) : TCine_Orientation(aCineRotation) { m_vRotation = aCineRotation.m_vRotation; m_nUpdateMode = CINE_UPDATEMODE_LOCKED; }

	virtual TCine_Event* Duplicate() { return new TCine_Rotation(*this); }
	virtual void Serialize(TArchive& aArchive);

	virtual int GetEventType() { return 1002; }

	virtual TString GetDescription() { return TString("Rotation"); }
	virtual TString GetValue();

	virtual TVector GetOrientation() { return m_vRotation; }
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	TVector m_vRotation;
	unsigned int m_nUpdateMode;
};









class TCine_LocalRotation : public TCine_Orientation, public TCineEventPool<TCine_LocalRotation>
{
public:
	PROPERTY_RTTI(TCine_LocalRotation, TCine_Orientation)


	TCine_LocalRotation() { m_vRotation.Zero(); }
	TCine_LocalRotation(const TCine_LocalRotation& aCineRotation) : TCine_Orientation(aCineRotation) { m_vRotation = aCineRotation.m_vRotation; }

	virtual TCine_Event* Duplicate() { return new TCine_LocalRotation(*this); }
	virtual void Serialize(TArchive& aArchive);

	virtual int GetEventType() { return 1009; }
	virtual TRGB GetColor() { return TRGB(0.0f, 0.5f, 0.5f); }

	virtual TString GetDescription() { return TString("Local Rotation"); }
	virtual TString GetValue();

	virtual TVector GetOrientation() { return m_vRotation; }
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	TVector m_vRotation;
};









class TCine_LookAt : public TCine_Orientation, public TCineEventPool<TCine_LookAt>
{
public:
	PROPERTY_RTTI(TCine_LookAt, TCine_Orientation)


	TCine_LookAt() { m_pLookAtObject = 0; }
	TCine_LookAt(const TCine_LookAt& aCineLookAt) : TCine_Orientation(aCineLookAt) { m_pLookAtObject = aCineLookAt.m_pLookAtObject; }

	virtual TCine_Event* Duplicate() { return new TCine_LookAt(*this); }
	virtual void Serialize(TArchive& aArchive);
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash);
	virtual bool IsInstanceRef(IInstance* pInstance);
	virtual void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew);
	virtual void AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray);

	virtual int GetEventType() { return 1005; }

	virtual TString GetDescription() { return TString("LookAt"); }
	virtual TString GetValue();
	virtual TVector GetOrientation();
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	IObject* m_pLookAtObject;
	bool m_bObjectPointerContainsID;




};






class TCine_Scale : public TCine_Interp, public TCineEventPool<TCine_Scale>
{
public:
	PROPERTY_RTTI(TCine_Scale, TCine_Interp)


	TCine_Scale() { m_vScale.Set(1.0f, 1.0f, 1.0f); }
	TCine_Scale(const TCine_Scale& aScale) : TCine_Interp(aScale) { m_vScale = aScale.m_vScale; }

	virtual TCine_Event* Duplicate() { return new TCine_Scale(*this); }
	virtual void Serialize(TArchive& aArchive);

	virtual int GetEventType() { return 1008; }
	virtual TRGB GetColor() { return TRGB(0.5f, 0.0f, 0.5f); }

	virtual TString GetDescription() { return TString("Scale"); }
	virtual TString GetValue();

	virtual bool IsJoggable() { return true; }
	virtual TVector GetScale() { return m_vScale; }
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	TVector m_vScale;
};









class TCine_Trigger : public TCine_Instant, public TCineEventPool<TCine_Trigger>
{
public:
	PROPERTY_RTTI(TCine_Trigger, TCine_Instant)


	TCine_Trigger() { m_bUntrigger = false; m_bDontTriggerWhenSkipping = false; m_bUntriggerAtEndOfCutscene = false; }
	TCine_Trigger(const TCine_Trigger& aCineTrigger) : TCine_Instant(aCineTrigger) { m_dTriggerObjects = aCineTrigger.m_dTriggerObjects; m_bUntrigger = aCineTrigger.m_bUntrigger; m_bDontTriggerWhenSkipping = aCineTrigger.m_bDontTriggerWhenSkipping; m_bUntriggerAtEndOfCutscene = aCineTrigger.m_bUntriggerAtEndOfCutscene; }

	virtual TCine_Event* Duplicate() { return new TCine_Trigger(*this); }
	virtual void Serialize(TArchive& aArchive);
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash);
	virtual bool IsInstanceRef(IInstance* pInstance);
	virtual void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew);
	virtual void AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray);

	virtual int GetEventType() { return 20001; }

	virtual TString GetDescription() { return TString("Trigger"); }
	virtual TString GetValue();
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime);
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	TArray<IObject*> m_dTriggerObjects;
	bool m_bObjectArrayContainsIDs;
	bool m_bUntrigger;
	bool m_bDontTriggerWhenSkipping;
	bool m_bUntriggerAtEndOfCutscene;




};





class TCine_SequenceTrigger : public TCine_Instant, public TCineEventPool<TCine_SequenceTrigger>
{
public:
	PROPERTY_RTTI(TCine_SequenceTrigger, TCine_Instant)


	TCine_SequenceTrigger() { m_pTriggerObject = 0; m_strSequenceName.Set(""); m_bRelative = false; }
	TCine_SequenceTrigger(const TCine_SequenceTrigger& aCineTrigger) : TCine_Instant(aCineTrigger) { m_pTriggerObject = aCineTrigger.m_pTriggerObject; m_strSequenceName = aCineTrigger.m_strSequenceName; } // Original omits m_bRelative.

	virtual TCine_Event* Duplicate() { return new TCine_SequenceTrigger(*this); }
	virtual void Serialize(TArchive& aArchive);
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash);
	virtual bool IsInstanceRef(IInstance* pInstance);
	virtual void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew);
	virtual void AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray);

	virtual int GetEventType() { return 20002; }

	virtual TString GetDescription() { return TString("Sequence Trigger"); }
	virtual TString GetValue();
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime);
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	TString m_strSequenceName;
	IObject* m_pTriggerObject;
	bool m_bObjectPointerContainsID;
	bool m_bRelative;




};





class TCine_AnimationTrigger : public TCine_Phase, public TCineEventPool<TCine_AnimationTrigger>
{
public:
	PROPERTY_RTTI(TCine_AnimationTrigger, TCine_Phase)


	TCine_AnimationTrigger() { m_strAnimationName.Set(""); m_fTweenSecs = 0.0f; m_nSkipFrames = -1; m_fScriptSpeedScale = 1.0f; m_bDisableAutomaticPlaybackSpeedAdjustment = false; }
	TCine_AnimationTrigger(const TCine_AnimationTrigger& aCineTrigger) : TCine_Phase(aCineTrigger) { m_strAnimationName = aCineTrigger.m_strAnimationName; m_fTweenSecs = aCineTrigger.m_fTweenSecs; m_nSkipFrames = aCineTrigger.m_nSkipFrames; m_fScriptSpeedScale = aCineTrigger.m_fScriptSpeedScale; m_bDisableAutomaticPlaybackSpeedAdjustment = aCineTrigger.m_bDisableAutomaticPlaybackSpeedAdjustment; }

	virtual TCine_Event* Duplicate() { return new TCine_AnimationTrigger(*this); }
	virtual void Serialize(TArchive& aArchive);

	virtual int GetEventType() { return 10001; }
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 0.0f); }

	virtual TString GetDescription() { return TString("Animation Trigger"); }
	virtual TString GetValue();
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime);

	virtual bool IsJoggable() { return true; }
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	float GetAnimationTime() const;
	bool UpdatePreview(IEntity* pOwner, float fBeginTime, float fEndTime);


	virtual float GetEndTime() const { return GetAnimationTime() + m_fTime; }
	TString m_strAnimationName;
	float m_fTweenSecs;
	int m_nSkipFrames;
	float m_fScriptSpeedScale;
	bool m_bDisableAutomaticPlaybackSpeedAdjustment;
	TArray<TString> m_aAnimationArray;
};



































































































class TCine_FOV : public TCine_Interp, public TCineEventPool<TCine_FOV>
{
public:
	PROPERTY_RTTI(TCine_FOV, TCine_Interp)



	TCine_FOV(const TCine_FOV& aCineFOV) : TCine_Interp(aCineFOV) { m_fFOV = aCineFOV.m_fFOV; }

	virtual TCine_Event* Duplicate() { return new TCine_FOV(*this); }
	virtual void Serialize(TArchive& aArchive);

	virtual int GetEventType() { return 1003; }
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 1.0f); }

	virtual TString GetDescription() { return TString("FOV"); }
	virtual TString GetValue() { return TString("%0.2f%s", m_fFOV, m_bHoldToNextEvent ? " [Hold]" : ""); }

	virtual bool IsJoggable() { return true; }
	virtual float GetFOV() { return m_fFOV; }
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	TCine_FOV();
	float m_fFOV;
};








class TCine_TimeScale : public TCine_Interp, public TCineEventPool<TCine_TimeScale>
{
public:
	PROPERTY_RTTI(TCine_TimeScale, TCine_Interp)


	TCine_TimeScale() : m_fTimeScale(1.0f) {}
	TCine_TimeScale(const TCine_TimeScale& aCineTimeScale) : TCine_Interp(aCineTimeScale) { m_fTimeScale = aCineTimeScale.m_fTimeScale; }

	virtual TCine_Event* Duplicate() { return new TCine_TimeScale(*this); }
	virtual void Serialize(TArchive& aArchive);

	virtual int GetEventType() { return 1006; }
	virtual TRGB GetColor() { return TRGB(0.0f, 1.0f, 0.5f); }

	virtual TString GetDescription() { return TString("TimeScale"); }
	virtual TString GetValue() { return TString("%0.2f%s", m_fTimeScale, m_bHoldToNextEvent ? " [Hold]" : ""); }

	virtual bool IsJoggable() { return true; }
	virtual float GetTimeScale() { return m_fTimeScale; }
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	float m_fTimeScale;
};









class TCine_Alpha : public TCine_Interp, public TCineEventPool<TCine_Alpha>
{
public:
	PROPERTY_RTTI(TCine_Alpha, TCine_Interp)


	TCine_Alpha() : m_fAlpha(1.0f) {}
	TCine_Alpha(const TCine_Alpha& aCineAlpha) : TCine_Interp(aCineAlpha) { m_fAlpha = aCineAlpha.m_fAlpha; }

	virtual TCine_Event* Duplicate() { return new TCine_Alpha(*this); }
	virtual void Serialize(TArchive& aArchive);

	virtual int GetEventType() { return 1007; }
	virtual TRGB GetColor() { return TRGB(1.0f, 0.0f, 1.0f); }

	virtual TString GetDescription() { return TString("Alpha"); }
	virtual TString GetValue() { return TString("%0.2f%s", m_fAlpha, m_bHoldToNextEvent ? " [Hold]" : ""); }

	virtual bool IsJoggable() { return true; }
	virtual float GetAlpha() { return m_fAlpha; }
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	float m_fAlpha;
};









class TCine_Fade : public TCine_Interp, public TCineEventPool<TCine_Fade>
{
public:
	PROPERTY_RTTI(TCine_Fade, TCine_Interp)


	TCine_Fade() { m_rgbaColor.Set(0.0f, 0.0f, 0.0f, 0.0f); }
	TCine_Fade(const TCine_Fade& aCineFade) : TCine_Interp(aCineFade) { m_rgbaColor = aCineFade.m_rgbaColor; }

	virtual TCine_Event* Duplicate() { return new TCine_Fade(*this); }
	virtual void Serialize(TArchive& aArchive);

	virtual int GetEventType() { return 1004; }
	virtual TRGB GetColor() { return TRGB(0.0f, 0.5f, 0.0f); }

	virtual TString GetDescription() { return TString("Fade"); }
	virtual TString GetValue() { return TString("(%0.2f, %0.2f, %0.2f, %0.2f)%s", m_rgbaColor.r, m_rgbaColor.g, m_rgbaColor.b, m_rgbaColor.a, m_bHoldToNextEvent ? " [Hold]" : ""); }

	virtual bool IsJoggable() { return true; }
	virtual TRGBA GetFade() { return m_rgbaColor; }
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	TRGBA m_rgbaColor;
};









class TCine_CharInterpReset : public TCine_Instant, public TCineEventPool<TCine_CharInterpReset>
{
public:
	PROPERTY_RTTI(TCine_CharInterpReset, TCine_Instant)


	TCine_CharInterpReset() {}
	TCine_CharInterpReset(const TCine_CharInterpReset&);

	virtual int GetEventType() { return 20004; }

	virtual TString GetDescription() { return TString("Char. Interp. Reset"); }
	virtual TString GetValue() { return TString(""); }
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime);

	virtual bool IsEventDataEqual(TCine_Event* pEvent) { return false; }
};






class TCine_Dialog : public TCine_Instant, public TCineEventPool<TCine_Dialog>
{
public:
	PROPERTY_RTTI(TCine_Dialog, TCine_Instant)


	TCine_Dialog() : m_strType("CIN")
	{
		m_bFreezeCinematic = false;
		m_bUseDialogueEngineCamera = true;
		m_nPlayingThread = 0;
	}







	TCine_Dialog(const TCine_Dialog& aCineDialog) : TCine_Instant(aCineDialog), m_strType(aCineDialog.m_strType), m_strSpeakerTag(aCineDialog.m_strSpeakerTag), m_strListenerTag(aCineDialog.m_strListenerTag), m_strLineTag(aCineDialog.m_strLineTag) { m_bFreezeCinematic = aCineDialog.m_bFreezeCinematic; m_bUseDialogueEngineCamera = aCineDialog.m_bUseDialogueEngineCamera; m_nPlayingThread = 0; }





	virtual TCine_Event* Duplicate() { return new TCine_Dialog(*this); }
	virtual void Serialize(TArchive& aArchive);

	virtual int GetEventType() { return 20005; }
	static bool b_dummy_world_load; // reads the camera flags from 0x50100-0x50101 files when set
	virtual TString GetDescription() { return TString("Dialog"); }
	virtual TString GetValue();
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime);
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	TString m_strType;
	TString m_strSpeakerTag;
	TString m_strListenerTag;
	TString m_strLineTag;
	bool m_bFreezeCinematic;
	bool m_bUseDialogueEngineCamera;
	int m_nPlayingThread;
};













class TCine_Ghost : public TCine_Instant, public TCineEventPool<TCine_Ghost>
{
public:
	PROPERTY_RTTI(TCine_Ghost, TCine_Instant)


	TCine_Ghost() : m_bUnghost(false) {}
	TCine_Ghost(const TCine_Ghost& aCineTrigger) : TCine_Instant(aCineTrigger) { m_bUnghost = aCineTrigger.m_bUnghost; }

	virtual TCine_Event* Duplicate() { return new TCine_Ghost(*this); }
	virtual void Serialize(TArchive& aArchive) { TCine_Event::Serialize(aArchive); aArchive << m_bUnghost; }

	virtual int GetEventType() { return 20007; }

	virtual TString GetDescription() { return TString("Ghost"); }
	virtual TString GetValue();
	virtual bool DoEvent(IObject* pObject, float fBeginTime, float fEndTime);
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	bool m_bUnghost;
};









class TCine_SequenceSwitch : public TCine_Instant, public TCineEventPool<TCine_SequenceSwitch>
{
public:
	PROPERTY_RTTI(TCine_SequenceSwitch, TCine_Instant)


	TCine_SequenceSwitch() { m_fProbability = 0.0f; m_pEnabler = 0; m_bResetSplineTime = false; }
	TCine_SequenceSwitch(const TCine_SequenceSwitch& aCineEvent) : TCine_Instant(aCineEvent) { m_fProbability = aCineEvent.m_fProbability; m_pEnabler = aCineEvent.m_pEnabler; m_bResetSplineTime = aCineEvent.m_bResetSplineTime; } // Original omits m_strSequence.

	virtual TCine_Event* Duplicate() { return new TCine_SequenceSwitch(*this); }
	virtual void Serialize(TArchive& aArchive);
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash);

	virtual int GetEventType() { return 20008; }

	virtual TString GetDescription() { return TString("Sequence Switch"); }
	virtual TString GetValue();
	virtual bool DoEvent(IObject* pOwner, float fBeginTime, float fEndTime);
	virtual bool IsEventDataEqual(TCine_Event* pEvent);
	TString m_strSequence;
	float m_fProbability;
	bool m_bResetSplineTime;
	IEnabler* m_pEnabler;
	bool m_bObjectPointerContainsID;
	TArray<TString> m_aSequenceArray;
};

#endif
