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
