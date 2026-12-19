#ifndef TCINEMATIC_H
#define TCINEMATIC_H

#include "TCine_Events.h"
#include "StdList.h"
#include "StdMathSpline.h"
#include <float.h>

class IObject;
class IInstance;
class TIDLinkHash;
class TCine_Interp;
class TCine_Position;
class TMatrix4x4;
// The time span one Elapse call covers.
class TElapseZone
{
public:
	float m_fBeginTime;
	float m_fEndTime;
};

// What a list's Elapse plays: the event data, the zone and whether the time was jogged.
class TCineElapse
{
public:
	TCineEventData* m_pEventData;
	TElapseZone m_aElapseZone;
	bool m_bJog;
};

// A track of one kind of event, kept in time order.
class TCineList : public TDList<TCine_Event*>
{
public:
	typedef TDList<TCine_Event*> TBase;
	typedef TBase::iterator TEventIterator;






	TCineList() { m_iLastAccess = end(); }
	virtual ~TCineList();
	virtual void InitInLevel();
	virtual void RemoveAllEvents();
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash);
	virtual bool IsInstanceRef(IInstance* pInstance);
	virtual void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew);
	virtual void AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray);
	virtual void SerializeEvent(TCine_Event* pEvent);
	virtual void AddEvent(TCine_Event* pEvent);
	virtual void ApplyEvent(TCine_Event* pEvent);
	virtual void RemoveEvent(TCine_Event* pEvent, bool bDelete);
	virtual void EnableLooping(bool bEnable) {}

	virtual int GetEventCount() { return Length(); }

	float GetFirstEventTime() const;
	float GetLastEventTime() const;

	virtual float GetNextEventTime(float fTime);
	virtual float GetPrevEventTime(float fTime);
	virtual float GetEventTimeFromIndex(unsigned int index);

	virtual bool UpdateEventList(TArray<TCine_Event*>& aEventList, float fTime);

	virtual bool Elapse(TCineElapse& aCineElapse) { return false; }
	virtual void PausedTick() {}

	virtual bool IsValidType(int nType) { return false; }
	virtual const char* GetName() { return ""; }

	virtual TEventIterator FindEvent(TCine_Event* pEvent);
	virtual TEventIterator GetFirstEvent(float fTime);
	virtual TEventIterator GetLastEvent(float fTime);
	virtual TEventIterator GetFirstEventOfType(float fTime, int nType);
	virtual TEventIterator GetLastEventOfType(float fTime, int nType);

	TEventIterator m_iLastAccess;
};

// Events that happen at one time (triggers, dialog, sequences).
class TCineInstantEventList : public TCineList
{
public:





	virtual bool Elapse(TCineElapse& aCineElapse);
	virtual bool IsValidType(int nType) { return nType >= 20000 && nType < 20010; }
	virtual const char* GetName() { return "Events"; }
};

class TCinePhaseEventList : public TCineInstantEventList
{
public:


	virtual bool IsValidType(int nType) { return nType >= 10000 && nType < 10003; }
};

// Events whose values are interpolated between keys.
class TCineInterpolatedEventList : public TCineList
{
public:
	struct TEventInterp
	{
		TCine_Interp* m_pInterpPrev;
		TCine_Interp* m_pInterpNext;
		float m_fPercentage;
	};

	virtual void AddEvent(TCine_Event* pEvent);


	virtual bool IsValidType(int nType) { return nType >= 1000 && nType < 1011; }

protected:
	virtual bool GetInterpolation(float fTime, TEventInterp& aEventInterp);
};

class TCinePositionList : public TCineInterpolatedEventList
{
public:





	TCinePositionList() : m_canSkip(false), m_bSplineResetEnabled(true) { m_aSpline.Loop(true); }
	virtual void InitInLevel();
	virtual void AddEvent(TCine_Event* pEvent);
	virtual void ApplyEvent(TCine_Event* pEvent);
	virtual void RemoveEvent(TCine_Event* pEvent, bool bDelete);
	virtual void Transform(TMatrix4x4& tm);
	bool CanSkip() const { return m_canSkip; }
	static bool IsValidPositionType(int nType) { return nType == 1001; }

