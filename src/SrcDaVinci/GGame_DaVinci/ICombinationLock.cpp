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
ICombinationLockPuzzleTrigger::ICombinationLockPuzzleTrigger()
{
	m_code = "4076004";
	m_triggerWhenComplete = 0;
	m_triggerOnExit = 0;
	m_numTumblers = 7;
	m_pPuzzleHint = 0;


	m_soundTumbler.name.Set("%s\\%s", "sfx", "padlock_click");
	m_soundTumbler.volume = 90.0f;
	m_soundTumbler.range = 8000.0f;
}

void ICombinationLockPuzzleTrigger::Prop_Serialize() // MATCH-PENDING: R17, three calls open-code Prop_AddInst so the base stays out of line in IBronzePlacardTrigger::Prop_Serialize
{
	IObject::Prop_Serialize();
	TScriptDef* pScript = ICombinationLockPuzzleTrigger::GetScriptDef();
	pScript->Prop_AddStr("Code", m_code, 0);
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = pScript->__Prop_AddInst("Trigger On Exit", *(int*)&m_triggerOnExit, false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI()); p = pScript->__Prop_AddInst("Trigger When Complete", *(int*)&m_triggerWhenComplete, false, 0, aTypes); } p->nSlayEdPropType = 2; }
	{ TProperty* p; { TArray<TTypeInfoPrim> aTypes; aTypes.Add(IPuzzleHint::GetRTTI()); p = pScript->__Prop_AddInst("Puzzle Hint Object", *(int*)&m_pPuzzleHint, false, 0, aTypes); } }
}

bool ICombinationLockPuzzleTrigger::Init()
{
	m_soundTumbler.Init(GetID());
	return IObject::Init();
}

void ICombinationLockPuzzleTrigger::TumblerSound(const int& number)
{
	m_soundTumbler.Play(1, 1, 100.0f, 1.1f - TGO::Rand(0.1f), true, 0);
}

void ICombinationLockPuzzleTrigger::Trigger() // NONMATCHING: retail leaves a nop in the clamp branch delay slot; ours duplicates the buffer offset add there (53/55 words, 220 bytes)
{
	unsigned char buf[32];
	for (int i = 0; i < m_numTumblers; i++)
		buf[i] = 0;

	for (int i = 0; i < m_code.Length(); i++)
		{ int v = m_code[i] - '0'; if (v < 0) v = 0; else if (v > 9) v = 9; buf[i] = v; }

	static_cast<ICombinationLockPuzzle*>(ICombinationLockPuzzle::GetSingleton())->Trigger(true, buf, this);
}

void ICombinationLockPuzzleTrigger::OnSolved()
{
	SendTrigger(m_triggerWhenComplete, false);
}









void ICombinationLockPuzzleTrigger::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }

GUI_IMPLEMENT_SCRIPT(IBronzePlacardTrigger, ICombinationLockPuzzleTrigger)
IBronzePlacardTrigger::IBronzePlacardTrigger()
{
	m_month = 2;
	m_day = 12;
	m_monthTumbler = 0;
	m_dayTumbler = 0;
	m_dayTumblerHandle = 0;
	m_dayTumblerTrigger = 0;
	m_monthTumblerHandle = 0;
	m_monthTumblerTrigger = 0;
}

void IBronzePlacardTrigger::Prop_Serialize()
{
	ICombinationLockPuzzleTrigger::Prop_Serialize();
	__s_IBronzePlacardTriggerScriptDef.Prop_Show(&m_code, false);
	__s_IBronzePlacardTriggerScriptDef.Prop_AddInt("Month", m_month, 0, 1, 12);
	__s_IBronzePlacardTriggerScriptDef.Prop_AddInt("Day", m_day, 0, 1, 31);

	__s_IBronzePlacardTriggerScriptDef.Prop_AddInst("Month Tumbler", m_monthTumbler, 0)->nSlayEdPropType = 2;
	__s_IBronzePlacardTriggerScriptDef.Prop_AddInst("Month Tumbler Handle", m_monthTumblerHandle, 0)->nSlayEdPropType = 2;
	__s_IBronzePlacardTriggerScriptDef.Prop_AddInst("Month Tumbler Trigger", m_monthTumblerTrigger, 0)->nSlayEdPropType = 2;

	__s_IBronzePlacardTriggerScriptDef.Prop_AddInst("Day Tumbler", m_dayTumbler, 0)->nSlayEdPropType = 2;
	__s_IBronzePlacardTriggerScriptDef.Prop_AddInst("Day Tumbler Handle", m_dayTumblerHandle, 0)->nSlayEdPropType = 2;
	__s_IBronzePlacardTriggerScriptDef.Prop_AddInst("Day Tumbler Trigger", m_dayTumblerTrigger, 0)->nSlayEdPropType = 2;
}

bool IBronzePlacardTrigger::Init()
{
	m_soundTumbler.Init(GetID()); if (!IObject::Init())
		return 0;


	m_soundTumbler.name.Set("%s\\%s", "sfx", "stone_roller1");
	m_soundTumbler.volume = 100.0f;
	m_soundTumbler.range = 8000.0f;

	m_soundTumblerDay.name.Set("%s\\%s", "sfx", "stone_roller2");
	m_soundTumblerDay.volume = 100.0f;
	m_soundTumblerDay.range = 8000.0f;

	if (m_dayTumblerHandle)
		m_dayTumblerHandle->Ghost();
	if (m_monthTumblerHandle)
		m_monthTumblerHandle->Ghost();

	return true;
}

