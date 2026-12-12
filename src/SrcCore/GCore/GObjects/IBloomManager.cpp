// IBloomManager.cpp -- level bloom controls.

#include "IBloomManager.h"

#define FX_IMPLEMENT_SCRIPT(Type, Parent) \
	TScriptDefTemplate<Type> __s_##Type##ScriptDef(#Type, #Parent); \
	TScriptDef* Type::GetScriptDef() { return &__s_##Type##ScriptDef; } \
	unsigned int Type::GetScriptSize() { return sizeof(Type); } \
	const char* Type::GetScriptName() const { return #Type; }












// UNWRITTEN: void TBloomProperties::Prop_Serialize(TScriptDef* pDef)
// {





// }




FX_IMPLEMENT_SCRIPT(IBloomEnabler, IEntity)
IBloomEnabler::IBloomEnabler() // NONMATCHING: needs out-of-line constructor in IEntity.h
	: m_enabled(false), m_tweenInTime(0.0f), m_tweenOutTime(0.0f), m_lifetime(0.0f)
{


}



// UNWRITTEN: void IBloomEnabler::Prop_Serialize()
// {





// }




void IBloomEnabler::Trigger()
{



	if (m_enabled)
		SetEnabled(false);
	else
		SetEnabled(true);

}



void IBloomEnabler::UnTrigger()
{
	SetEnabled(false);
}



void IBloomEnabler::SetEnabled(bool enabled) // NONMATCHING: GetSingleton remains out of line
{
	if (enabled != m_enabled)
	{

		m_enabled = enabled;

		if (m_enabled)
		{
			static_cast<IBloomManager*>(IBloomManager::GetSingleton())->PushBloomState(m_props.m_color.r, m_props.m_color.g, m_props.m_color.b, m_props.m_applyFullScreenBlooming, m_props.m_applyHighScaleBlooming, m_props.m_applyLuminosityCutoff, m_props.m_luminosityCutoff, m_tweenInTime, m_lifetime, 0, false);
		}
		else
		{
			static_cast<IBloomManager*>(IBloomManager::GetSingleton())->PopBloomState(m_tweenOutTime);
		}
	}
}




IMPLEMENT_SINGLETON(IBloomManager, IEntity)
// UNWRITTEN: IBloomManager::IBloomManager()
// {






// }




bool IBloomManager::Init()
{
	return IEntity::Init();
}





// UNWRITTEN: void IBloomManager::InitInLevel()
// {
//   TBloomProperties& props;






// }



// UNWRITTEN: void IBloomManager::Tick(const TGTickParams& params)
// {















































// }



// UNWRITTEN: void IBloomManager::CheckCameraSector()
// {
//   IObject* pCamera;
//   ISectorInfo* pSector;
//   TBloomProperties& props;












// }



// UNWRITTEN: void IBloomManager::PushBloomState(float red, float green, float blue, bool applyFullScreenBlooming, bool applyCutoff, bool, float luminosityCutoff, float tweenTime, float lifetime, unsigned char bloomScale, bool noBloom)
// {
//   TBloomState newState;







// }



// UNWRITTEN: void IBloomManager::PopBloomState(float tweenTime)
// {







// }
















void IBloomManager::StateTrans(const TBloomState& toState, float tweenTime)
{
	m_nextState = toState;
	m_stateTimeLength = tweenTime;
	m_stateTimeElapsed = 0.0f;

	if (tweenTime <= 0.0f)
	{
		m_prevState = m_currentState = toState;
	}
}


// UNWRITTEN: /* static */ void IBloomManager::GetInterpolatedState(IBloomManager::TBloomState& dst, const IBloomManager::TBloomState& from, const IBloomManager::TBloomState& to, float t)
// {





// }
