#include "IDialogCondition.h"
#include "InstanceManager.h"

// The trigger modes are named for their property choices.
enum { TRIGGER_TOGGLE, TRIGGER_SET_TRUE, TRIGGER_SET_FALSE };








IMPLEMENT_OBJECT(IDialogCondition, ITrigger)





IDialogCondition::IDialogCondition()
{
	managerFlags |= 0x1000000;
	m_bState = false;
	m_triggerMode = TRIGGER_TOGGLE;
	m_description = "Untitled";
	m_autoCheckpointSave = true;
}

bool IDialogCondition::Init()
{
	if (!ITrigger::Init())
		return false;

	m_instanceName = TIDString(m_description);

	return true;
}

bool IDialogCondition::SerializeSaveGame(TArchive& archive)
{
	if (!ITrigger::SerializeSaveGame(archive))
		return false;

	archive << m_bState;

	return true;
}

void IDialogCondition::Trigger()
{
	switch (m_triggerMode)
	{
	case TRIGGER_TOGGLE:
		m_bState = !m_bState;
		break;
	case TRIGGER_SET_TRUE:
		m_bState = true;
		break;
	case TRIGGER_SET_FALSE:
		m_bState = false;
		break;
	}

	ITrigger::Trigger();
}




void IDialogCondition::UnTrigger() { m_bState = false; ITrigger::UnTrigger(); }


void IDialogCondition::Prop_Serialize()
{
	const char* pDescTriggerMode[] =
	{
		"Toggle",
		"Set True",
		"Set False",
		0
	};

	GetClassScriptDef()->Prop_AddDrp("Trigger Mode", m_triggerMode, 0, pDescTriggerMode)->SetHelpText("Choose how a trigger will affect the state.");
	GetClassScriptDef()->Prop_AddBool("State", m_bState, 0)->SetHelpText("Enter the string used by the dialog manager.");
	GetClassScriptDef()->Prop_AddStr("Description", m_description, 0)->SetHelpText("Enter the string used by the dialog manager.");

	ITrigger::Prop_Serialize();
}
