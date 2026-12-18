#include "IBehaviorEnabler.h"
#include "InstanceManager.h"









IMPLEMENT_INSTANCE(IBehaviorEnabler, "ITriggerBound")

IBehaviorEnabler::IBehaviorEnabler()
{
	managerFlags |= 0x40;
	m_behaviorFlags = 0;
}
bool IBehaviorEnabler::Init()
{
	m_behaviorOptions[0] = !(m_behaviorFlags & 0x1);
	m_behaviorOptions[1] = !(m_behaviorFlags & 0x2);
	m_behaviorOptions[2] = !(m_behaviorFlags & 0x4);
	m_behaviorOptions[3] = !(m_behaviorFlags & 0x8);
	m_behaviorOptions[4] = !(m_behaviorFlags & 0x10);
	m_behaviorOptions[5] = !(m_behaviorFlags & 0x20);
	m_behaviorOptions[6] = !(m_behaviorFlags & 0x40);
	return ITriggerBound::Init();
}

// UNWRITTEN: void IBehaviorEnabler::Prop_Serialize()
// {











// }






// UNWRITTEN: void IBehaviorEnabler::Event_Touch(const TEventParams_Touch& params)
// {






// }

// UNWRITTEN: void IBehaviorEnabler::Event_UnTouch(const TEventParams_UnTouch& params)
// {






// }
