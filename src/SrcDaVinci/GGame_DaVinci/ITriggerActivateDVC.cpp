#include "ITriggerACtivateDVC.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacterDaVinci.h"
#include "IPickup.h"
TPickupSelectionHelper::TPickupSelectionHelper()
	: m_entityId(0)
{
}
#include "TGCoreInterface.h"
// UNWRITTEN: unsigned char TPickupSelectionHelper::IsSame(IPickupDaVinci* pickup) const
// {





// }

void TPickupSelectionHelper::Clear()
{
	m_entityId = 0;
	m_pickupClass = TTypeInfoPrim();
}

void TPickupSelectionHelper::Prop_Serialize(TScriptDef* scriptDef)
{
	scriptDef->Prop_AddClass("Class", m_pickupClass, 0, IPickup::GetRTTI());
	scriptDef->Prop_AddDrp("Entity Id", m_entityId, 0, TGCoreInterface::GetGCoreInterface()->GetEntityIDPickupNames());
}

IMPLEMENT_INSTANCE(IGivePickupTrigger, "IEntity")
IGivePickupTrigger::IGivePickupTrigger()
{
}

// UNWRITTEN: unsigned char IGivePickupTrigger::Init()
// {












// }

// UNWRITTEN: void IGivePickupTrigger::Prop_Serialize()
// {


// }

// UNWRITTEN: void IGivePickupTrigger::Trigger()
// {




// }














void ITriggerActivateDVC::TUseItemTrigger::Prop_Serialize(TScriptDef* scriptDef)
{
	scriptDef->_fl_Prop_AddGrp("Item", m_pickupSelector, 0, __FILE__, __LINE__);
	scriptDef->Prop_AddBool("Destroy Item When Used?", m_destroyItemWhenUsed, 0);
	scriptDef->Prop_AddInst("Trigger When Used", m_triggerWhenUsed, 0)->nSlayEdPropType = 2;
}





























IMPLEMENT_INSTANCE(ITriggerActivateDVC, "ITriggerActivate")

ITriggerActivateDVC::ITriggerActivateDVC()
{
	managerFlags |= 0x100000;
	m_TriggeredBothRadius = 512.0f;
	m_DisableWhenEnemyIsAlerted = true;
	m_EnableDebuggingInfo = false;
	m_destroyItemWhenUsed = true;
	m_playerHasItem = false;
	m_triggerOnFail = 0;
	m_actionTextTag = TIDStringLiteral("IDS_SHELL_USE");
	m_activatingCharacter = 0;
	m_useFacingAngle = false;
	m_checkForItemInTrigger = true;
}

// UNWRITTEN: unsigned char ITriggerActivateDVC::Init()
// {






// }


















void ITriggerActivateDVC::Trigger() { DoTrigger(); }


// UNWRITTEN: void ITriggerActivateDVC::Start(ICharacter* pCharacter)
// {
//   IPickupDaVinci* itemInHand;
//   int i;















// }

void ITriggerActivateDVC::Completed()
{
	ITriggerActivate::Completed();
}

void ITriggerActivateDVC::Execute(ICharacter* pCharacter)
{
	ITriggerActivate::Execute(pCharacter);
}

// UNWRITTEN: void ITriggerActivateDVC::DoTrigger()
// {
//   ICharacterDaVinci* player;
//   IPickupDaVinci* itemInHand;
//   ICharacterDaVinci* ally;
//   ICharacterDaVinci* robert;
//   ICharacterDaVinci* sophie;
//   TVector allyDistanceToObject;
//   unsigned char allyWithinRange;














































// }

// UNWRITTEN: unsigned char ITriggerActivateDVC::HandItemUsedWithinBound()
// {
//   IPickupDaVinci* itemInHand;
//   int i;
















// }

// UNWRITTEN: unsigned char ITriggerActivateDVC::ItemUsedWithinBound(IPickupDaVinci* pickup, bool playFailure)
// {
//   int i;
















