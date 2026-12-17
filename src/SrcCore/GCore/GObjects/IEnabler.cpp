#include "IEnabler.h"
#include "InstanceManager.h"

#include "GO.h"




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






























IMPLEMENT_INSTANCE(IRenderDisabler, "IEntity")
IRenderDisabler::IRenderDisabler() : m_enabled(false)
{
}

void IRenderDisabler::Trigger()
{
	IEntity::Trigger();
	SetEnabled(true);
}

void IRenderDisabler::UnTrigger()
{
	IEntity::UnTrigger();
	SetEnabled(false);
}

void IRenderDisabler::SetEnabled(bool enabled)
{
	if (m_enabled == enabled)
		return;
	m_enabled = enabled;
	for (int i = 0; i < m_objects.Length(); ++i)
		if (m_objects[i]->managerFlags & 0x100001)
			m_objects[i]->m_renderEnabled = TGO::RenderEnabled(m_objects[i]);

}
