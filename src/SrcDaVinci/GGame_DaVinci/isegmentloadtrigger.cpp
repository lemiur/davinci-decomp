#include "ISegmentLoadTrigger.h"
#include "InstanceManager.h"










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

// UNWRITTEN: void ISegmentLoadTrigger::Prop_Serialize()
// {





// }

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
