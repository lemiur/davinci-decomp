#include "ISegmentLoadTrigger.h"
#include "InstanceManager.h"
#include "IStreamSegment.h"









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




















// UNWRITTEN: void ISegmentLoadTrigger::Trigger()
// {

































































// }

// UNWRITTEN: void ISegmentLoadTrigger::Tick(const TGTickParams& params)
// {
























































































































// }

// UNWRITTEN: void ISegmentLoadTrigger::PostRender(const TGRenderParams& params)
// {
//   TMatrix4 meshWorld;
//   TVector temp;
//   TRGBA color;





















// }
