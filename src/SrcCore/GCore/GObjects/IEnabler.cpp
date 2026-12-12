#include "IEnabler.h"
#include "InstanceManager.h"






IMPLEMENT_INSTANCE(IEnabler, "IEntity")
IEnabler::IEnabler() : m_triggerObject(0), m_startEnabled(false), m_triggerToggles(false)
{
	managerFlags |= 0x80;
}

bool IEnabler::Init()
{
	m_enabled = m_startEnabled;
	return IEntity::Init();
}

// UNWRITTEN: void IEnabler::Prop_Serialize()
// {




// }

void IEnabler::RegisterListener(IObject* listener)
{


	m_listeners.Add(listener);
}
















void IEnabler::Trigger()
{
	IEntity::Trigger();
	SetEnabled(m_triggerToggles ? !m_enabled : true);
}

void IEnabler::UnTrigger()
{
	IEntity::UnTrigger();
	SetEnabled(false);
}

bool IEnabler::SerializeSaveGame(TArchive& archive)
{
	if (!IObject::SerializeSaveGame(archive))
		return false;

	archive << m_enabled;

	return true;
}

void IEnabler::PostSerializeSaveGame()
{
	m_enabled = !m_enabled;
	Trigger();
}






























// UNWRITTEN: char* IRenderDisabler::GetScriptName() const { }
// UNWRITTEN: IRenderDisabler::IRenderDisabler() {

// }

// UNWRITTEN: void IRenderDisabler::Trigger()
// {


// }

// UNWRITTEN: void IRenderDisabler::UnTrigger()
// {


// }

// UNWRITTEN: void IRenderDisabler::SetEnabled(bool enabled)
// {
//   int i;






// }
