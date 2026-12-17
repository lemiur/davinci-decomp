// Line table: ICombinationLock.h, StdColor.h, ps2_vu0.h, InstanceManager.h
#include "ICombinationLock.h"
#include "InstanceManager.h"
#include "INewGuiManager.h"
#include "GO.h"
#include "PuzzleHUD.h"
#include "StdMathTrig.h"
#include "GMMesh.h"
#include "IMesh.h"
#include "ShellCommonScreenItems.h"
#include "StdColor.h"
#include "Main.h"











GUI_IMPLEMENT_SCRIPT(ICombinationLockPuzzleTrigger, IEntity)
// UNWRITTEN: ICombinationLockPuzzleTrigger::ICombinationLockPuzzleTrigger()
// {










// }

// UNWRITTEN: void ICombinationLockPuzzleTrigger::Prop_Serialize()
// {
//   TScriptDef* pScript;





// }

bool ICombinationLockPuzzleTrigger::Init()
{
	m_soundTumbler.Init(GetID());
	return IObject::Init();
}

// UNWRITTEN: void ICombinationLockPuzzleTrigger::TumblerSound(const int&)
// {

// }

// UNWRITTEN: void ICombinationLockPuzzleTrigger::Trigger()
// {
//   unsigned char buf[32];
//   int i;
//   int i;





// }

void ICombinationLockPuzzleTrigger::OnSolved()
{
	SendTrigger(m_triggerWhenComplete, false);
}









void ICombinationLockPuzzleTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }

GUI_IMPLEMENT_SCRIPT(IBronzePlacardTrigger, ICombinationLockPuzzleTrigger)
// UNWRITTEN: IBronzePlacardTrigger::IBronzePlacardTrigger()
// {








// }

// UNWRITTEN: void IBronzePlacardTrigger::Prop_Serialize()
// {












// }

// UNWRITTEN: unsigned char IBronzePlacardTrigger::Init()
// {


















// }

// UNWRITTEN: void IBronzePlacardTrigger::TumblerSound(const int& tumbler)
// {




// }

// UNWRITTEN: void IBronzePlacardTrigger::InitInLevel()
// {
//   ICombinationLockPuzzle* puzzle;



















// }


// UNWRITTEN: void IBronzePlacardTrigger::Trigger()
// {
//   unsigned char buf[2];





// }

GUI_IMPLEMENT_SCRIPT(ICombinationLockPuzzle, IEntity)

// UNWRITTEN: ICombinationLockPuzzle::ICombinationLockPuzzle()
// {
//   int i;






















// }

bool ICombinationLockPuzzle::Init()
{
	if (TManager_DaVinci::m_gameMode == 0)
		return 0;

	if (!IObject::Init())
		return 0;

	Ghost();


	m_soundSwitchTumbler.Init(GetID());

	return 1;
}

// UNWRITTEN: void ICombinationLockPuzzle::InitInLevel()
// {
//   TArray list;
//   TGMMeshSpec spec;
//   int i;


























// }

// UNWRITTEN: PuzzleControllerDirection ICombinationLockPuzzle::GetControllerDirection(TVector2 controller)
// {
//   float angle;
//   float temp;
//   PuzzleControllerDirection direction;


























// }



// UNWRITTEN: void ICombinationLockPuzzle::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM stream;
//   IPuzzleHint* hint;
//   unsigned char valid;
//   TButtonPrompt* hintPrompt;
//   TButtonPrompt* hintPrompt;
//   float sensitvity;
//   TVector2 vControl;
//   PuzzleControllerDirection direction;
//   unsigned char rotating;
//   int i;
//   int i;
//   TMatrix4& cameraMatrix;
//   TMatrix4 world;
//   float modT;
//   TIDString hudName;
//   signed char @36705;














































































































































































































































// }

// UNWRITTEN: void ICombinationLockPuzzle::SetTumbler(int index, int sides, IMesh* mesh, const TMatrix4& tm, IObject* pHandle, TMatrix4* handleMat, IObject* pTrigger)
// {









// }




















// UNWRITTEN: void ICombinationLockPuzzle::TTumbler::Tick(float elapsed)
// {
//   TMatrix4 mat;
//   float t;
//   TRotation rot;
//   TMatrix4 hMat;
//   TRotation hRot;









































// }

// UNWRITTEN: void ICombinationLockPuzzle::TTumbler::OnSelect(bool selected, int cameraID)
// {





































// }












































































// UNWRITTEN: void ICombinationLockPuzzle::PostRender(const TGRenderParams& params)
// {
//   int i;
























// }































// UNWRITTEN: void ICombinationLockPuzzle::Trigger(bool useCombinationLock, unsigned char* solution, ICombinationLockPuzzleTrigger* trigger)
// {
//   int numTumblers;
//   int i;
//   int i;









































































// }

// UNWRITTEN: void ICombinationLockPuzzle::UnTrigger()
// {
//   int i;






































// }
