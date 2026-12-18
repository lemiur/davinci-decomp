#include "IFilterOrderCounter.h"
#include "InstanceManager.h"





IMPLEMENT_INSTANCE(IFilterOrderCounter, "ITrigger")

IFilterOrderCounter::IFilterOrderCounter()
{
	m_Counter = 0;
}



void IFilterOrderCounter::Prop_Serialize() { ITrigger::Prop_Serialize(); }








void IFilterOrderCounter::Trigger()
{
	if (m_Counter < dTriggerInstance.Length())
	{
		SendTrigger(dTriggerInstance[m_Counter++], false);
	}
}

void IFilterOrderCounter::UnTrigger()
{
	if (m_Counter > 0)
	{
		SendTrigger(dTriggerInstance[--m_Counter], false);
	}
}
