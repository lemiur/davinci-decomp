#include "ITipTrigger.h"
#include "InstanceManager.h"












IMPLEMENT_INSTANCE(ITip, "IEntity")
ITip::ITip()
	: m_time(10.0f), m_bFreezesGame(false), m_bSkippable(false),
	  m_bYellowVersion(false), m_allowWhenInDanger(false), m_EventTimer(0.0f)
{
	Sleep_Allow(false);
}







void ITip::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }


// UNWRITTEN: void ITip::Prop_Serialize()
// {











// }


// UNWRITTEN: unsigned char ITip::Init()
// {
//   TText localizeTest;










// }


// UNWRITTEN: void ITip::Tick(const TGTickParams& params)
// {
//   float OldTime;
//   TTipEventList* ArrayIndex;
//   TTipEventList* EndIndex;



























// }


// UNWRITTEN: void ITip::Trigger()
// {
//   TNewGui* gameScreen;
//   TText localizedText;


































// }


// UNWRITTEN: void ITip::UnTrigger()
// {
//   TNewGui* gameScreen;










// }
ITip::TTipEventList::TTipEventList()
	: m_TriggerTime(-1.0f), m_UnTriggerTime(-1.0f), m_pTrigger(0)
{



}


// UNWRITTEN: void ITip::TTipEventList::Prop_Serialize(TScriptDef* pScriptDef)
// {



// }
