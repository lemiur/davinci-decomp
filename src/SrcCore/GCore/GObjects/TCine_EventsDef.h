#ifndef TCINE_EVENTSDEF_H
#define TCINE_EVENTSDEF_H

#include "TProperty.h"
#include "StdString.h"
#include "StdColor.h"

class IObject;
class IInstance;
class TIDLinkHash;






































































































class TCine_Event : public TRTTI
{
public:
	PROPERTY_RTTI(TCine_Event, TRTTI)
	float m_fTime;
	int m_nID;

	static void Init();
	static void Deinit();
	static void ReleaseEventMap();
	TCine_Event() : m_fTime(0.0f), m_nID(0) {}
	static TCine_Event* NewEvent(int nEventType);
	static TCine_Event* FindEvent(int nID); static void AddEvent(TCine_Event* pEvent); static void RemoveEvent(TCine_Event* pEvent);
	static void AdjustTick(float& fTime, bool bMul); static bool IsValidTime(TCine_Event* pEvent);
	void SetID(int nID); void NewID();
	TCine_Event(const TCine_Event& aEvent) : m_fTime(aEvent.m_fTime), m_nID(0) {}
	virtual TCine_Event* Duplicate();
	virtual bool IsEventDataEqual(TCine_Event*);
	virtual int GetEventType();
	virtual TRGB GetColor();
	virtual TString GetDescription();
	virtual TString GetValue();
	virtual void Serialize(TArchive& aArchive);
	virtual void UpdateIDLinks(TIDLinkHash&);
	virtual bool IsInstanceRef(IInstance*);
	virtual void UpdateInstanceRef(IInstance*, IInstance*);
	virtual void AccumulateInstanceRef(TArray<IInstance*>&);
	virtual bool IsInterpolatedEvent();
	virtual bool IsPhaseEvent();
	virtual bool IsInstantEvent();
	virtual bool IsJoggable();
	virtual bool DoEvent(IObject*, float, float);
	virtual float GetBeginTime() const;
	virtual float GetEndTime() const;
};

#endif
