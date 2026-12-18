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

void ICombinationLockPuzzleTrigger::Prop_Serialize()
{
	IObject::Prop_Serialize();
	TScriptDef* pScript = ICombinationLockPuzzleTrigger::GetScriptDef();
	pScript->Prop_AddStr("Code", m_code, 0);
	pScript->Prop_AddInst("Trigger On Exit", m_triggerOnExit, 0)->nSlayEdPropType = 2;
	pScript->Prop_AddInst("Trigger When Complete", m_triggerWhenComplete, 0)->nSlayEdPropType = 2;
	pScript->Prop_AddInst("Puzzle Hint Object", m_pPuzzleHint, 0);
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

void ICombinationLockPuzzleTrigger::Trigger()
{
	unsigned char buf[32];
	for (int i = 0; i < m_numTumblers; i++)
		buf[i] = 0;
	// Line 67 starts at +0x50 here and at +0x40 in retail, with equal bytes: the row of the inlined MClamp, open while the line check of inlined rows is reviewed.
	for (int i = 0; i < m_code.Length(); i++)
		buf[i] = MClamp(m_code[i] - '0', 0, 9);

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

ICombinationLockPuzzle::ICombinationLockPuzzle()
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




















void ICombinationLockPuzzle::TTumbler::Tick(float elapsed)
{

	if (m_pHandle)
	{
		if (m_selected)
		{
			if (m_pHandle->m_ghosted)
				m_pHandle->UnGhost();
		}
		else if (!m_pHandle->m_ghosted)
			m_pHandle->Ghost();
	}

	TMatrix4 mat;
	if (m_meshOverride)
		mat = m_originalMatrix;
	else
		mat = m_attachment->GetWorld();

	if (m_rotationTimer > 0.0f)
	{
		m_rotationTimer -= elapsed;
		float t = MClamp(1.0f - m_rotationTimer / 0.25f, 0.0f, 1.0f);
		t = 1.0f - 0.5f * (1.0f + Vu0Cosine(3.14159274f * t));
		m_angle = m_startAngle * (1.0f - t) + m_endAngle * t;
	}
	else
	{
		m_rotationScale = 1.2f;
	}

	TRotation rot(mat.rz, m_angle);
	*mat.Get_Matrix3() *= rot.ToMatrix();

	if (m_meshOverride)
		m_meshOverride->Mtx_SetWorld(mat);
	else
		m_mesh->Update_Base(mat, elapsed, 1.0f);


	if (m_pHandle && m_selected)
	{
		TMatrix4 hMat = m_handleMat;
		TRotation hRot(m_handleMat.ry, m_angle * 4.0f);
		*hMat.Get_Matrix3() *= hRot.ToMatrix();
		m_pHandle->Mtx_SetWorld(hMat);
	}
}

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