	virtual bool IsValidType(int nType) { return IsValidPositionType(nType); }
	virtual const char* GetName() { return "Position"; }

	TVector GetVelocity(float Time);
	TVector GetAcceleration(float Time);
	float GetArcLength(float Time);
	virtual TVector GetPosition(float fTime);
	virtual float GetDistance(float fPrevTime, float fNextTime, int nSteps);
	virtual void GetSurroundingEvents(float fTime, TCine_Position*& pPrev, TCine_Position*& pNext);
	float GetTimeFromClosestPosition(const TVector& pos);
	float GetTimeFromClosestPosition(const TVector& pos, float SearchPasses);
	virtual void EnableLooping(bool bEnable);
	void EnableSplineReset(bool bEnable) { m_bSplineResetEnabled = bEnable; }
	void ResetSpline();
	const TKBPosSpline& GetSpline() const;

protected:
	virtual void InsertKeyframe(TCine_Position* pPosition, float fTime);

	TKBPosSpline m_aSpline;
	bool m_canSkip;
	bool m_bSplineResetEnabled;
};

class TCineOrientationList : public TCineInterpolatedEventList
{
public:
	TCineOrientationList() {}








	virtual bool IsValidType(int nType) { return nType == 1002 || nType == 1005; }
	virtual const char* GetName() { return "Rotation"; }
	virtual TVector GetRotation(float fTime);
};

class TCineLocalRotationList : public TCineInterpolatedEventList
{
public:
	TCineLocalRotationList() {}




	virtual bool IsValidType(int nType) { return nType == 1009; }
	virtual const char* GetName() { return "Local Rotation"; }
	virtual TVector GetRotation(float fTime);
};

class TCineScaleList : public TCineInterpolatedEventList
{
public:
	TCineScaleList() {}




	virtual bool IsValidType(int nType) { return nType == 1008; }
	virtual const char* GetName() { return "Scale"; }
	virtual TVector GetScale(float fTime);
};

class TCineFOVList : public TCineInterpolatedEventList
{
public:
	TCineFOVList() {}
	virtual bool Elapse(TCineElapse& aCineElapse);





	virtual bool IsValidType(int nType) { return nType == 1003; }
	virtual const char* GetName() { return "FOV"; }
	virtual float GetFOV(float fTime);
};

class TCineTimeScaleList : public TCineInterpolatedEventList
{
public:
	TCineTimeScaleList() {}
	virtual bool Elapse(TCineElapse& aCineElapse);





	virtual bool IsValidType(int nType) { return nType == 1006; }
	virtual const char* GetName() { return "TimeScale"; }
	virtual float GetTimeScale(float fTime);
};

class TCineAlphaList : public TCineInterpolatedEventList
{
public:
	TCineAlphaList() {}




	virtual bool IsValidType(int nType) { return nType == 1007; }
	virtual const char* GetName() { return "Alpha"; }
	virtual float GetAlpha(float fTime);
};

class TCineFadeList : public TCineInterpolatedEventList
{
public:
	TCineFadeList() {}
	virtual bool Elapse(TCineElapse& aCineElapse);
	virtual void PausedTick();





	virtual bool IsValidType(int nType) { return nType == 1004; }
	virtual const char* GetName() { return "Fade"; }
	virtual TRGBA GetFade(float fTime);
};

class TCineAnimationTriggerList : public TCinePhaseEventList
{
public:
	TCineAnimationTriggerList() {}
	virtual bool Elapse(TCineElapse& aCineElapse);





	virtual bool IsValidType(int nType) { return nType == 10001; }
	virtual const char* GetName() { return "AnimationTrigger"; }
};

// A cinematic: its event lists, the clock it plays against and the pivot its keys are relative to.
class TCinematic
{
public:
	enum EEventOrder
	{
		eventPrev = 0,
		eventCurrent = 1,
		eventNext = 2
	};

	// The events at one time; ++ steps to the next event time.
	class iterator : public TArray<TCine_Event*>
	{
	public:
		TCinematic* pCinematic;
		float fTime;

