#ifndef IBLOOMMANAGER_H
#define IBLOOMMANAGER_H

#include "IEntity.h"
#include "InstanceManager.h"
#include "StdColor.h"

class IBloomManager;

class TBloomProperties
{
public:
	bool m_applyLuminosityCutoff;
	bool m_applyFullScreenBlooming;
	bool m_applyHighScaleBlooming;
	TRGB m_color;
	float m_luminosityCutoff;
	void Prop_Serialize(TScriptDef* pDef);

	TBloomProperties()
		: m_applyLuminosityCutoff(false), m_applyFullScreenBlooming(false),
		  m_applyHighScaleBlooming(false), m_color(0.0f, 0.0f, 0.0f), m_luminosityCutoff(0.0f) {}
};















class IBloomEnabler : public IEntity
{
public:
	PROPERTY_RTTI(IBloomEnabler, IEntity) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Trigger();
	virtual void Prop_Serialize();
	virtual void UnTrigger();
	bool m_enabled;
	float m_tweenInTime;
	float m_tweenOutTime;
	float m_lifetime;
	TBloomProperties m_props;
	void SetEnabled(bool enabled);
	IBloomEnabler();
};




class IBloomManager : public IEntity
{
public:
	PROPERTY_RTTI(IBloomManager, IEntity) virtual bool IsEditorType() const { return false; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IBloomManager();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void InitInLevel();

	struct TBloomState
	{
		bool m_noBloom;
		bool m_applyFullScreenBlooming;
		unsigned char m_bloomingScale;
		bool m_applyCutoff;
		TRGB m_color;
		float m_luminosityCutoff;
		float m_lifetime;
		float m_tweenTime;
	};

	bool m_bDisableTick;
	float m_stateTimeLength;
	float m_stateTimeElapsed;
	TBloomState m_prevState;
	TBloomState m_currentState;
	TBloomState m_nextState;
	unsigned char unk240[8]; // m_stateList needs TSList<TBloomState> in StdList.h
	ISectorInfo* m_pCurrentSector;
	void GetInterpolatedState(TBloomState& dst, const TBloomState& from, const TBloomState& to, float t);
	void StateTrans(const TBloomState& toState, float tweenTime);
	void PopBloomState(float tweenTime);
	void PushBloomState(float red, float green, float blue, bool applyFullScreenBlooming, bool applyCutoff, bool, float luminosityCutoff, float tweenTime, float lifetime, unsigned char bloomScale, bool noBloom);
	void CheckCameraSector();
	IBloomManager();
	static IInstance* GetSingleton();
};

#endif