void IBronzePlacardTrigger::TumblerSound(const int& tumbler)
{
	if (tumbler)
		m_soundTumblerDay.Play(1, 1, 100.0f, 1.1f - TGO::Rand(0.1f), true, 0);
	else
		m_soundTumbler.Play(1, 1, 100.0f, 1.1f - TGO::Rand(0.1f), true, 0);
}

void IBronzePlacardTrigger::InitInLevel()
{
	IObject::InitInLevel();
	ICombinationLockPuzzle* puzzle;
	m_soundTumblerDay.Init(GetID());

	m_monthTumblerTM = m_monthTumbler->Mtx_GetWorld();
	if (m_monthTumblerHandle)
		m_monthTumblerHandleTM = m_monthTumblerHandle->Mtx_GetWorld();
	m_dayTumblerTM = m_dayTumbler->Mtx_GetWorld();
	if (m_dayTumblerHandle)
		m_dayTumblerHandleTM = m_dayTumblerHandle->Mtx_GetWorld();

	puzzle = static_cast<ICombinationLockPuzzle*>(ICombinationLockPuzzle::GetSingleton());
	puzzle->SetTumbler(0, 13, m_monthTumbler, m_monthTumblerTM, m_monthTumblerHandle, &m_monthTumblerHandleTM, m_monthTumblerTrigger);

	puzzle->SetTumbler(1, 32, m_dayTumbler, m_dayTumblerTM, m_dayTumblerHandle, &m_dayTumblerHandleTM, m_dayTumblerTrigger);

	puzzle->m_numTumblers = 2;



}


void IBronzePlacardTrigger::Trigger()
{
	unsigned char buf[2]; ICombinationLockPuzzle* puzzle = static_cast<ICombinationLockPuzzle*>(ICombinationLockPuzzle::GetSingleton());


	buf[0] = (unsigned char)m_month - 1;
	buf[1] = (unsigned char)m_day - 1;
	puzzle->Trigger(false, buf, this);
}

GUI_IMPLEMENT_SCRIPT(ICombinationLockPuzzle, IEntity)

ICombinationLockPuzzle::ICombinationLockPuzzle() // NONMATCHING: the inlined TTumbler constructor expands TMatrix4/TRGBA/TVector2 member constructor calls inline; retail calls them out-of-line (ours 388 vs 412 bytes)
{
	managerFlags |= 0x100408;
	managerFlags |= MANAGER_SINGLETON;

	m_trigger = 0;
	m_solved = false;
	m_selectedTumbler = 0;
	m_numTumblers = 7;
	m_overridePieces = false;

	m_lightElapsed = 0.0f;
	m_lightState = 0;
	m_leftLight = 0;
	m_rightLight = 0;

	m_lockMesh = 0;
	m_firstCameraID = -1;

	for (int i = 0; i < 7; i++)
		m_numberCode[i] = 0;

	m_soundSwitchTumbler.name.Set("%s\\%s", "sfx", "move_cursor");
	m_soundSwitchTumbler.volume = 90.0f;
	m_soundSwitchTumbler.range = 8000.0f;
}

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

PuzzleControllerDirection ICombinationLockPuzzle::GetControllerDirection(TVector2 controller) // NONMATCHING: retail materializes four anonymous TVector2 temporaries on the stack (frame 80); with the inline Dot helper the compiler scalarizes them (frame 48)
{
	float angle;
	float temp;
	controller.Normalize();
	PuzzleControllerDirection direction;
	temp = MACos(controller.Dot(TVector2(0.0f, 1.0f)));
	direction = PUZZLE_CONTROL_UP;

	angle = MACos(controller.Dot(TVector2(0.0f, -1.0f)));
	if (angle < temp)
	{
		direction = PUZZLE_CONTROL_DOWN;
		temp = angle;
	}

	angle = MACos(controller.Dot(TVector2(-1.0f, 0.0f)));
	if (angle < temp)
	{
		direction = PUZZLE_CONTROL_LEFT;
		temp = angle;
	}

	angle = MACos(controller.Dot(TVector2(1.0f, 0.0f)));
	if (angle < temp)
	{
		direction = PUZZLE_CONTROL_RIGHT;
	}



}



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


void ICombinationLockPuzzle::SetTumbler(int index, int sides, IMesh* mesh, const TMatrix4& tm, IObject* pHandle, TMatrix4* handleMat, IObject* pTrigger)
{
	m_tumblers[index].m_mesh = mesh->m_pMesh;
	m_tumblers[index].m_meshOverride = mesh;
	m_tumblers[index].m_numberOfSides = sides;
	m_tumblers[index].m_originalMatrix = tm;
	m_tumblers[index].m_ambient = mesh->m_ambient;
	m_tumblers[index].m_pHandle = pHandle;
	m_tumblers[index].m_handleMat = *handleMat;
	m_tumblers[index].m_trigger = pTrigger;
}




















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
