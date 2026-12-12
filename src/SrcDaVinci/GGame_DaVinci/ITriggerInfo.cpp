#include "ITriggerInfo.h"
#include "InstanceManager.h"






IMPLEMENT_INSTANCE(ITriggerInfo, "ITriggerBound")


ITriggerInfo::ITriggerInfo()
{
	managerFlags |= 0x100000;
	m_NextButton = 0;
	m_ExitButton = 0;
	m_TextItem = 0;
	m_NextButtonText = 0;
	m_ExitButtonText = 0;
	m_triggerWhenComplete = 0;
	m_triggerWhenCancelled = 0;
	m_InfoCounter = 0;
	m_fadeDown = false;
	m_fadeTime = 0.0f;
	m_IsPaused = false;
	m_IsActive = false;
	m_headerText = 0;
	m_headerAlphaFadeAmount = 0.0f;
}

// UNWRITTEN: unsigned char ITriggerInfo::Init()
// {
//   TString id;
//   int i;
//   TText text;
































// }

// UNWRITTEN: void ITriggerInfo::Prop_Serialize()
// {




// }



// UNWRITTEN: void ITriggerInfo::Tick(const TGTickParams& params)
// {
//   ITriggerActivateInteraction* pis;
//   INPUT_STREAM stream;



































































































// }


// UNWRITTEN: void ITriggerInfo::Trigger()
// {














// }


// UNWRITTEN: void ITriggerInfo::UnTrigger()
// {











// }

// UNWRITTEN: void ITriggerInfo::Event_UnTouch(const TEventParams_UnTouch& params)
// {




// }





void ITriggerInfo::PostRender(const TGRenderParams&) { }
