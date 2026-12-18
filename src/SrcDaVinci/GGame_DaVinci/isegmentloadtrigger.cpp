#include "ISegmentLoadTrigger.h"
#include "InstanceManager.h"
#include "IStreamSegment.h"
#include "GO.h"
#include "ICharacterDaVinci.h"
#include "CommandManager.h"






IMPLEMENT_OBJECT(ISegmentLoadTrigger, ITrigger)









ISegmentLoadTrigger::ISegmentLoadTrigger()
{
	managerFlags |= 0x100408;
	Sleep_Allow(false);

	m_triggerOnlyOnce = false;
	m_state = 0;
	m_inputStreamLocked = false;
	m_preEffect = true;
	m_postEffect = true;
	m_postTrigger = 0;
	m_segment = 0;
	m_meshAlpha = 0.0f;
	m_quickLoad = false;
}

void ISegmentLoadTrigger::Prop_Serialize()
{
	ITrigger::Prop_Serialize();
	__s_ISegmentLoadTriggerScriptDef.Prop_AddBool("Enable pre effect?", m_preEffect, 0)->nSlayEdPropType = 2;
	__s_ISegmentLoadTriggerScriptDef.Prop_AddBool("Enable post effect?", m_postEffect, 0)->nSlayEdPropType = 2;
	__s_ISegmentLoadTriggerScriptDef.Prop_AddInst<IObject>("Trigger just after load", m_postTrigger, 0)->nSlayEdPropType = 2;
	__s_ISegmentLoadTriggerScriptDef.Prop_AddInst<IStreamSegment>("IStreamSegment", m_segment, 0)->nSlayEdPropType = 2;
}

// UNWRITTEN: unsigned char ISegmentLoadTrigger::Init()
// {
//   TGMMeshSpec spec;













// }




















void ISegmentLoadTrigger::Trigger()
{


	UnGhost();
	m_state = 1;

	m_sbSegmentLoading = true;

	if (!m_inputStreamLocked)
	{
		ICharacterDaVinci* pPlayer = rtti_cast<ICharacterDaVinci>(TGO::GetPlayer());
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream((INPUT_STREAM)pPlayer->inputId, true, true, "ISegmentLoadTrigger::Trigger");
		TGO::FreezeCamera(true);
		m_inputStreamLocked = true;

		m_meshAlpha = 0.0f;
		TGORender::SetBlurParams(0.0f, 0.0f, 0.0f, 0.0f);
		TGORender::SetBlurEnable(true);
		TGO::TimeScalePush(3, 0.75f);
	}

	if (m_preEffect)
	{
		m_timer = 1.5f;




































	}
	else
	{
		m_timer = 0.0f;
	}

}

// UNWRITTEN: void ISegmentLoadTrigger::Tick(const TGTickParams& params)
// {
























































































































// }

// UNWRITTEN: void ISegmentLoadTrigger::PostRender(const TGRenderParams& params)
// {
//   TMatrix4 meshWorld;
//   TVector temp;
//   TRGBA color;





















// }
