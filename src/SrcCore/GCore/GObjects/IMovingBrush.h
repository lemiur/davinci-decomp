#ifndef IMOVINGBRUSH_H
#define IMOVINGBRUSH_H

#include "IBrushPersistent.h"
#include "TKeyframe.h"


// IMovingBrush -- a brush driven by its cinematic. Triggers start, stop, loop or
// reverse it (DoAction), and its hierarchy children keep their place on it while
// it moves.

class IMovingBrush : public IBrushPersistent
{
public:
	ENTITY_RTTI(IMovingBrush, IBrushPersistent)

	// A hierarchy child's world matrix relative to the brush, captured when the child
	// was attached (or at Init), so Tick can carry the child along.
	struct ChildRelativeData
	{
		ChildRelativeData(const TMatrix4& parRelMtx, IObject* pChild) : m_parRelMtx(parRelMtx), m_pChild(pChild) {}
		TMatrix4 m_parRelMtx; // +0x0
		IObject* m_pChild; // +0x40
	};

	IMovingBrush();
	virtual ~IMovingBrush();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void ReceiveMessage(TTriggerMessage*);
	virtual CINESTATE Cine_Play(CINESTATE nNewState, bool bRelative);
	virtual void Tick(const TGTickParams& params);
	virtual void Event_GainChild(const TEventParams_GainChild& params);
	virtual void Event_LoseChild(const TEventParams_LoseChild& params);
	virtual void Event_CineEnd();
	virtual bool SerializeSaveGame(TArchive& archive);












	virtual bool SlayEd_CanBeStreamed() { return m_tieToSegment != 0 || m_tieToSector != 0; }





	// Lets the editor's keyframe tools reach the brush's keyframes.
	virtual void UpdateKeyframeList(TKeyframeList& aKeyframeList) { aKeyframeList.Add(&m_aKeyframe); }

	void DoAction(unsigned int nAction);
	void ComputeChildData();

	TArray<ChildRelativeData*> m_dChildData; // +0x560
	bool m_bInitialized; // +0x56c
	bool m_updateChildPositions; // +0x56d
	bool m_bInitiallyMoving; // +0x56e
	bool m_bInitiallyLooping; // +0x56f
	bool m_bLoopsBackAndForth; // +0x570
	bool m_bSplineOverridesToggleDirection; // +0x571
	unsigned int m_nTriggerAction; // +0x574: DoAction flags
	unsigned int m_nUnTriggerAction; // +0x578: DoAction flags
	bool m_bFirstMove; // +0x57c
	bool m_bLooping; // +0x57d
	bool m_bInternalCinePlayCall; // +0x57e
	TKeyframe m_aKeyframe; // +0x580
};

#endif // IMOVINGBRUSH_H