// }

void ITriggerActivateDVC::OnItemUsed(IPickupDaVinci*)
{
	m_checkForItemInTrigger = false;
	Trigger();
	m_checkForItemInTrigger = true;
}

void ITriggerActivateDVC::Prop_Serialize()
{
	ITriggerActivate::Prop_Serialize();
	ITriggerActivateDVC::GetScriptDef()->Prop_AddIDStr("Heading Text Tag", m_headerTextTag, 0);
	ITriggerActivateDVC::GetScriptDef()->Prop_AddIDStr("Prompt Text Tag", m_actionTextTag, 0);
	ITriggerActivateDVC::GetScriptDef()->Prop_AddFlt("Triggered Both Radius", m_TriggeredBothRadius, 0, 0.0f, 1.0e38f)->nSlayEdPropType = 2;
	ITriggerActivateDVC::GetScriptDef()->Prop_AddInstList("Robert Triggers", m_RobertTriggerList, 16, 0)->nSlayEdPropType = 2;
	ITriggerActivateDVC::GetScriptDef()->Prop_AddInstList("Sophie Triggers", m_SophieTriggerList, 16, 0)->nSlayEdPropType = 2;
	ITriggerActivateDVC::GetScriptDef()->Prop_AddInstList("Both Triggers", m_BothTriggerList, 16, 0)->nSlayEdPropType = 2;
	ITriggerActivateDVC::GetScriptDef()->Prop_AddInst("Trigger on Fail", m_triggerOnFail, 0)->nSlayEdPropType = 2;
	ITriggerActivateDVC::GetScriptDef()->Prop_AddBool("Disable When Enemy is Alerted", m_DisableWhenEnemyIsAlerted, 0)->nSlayEdPropType = 2;
	ITriggerActivateDVC::GetScriptDef()->Prop_AddBool("View Debugging Info", m_EnableDebuggingInfo, 0)->nSlayEdPropType = 2;

	ITriggerActivateDVC::GetScriptDef()->_fl_Prop_AddGrpList("Items", m_useItemList, 16, 0, __FILE__, __LINE__);
	ITriggerActivateDVC::GetScriptDef()->_fl_Prop_AddGrp("Use Item Required", m_pickupSelector, 2, __FILE__, __LINE__);
	ITriggerActivateDVC::GetScriptDef()->Prop_AddBool("Destroy Item When Used", m_destroyItemWhenUsed, 2);
	m_interactionDialog.Prop_Serialize(ITriggerActivateDVC::GetScriptDef());
	ITriggerActivateDVC::GetScriptDef()->Prop_AddBool("Use facing angle?", m_useFacingAngle, 0)->nSlayEdPropType = 2;
}

// UNWRITTEN: unsigned char ITriggerActivateDVC::CanApplyTo(ICharacter* character)
// {
//   ICharacterDaVinci* currentPlayer;


















// }

bool ITriggerActivateDVC::GetPromptInfo(TIDString& headerTag, TIDString& actionPromptTag, ICharacterDaVinci* character)
{
	if (m_headerTextTag == TIDString() && m_actionTextTag == TIDString())
		return false;

	headerTag = m_headerTextTag;

	if (CanApplyTo(character))
		actionPromptTag = m_actionTextTag;

	return true;
}




























void ITriggerActivateDVC::PostRender(const TGRenderParams&)
{

	if (m_EnableDebuggingInfo)
		TGORender::PrimSphere(Mtx_GetWorld(), m_TriggeredBothRadius, TRGBA(1.0f, 1.0f, 0.0f, 0.0f), 12, 12, true, false);
}



IMPLEMENT_INSTANCE(ITriggerActivateLadder, "ITriggerActivateDVC")