		iterator();
		iterator(TCinematic* _pCinematic, float _fTime) : pCinematic(_pCinematic), fTime(_fTime) { UpdateEventList(); }
		iterator(const TCinematic::iterator& iIterator) : TArray<TCine_Event*>(iIterator), pCinematic(iIterator.pCinematic), fTime(iIterator.fTime) {}




		TCinematic::iterator operator++() { fTime = pCinematic->GetNextEventTime(fTime); UpdateEventList(); return *this; }

		void UpdateEventList() { if (!pCinematic->UpdateEventList(*this, fTime)) fTime = FLT_MAX; }

		int operator==(TCinematic::iterator aIterator) const { return fTime == aIterator.fTime && pCinematic == aIterator.pCinematic; }

		int operator!=(TCinematic::iterator aIterator) const { return fTime != aIterator.fTime || pCinematic != aIterator.pCinematic; }
	};

	TCinematic();
	TCinematic(const TCinematic& aCinematic);
	~TCinematic() {}

	virtual void InitInLevel();
	virtual TCinematic& operator=(const TCinematic& aCinematic);
	virtual void Copy(const TCinematic& aCinematic);
	virtual void Serialize(TArchive& aArchive);
	virtual void UpdateIDLinks(TIDLinkHash& aIDLinkHash);
	virtual bool IsInstanceRef(IInstance* pInstance);
	virtual void UpdateInstanceRef(IInstance* pInstanceOld, IInstance* pInstanceNew);
	virtual void AccumulateInstanceRef(TArray<IInstance*>& aInstanceArray);

	void SetInvertRotations(bool bInvert) { m_bInvertRotations = bInvert; } // SHH tcinematic.h:328

	virtual void SetName(const char* pszName) { m_strName = pszName; }
	virtual const char* GetName() { return *m_strName; }

	IObject* GetOwner() { return m_pCineEventData->m_pObject; }

	virtual int GetEventCount();
	virtual int GetSingleEventCount();
	virtual int GetEventLevel(TCine_Event* pEvent);
	virtual TCine_Event* GetSimilarEvent(TCine_Event* pEvent, TCinematic::EEventOrder eOrder);

	void CacheFirstLastEventTimes();
	float GetFirstEventTime() const { return m_firstEventTime; }
	float GetLastEventTime() const { return m_lastEventTime; }
	virtual float FindFirstEventTime() const;
	virtual float FindLastEventTime() const;
	virtual float GetNextEventTime(float fTime);
	virtual float GetPrevEventTime(float fTime);
	virtual bool UpdateEventList(TArray<TCine_Event*>& aEventList, float fTime);

	virtual bool AddEvent(TCine_Event* pEvent);
	virtual bool AddEvent(TCine_Event* pEvent, bool bMinTick, bool bUpdateLargest);
	virtual void ApplyEvent(TCine_Event* pEvent);
	virtual void RemoveEvent(TCine_Event* pEvent);
	virtual void ApplyPosition(TCine_Position& aCinePosition);
	virtual void EnableLooping(bool bEnable);
	bool IsLooping() const { return m_bLoop; }
	void SetLooping(bool loop) { m_bLoop = loop; }

	virtual bool IsTransformationApplicable();
	virtual CINE_UPDATEMODE GetTranslationUpdateMode();
	virtual CINE_UPDATEMODE GetOrientationUpdateMode();
	bool IsPlaying(float fTime) { return fTime >= GetFirstEventTime() && fTime <= GetLastEventTime(); }
	virtual bool IsInterruptable(TCinematic* pCinematic, float& fTime);
	virtual bool Elapse(float fTime);
protected:
	bool Elapse(float fTime, bool bJog);
public:
	virtual void PausedTick();
	virtual bool SetTime(float fTime);











	virtual float GetTime() { return m_pCineEventData->m_fTime; }
	bool TriggerEvents(float TimeStart, float TimeEnd);
	virtual float GetEventBeginTime(TCine_Event* pEvent);
	virtual float GetEventEndTime(TCine_Event* pEvent);



