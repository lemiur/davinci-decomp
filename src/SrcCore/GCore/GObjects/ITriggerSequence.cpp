#include "ITriggerSequence.h"
#include "InstanceManager.h"





















IMPLEMENT_INSTANCE(ITriggerSequence, "IEntity")





// UNWRITTEN: ITriggerSequence::ITriggerSequence()
// {

















// }

// UNWRITTEN: ITriggerSequence::~ITriggerSequence()
// {
// }

// UNWRITTEN: unsigned char ITriggerSequence::Init()
// {












// }

// UNWRITTEN: void ITriggerSequence::SerializeProperties(TArchive& aArchive)
// {
//   int n;



// }

// UNWRITTEN: void ITriggerSequence::ExecuteSequence(int index, bool bRepeat)
// {
//   TString sequenceName;
//   TGHoming homing;
//   IPickup* pPickup;


















































// }










// UNWRITTEN: void ITriggerSequence::Unlock()
// {




// }





























// UNWRITTEN: void ITriggerSequence::Finish()
// {









// }

// UNWRITTEN: void ITriggerSequence::UnTrigger()
// {
//   int i;










// }

// UNWRITTEN: void ITriggerSequence::PickNextSequence()
// {
//   TArray dUnused;
//   int n;
//   unsigned char bUsed;
//   int j;





























































// }

// UNWRITTEN: void ITriggerSequence::SequenceCompleted()
// {
//   unsigned char bDone;




















// }

void ITriggerSequence::InformLeavingSequence(const TScrSequence*)
{
	SequenceCompleted();
}

void ITriggerSequence::InformLoopedSequence(const TScrSequence*)
{
	SequenceCompleted();
}

// UNWRITTEN: void ITriggerSequence::Tick(const TGTickParams& params)
// {



















// }










void ITriggerSequence::Trigger()
{
	if (m_dAnimations.Length() == 0)
	{

		return;
	}

	if (m_bActive)
		return;


	ResetCycle();
	m_loopCount = m_loop;
	m_bActive = true;

	PickNextSequence();
}




























// UNWRITTEN: void ITriggerSequence::Prop_Serialize()
// {
//   char* pDescTriggerMode[4];



















// }





// UNWRITTEN: /* static */ int ITriggerSequence::TInline$28333ITriggerSequence_cpp::SortCharList(const char* const* ppszItem1, const char* const* ppszItem2)
// {

// }






















// UNWRITTEN: void ITriggerSequence::GatherSequences(TSequenceUsageTracker* pSequences)
// {
//   int i;












// }












// UNWRITTEN: void TSequenceController::Prop_SerializeSequenceController(TScriptDef* pScriptDef, const char* pszPropName, const char* pszHidden)
// {
//   TArray dNames;
//   int i;




















// }


// UNWRITTEN: void TSequenceController::Serialize()
// {

// }


// UNWRITTEN: void TSequenceController::Update()
// {
//   TArray dCharacterNames;
//   char* pCharacterName;
//   TArray dNames;
//   TArray dSequenceNames;
//   TArray dBoneAnimNames;
//   int i;
//   int(*)(...) SortCharList;

























// }


// UNWRITTEN: TString TSequenceController::GetSequence()
// {











// }













































































TAnimationEvent::TAnimationEvent() // NONMATCHING: needs TSequenceController default trait initialization in GotoPt.h
{
	m_delay = 0.0f;
	m_loopCount = 1;
	m_pTrigger = 0;
	m_speedScale = 1.0f;
	m_tweenTime = 0.2f;
	m_SkipTicks = 0;
}

// UNWRITTEN: void TAnimationEvent::Prop_Serialize(TScriptDef* pScriptDef)
// {








// }
