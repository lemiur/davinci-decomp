#include "ITriggerSequence.h"
#include "InstanceManager.h"
#include "Manager_Object.h"




















IMPLEMENT_INSTANCE(ITriggerSequence, "IEntity")





ITriggerSequence::ITriggerSequence()
{
	m_pCharacter = 0;
	m_mode = 0;
	m_loopCount = 0;
	m_loop = 1;
	m_bActive = false;
	managerFlags |= 8;
	m_lastAnimIndex = -1;
	m_bWaitingOnSequence = false;
	m_taskTick = 0;
	m_blockedInput = false;
	m_pTrigger = 0;
	m_bLog = false;
	m_pLaunchTarget = 0;
	m_bAutoWieldWeapon = true;
	m_weaponClass = TTypeInfoPrim();
	m_bStopAnimsIfEnemy = false;
	Sleep_Allow(false);
}

ITriggerSequence::~ITriggerSequence() // NONMATCHING: empty body is correct (SHH 53-55, rows 52/53); implicit teardown codegen differs - retail calls IEntity::~IEntity and inlines TArray<TAnimationEvent> cleanup, ours inlines the IObject base-dtor chain and emits out-of-line array/controller dtors (292 vs 272 bytes); needs destructor/inlining alignment in IEntity.h and GotoPt.h (TSequenceController/TAnimationEvent)
{
}

// UNWRITTEN: unsigned char ITriggerSequence::Init() // NONMATCHING: needs ICharacter.h + IPointSpawnPlayer (IPoint.h) complete types for rtti_cast<ICharacter/IPointSpawnPlayer>, and the Parent base typedef (retail call is IObject::Init); DVC bytes have no Warning/TString/GetID block (SHH-only addition); rtti short-circuit movz/branch CFG to reproduce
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

void ITriggerSequence::Tick(const TGTickParams& params)
{
	if (m_taskTick > 0)
	{
		m_taskTick--;
		if (!m_taskTick)
		{
			Ghost();
			m_bWaitingOnSequence = true;
		}
	}
	else
	{
		m_delay -= params.elapsed;

		if (m_delay <= 0.0f)
		{
			Ghost();
			PickNextSequence();
		}
	}
}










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
