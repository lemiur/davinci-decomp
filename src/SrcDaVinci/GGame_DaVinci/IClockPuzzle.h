#ifndef ICLOCKPUZZLE_H
#define ICLOCKPUZZLE_H

#include "IEntity.h"
#include "Types_Instance.h"
#include "INewGuiManager.h"
class IPuzzleHint;

class IClockPuzzle : public IEntity
{
public:
	GUI_SCRIPT_RTTI(IClockPuzzle, IEntity, true)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	IClockPuzzle();
	TSound m_soundMinute;
	TSound m_soundHour;
	IObject* m_curHand;
	float m_rotationSpeed;
	TMatrix4 m_twelveMtx;
	float m_hour;
	float m_minute;
	IObject* m_camera;
	IObject* m_hourHand;
	IObject* m_minuteHand;
	IObject* m_solveTrigger;
	IPuzzleHint* m_pPuzzleHint;
	int m_solutionHours;
	int m_solutionMinutes;
	bool m_mouseDrag;
	float m_minuteHandLength;
	float m_hourHandLength;
};

#endif // ICLOCKPUZZLE_H