	virtual TVector GetPivot() { return m_vPivot; }
	virtual void SetPivot(const TVector& vPivot);
	virtual void Transform(TMatrix4x4& tm, bool bTransformPivot);
	virtual TMatrix4 Mtx_GetLocal(float fTime);
	virtual TMatrix4 Mtx_GetKeyframeRelative(float fTime);
	virtual TVector GetAnimationPivot(float fTime);
	bool IsLocalIdentity() const { return m_isLocalIdentity; }

	float GetArcLength(float Time);
	TVector GetVelocity(float Time);
	TVector GetAcceleration(float Time);
	virtual TVector GetPosition(float fTime);
	virtual TVector GetRotation(float fTime);
	virtual TVector GetLocalRotation(float fTime);
	virtual TVector GetScale(float fTime);
	virtual float GetFOV(float fTime);
	virtual float GetTimeScale(float fTime);
	virtual TRGBA GetFade(float fTime);
	virtual float GetAlpha(float fTime);

	float GetTimeFromClosestPosition(const TVector& pos);
	float GetTimeFromClosestPosition(const TVector& pos, float SearchPasses);
	void UpdateLargestSingleEventCount();

	TCinePositionList& GetPositionList() { return m_aCinePositionList; }
	TCineOrientationList& GetOrientationList() { return m_aCineOrientationList; }
	TCineLocalRotationList& GetLocalRotationList() { return m_aCineLocalRotationList; }
	TCineScaleList& GetScaleList() { return m_aCineScaleList; }
	TCineInstantEventList& GetInstantEventList() { return m_aCineEventList; }







	virtual TCinematic::iterator begin() { return iterator(this, GetFirstEventTime()); }
	virtual TCinematic::iterator end() { return iterator(this, FLT_MAX); }
	virtual TCinematic::iterator findnext(float fTime) { return iterator(this, GetNextEventTime(fTime)); }
	virtual void OnPropChanged();
	TCineEventData* GetEventData() { return m_pCineEventData; }

protected:
	TMatrix4 GetParentMatrix(float fTime);
	int GetElapseZones(float fPrevTime, float fNextTime, TElapseZone* aElapseZoneList);
	float GetElapseTime(float fTime) { if (m_bLoop && (fTime < GetFirstEventTime() || fTime > GetLastEventTime())) fTime = MathWrapRangeFloat(fTime, GetFirstEventTime(), GetLastEventTime()); TCine_Event::AdjustTick(fTime, false); return fTime; }

	TArray<TCineList*> m_aCineListList;
	TCineEventData* m_pCineEventData;
	int m_nSingleEventCount;
	bool m_bInvertRotations;
	bool m_bLoop;
	TString m_strName;
	TVector m_vPivot;
	TCineInstantEventList m_aCineEventList;
	TCinePositionList m_aCinePositionList;
	TCineOrientationList m_aCineOrientationList;
	TCineLocalRotationList m_aCineLocalRotationList;
	TCineScaleList m_aCineScaleList;
	TCineFOVList m_aCineFOVList;
	TCineTimeScaleList m_aCineTimeScaleList;
	TCineFadeList m_aCineFadeList;
	TCineAlphaList m_aCineAlphaList;
	TCineAnimationTriggerList m_aCineAnimationTriggerList;
	bool IsStatic(TCineList* pList);
private:
	bool m_isLocalIdentity;
	bool m_noScalePresent;
	float m_firstEventTime;
	float m_lastEventTime;
	friend class TCinematics;
};

TArchive& operator<<(TArchive& aArchive, TCinematic*& pCinematic);

// Rebuilds the spline from the position events, one key per event at whole-number times.
inline void TCinePositionList::ResetSpline()
{
	if (m_bSplineResetEnabled)
	{
		m_aSpline.RemoveAll();

		float fTime = 0.0f;

		for (iterator i = Begin(); i != End(); ++i, fTime += 1.0f)
		{
			InsertKeyframe(static_cast<TCine_Position*>(*i), fTime);
		}
	}
}

#endif