ITriggerActivateLadder::ITriggerActivateLadder()
	: m_ladderState(0), m_fadeOutTime(3.0f), m_fadeInTime(1.0f), m_fadeWaitTime(0.1f),
	  m_fadeTimer(0.0f), m_pFadeOutTrigger(0), m_pFadeInTrigger(0), m_bGhostWhenDone(false)
{
	managerFlags |= 0x8;
	m_triggerOnlyOnce = false;
}











// UNWRITTEN: void ITriggerActivateLadder::Prop_Serialize()
// {






// }

void ITriggerActivateLadder::Trigger()
{
	ITriggerActivateDVC::Trigger();

	if (!m_ladderState)
	{
		m_ladderState = 1;
		m_fadeTimer = m_fadeOutTime;
	}
}

void ITriggerActivateLadder::Execute(ICharacter* pCharacter)
{
	ITriggerActivateDVC::Execute(pCharacter);

	if (!m_ladderState)
	{
		m_ladderState = 1;
		m_fadeTimer = m_fadeOutTime;
	}
}

// UNWRITTEN: void ITriggerActivateLadder::Tick(const TGTickParams& params)
// {

























































// }

void ITriggerActivateLadder::Ghost()
{



	if (!m_ladderState)
	{
		ITriggerActivateDVC::Ghost();
	}
	else
	{
		m_bGhostWhenDone = true;
	}
}



IMPLEMENT_INSTANCE(IPentagramTriggerSwitch, "IEntity")
IPentagramTriggerSwitch::IPentagramTriggerSwitch()
{
	m_on = false;
	m_connection1 = 0;
	m_connection2 = 0;
	m_triggerWhenCompleted = 0;
}

// UNWRITTEN: void IPentagramTriggerSwitch::Prop_Serialize()
// {










// }

// UNWRITTEN: void IPentagramTriggerSwitch::Trigger()
// {
//   int i;
//   TArray tested;










// }

// UNWRITTEN: int IPentagramTriggerSwitch::Test(TArray<IPentagramTriggerSwitch*>& tested, int count)
// {












// }









// UNWRITTEN: void IPentagramTriggerSwitch::TurnOn(IPentagramTriggerSwitch*)
// {
//   int i;
//   int i;
//   int i;







// }

// UNWRITTEN: void IPentagramTriggerSwitch::TurnOff(IPentagramTriggerSwitch*)
// {
//   int i;
//   int i;
//   int i;






// }



















IMPLEMENT_INSTANCE(ILightSwitchPuzzle, "IEntity")
ILightSwitchPuzzle::ILightSwitchPuzzle()
{
	m_litSwitch = 0;
	m_unlitSwitch = 0;
	m_puzzle = 0;
	m_index = SWITCH_TopLeft;
	Sleep_Allow(false);
}


bool ILightSwitchPuzzle::Init()
{
	return IEntity::Init();
}








// UNWRITTEN: void ILightSwitchPuzzle::Prop_Serialize()
// {



// }

void ILightSwitchPuzzle::Trigger()
{
	IEntity::Trigger();

	m_puzzle->OnSwitch(m_index);
}






















void ILightSwitchPuzzle::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }

IMPLEMENT_INSTANCE(ILightSwitchPuzzleController, "IEntity")
ILightSwitchPuzzleController::ILightSwitchPuzzleController()
{
	Sleep_Allow(false);
	for (int i = 0; i < 4; i++)
		m_switches[i] = 0;
}

bool ILightSwitchPuzzleController::Init()
{
	if (!IEntity::Init())
		return false;


	for (int i = 0; i < 4; ++i)
	{
		m_switches[i]->SetPuzzle(this, static_cast<TSwitchIndex>(i));
	}

	return true;
}

// UNWRITTEN: void ILightSwitchPuzzleController::Prop_Serialize()
// {






// }

// UNWRITTEN: void ILightSwitchPuzzleController::OnSwitch(TSwitchIndex index)
// {
//   unsigned char allLit;
//   int i;

































// }










void ILightSwitchPuzzleController::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }
