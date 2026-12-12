#include "IFadeTrigger.h"
#include "InstanceManager.h"
IMPLEMENT_INSTANCE(IFadeTrigger, "ITrigger")

IFadeTrigger::IFadeTrigger()
{
	managerFlags |= 0x8;
	m_State = FADE_ON;
	m_Timer = 0.0f;
	m_FadeDuration = 1.0f;
	m_Triggered = false;
}


// UNWRITTEN: void IFadeTrigger::Prop_Serialize()
// {



// }

bool IFadeTrigger::Init()
{
	ITrigger::Init();

	return true;
}



















void IFadeTrigger::Trigger()
{
	m_Triggered = true;
	if (m_State != FADE_OUT && m_State != FADE_OFF)
	{

		if (m_State != FADE_IN)
			m_Timer = 0.0f;

		m_State = FADE_OUT;
	}
}


void IFadeTrigger::UnTrigger()
{


	if (!m_Triggered)
	{
		m_State = FADE_OFF;
		m_Triggered = true;
	}

	if (m_State != FADE_OUT && m_State != FADE_OFF)
		return;


	if (m_State == FADE_OFF)
	{
		m_Timer = m_FadeDuration;



		for (int i = 0; i < m_FadeObjectList.Length(); i++)
		{
			IObject* pObject = m_FadeObjectList[i];
			if (pObject->m_ghosted)
				pObject->UnGhost();
		}
	}

	m_State = FADE_IN;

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

// UNWRITTEN: void IShowMaterialTrigger::Prop_Serialize()
// {



// }

















// UNWRITTEN: void IShowMaterialTrigger::Trigger()
// {
//   TGMMesh* pMesh;
//   TGMMeshSpec* pSpec;







// }

// UNWRITTEN: void IShowMaterialTrigger::UnTrigger()
// {
//   TGMMesh* pMesh;
//   TGMMeshSpec* pSpec;







// }
