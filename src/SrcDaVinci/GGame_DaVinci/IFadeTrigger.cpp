#include "IFadeTrigger.h"
#include "GMMesh.h"
IMPLEMENT_INSTANCE(IFadeTrigger, "ITrigger")

IFadeTrigger::IFadeTrigger()
{
	managerFlags |= 0x8;
	m_State = State_Inactive;
	m_Timer = 0.0f;
	m_FadeDuration = 1.0f;
	m_Triggered = false;
}


void IFadeTrigger::Prop_Serialize()
{
	ITrigger::Prop_Serialize();
	__s_IFadeTriggerScriptDef.Prop_AddInstList("Objects to Fade", m_FadeObjectList, 16, 0);
	__s_IFadeTriggerScriptDef.Prop_AddFlt("Fade Duration", m_FadeDuration, 0, -1.0e38f, 1.0e38f);
}

bool IFadeTrigger::Init()
{
	ITrigger::Init();

	return true;
}



















void IFadeTrigger::Trigger()
{
	m_Triggered = true;
	if (m_State != State_FadingOut && m_State != State_FadedOut)
	{

		if (m_State != State_FadingIn)
			m_Timer = 0.0f;

		m_State = State_FadingOut;
	}
}


void IFadeTrigger::UnTrigger()
{


	if (!m_Triggered)
	{
		m_State = State_FadedOut;
		m_Triggered = true;
	}

	if (m_State != State_FadingOut && m_State != State_FadedOut)
		return;


	if (m_State == State_FadedOut)
	{
		m_Timer = m_FadeDuration;



		for (int i = 0; i < m_FadeObjectList.Length(); i++)
		{
			IObject* pObject = m_FadeObjectList[i];
			if (pObject->m_ghosted)
				pObject->UnGhost();
		}
	}

	m_State = State_FadingIn;

}

// UNWRITTEN: void IFadeTrigger::Tick(const TGTickParams& params)
// {
//   int i;
//   float alpha;
//   int i;
//   int i;
//   float alpha;
//   int i;














































// }

IMPLEMENT_INSTANCE(IShowMaterialTrigger, "ITrigger")

IShowMaterialTrigger::IShowMaterialTrigger()
{
	m_objectPtr = 0;
}

void IShowMaterialTrigger::Prop_Serialize()
{
	ITrigger::Prop_Serialize();
	__s_IShowMaterialTriggerScriptDef.Prop_AddInst<IObject>("Affected Object", m_objectPtr, 0);
	__s_IShowMaterialTriggerScriptDef.Prop_AddStr("Material Name", m_matName, 0);
}

















void IShowMaterialTrigger::Trigger()
{
	if (m_objectPtr)
	{
		TGMMesh* pMesh = 0;
		TGMMeshSpec* pSpec = 0;
		if (m_objectPtr->Mesh_Get(pSpec, pMesh) && pMesh)
		{
			pMesh->m_IF->MaterialSetVis(*m_matName, true);
		}
	}
}

void IShowMaterialTrigger::UnTrigger()
{
	if (m_objectPtr)
	{
		TGMMesh* pMesh = 0;
		TGMMeshSpec* pSpec = 0;
		if (m_objectPtr->Mesh_Get(pSpec, pMesh) && pMesh)
		{
			pMesh->m_IF->MaterialSetVis(*m_matName, false);
		}
	}
}
