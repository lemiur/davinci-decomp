// Line table: IClockPuzzle.h, StdMathMatrix.h, StdMathVector.h, StdMathTrig.h, ps2_vu0.h, InstanceManager.h
#include "IClockPuzzle.h"
#include "InstanceManager.h"
#include "PuzzleHUD.h"
#include "StdMathTrig.h"
#include "INewGuiManager.h"
#include "GMMesh.h"
#include "ShellCommonScreenItems.h"




GUI_IMPLEMENT_SCRIPT(IClockPuzzle, IEntity)

IClockPuzzle::IClockPuzzle()
	: m_curHand(0),
	  m_rotationSpeed(0.0f),
	  m_camera(0),
	  m_hourHand(0),
	  m_minuteHand(0),
	  m_solveTrigger(0),
	  m_pPuzzleHint(0),
	  m_solutionHours(0),
	  m_solutionMinutes(0)
{
	Ghost();

	managerFlags |= 8;

	m_mouseDrag = false;

	m_hourHandLength = 0.0f;
	m_minuteHandLength = 0.0f;
}

bool IClockPuzzle::Init()
{

	m_soundMinute.name.Set("%s\\%s", "sfx", "clock_small_hand");
	m_soundMinute.volume = 100.0f;
	m_soundMinute.range = 8000.0f;
	m_soundMinute.Init(GetID());

	m_soundHour.name.Set("%s\\%s", "sfx", "clock_big_hand");
	m_soundHour.volume = 100.0f;
	m_soundHour.range = 8000.0f;
	m_soundHour.Init(GetID());


	TBoundBox Box;
	if (m_minuteHand && m_minuteHand->Mesh())
	{
		m_minuteHand->Mesh()->GetLocalBounds(0, Box);
		m_minuteHandLength = Box.m_vMax.y;
	}

	if (m_hourHand && m_hourHand->Mesh())
	{
		m_hourHand->Mesh()->GetLocalBounds(0, Box);
		m_hourHandLength = Box.m_vMax.y;
	}

	return IObject::Init();
}

// void IClockPuzzle::Prop_Serialize() // NONMATCHING: needs TScriptDef::__Prop_AddInst declaration in InstanceManager.h
// {
//     IObject::Prop_Serialize();
//     TArray<TTypeInfoPrim> aTypes; aTypes.Add(IObject::GetRTTI());
//     __s_IClockPuzzleScriptDef.__Prop_AddInst("Puzzle camera", *(int*)&m_camera, false, 0, aTypes);
//     TArray<TTypeInfoPrim> aHintTypes; aHintTypes.Add(IPuzzleHint::GetRTTI());
//     __s_IClockPuzzleScriptDef.__Prop_AddInst("Puzzle Hint Object", *(int*)&m_pPuzzleHint, false, 0, aHintTypes);
//     __s_IClockPuzzleScriptDef.__Prop_AddInst("Hour hand", *(int*)&m_hourHand, false, 0, aTypes);
//     __s_IClockPuzzleScriptDef.__Prop_AddInst("Minute hand", *(int*)&m_minuteHand, false, 0, aTypes);
//     __s_IClockPuzzleScriptDef.Prop_AddInt("Solution hour", m_solutionHours, 0, INT_MIN, INT_MAX);
//     __s_IClockPuzzleScriptDef.Prop_AddInt("Solution minutes", m_solutionMinutes, 0, INT_MIN, INT_MAX);
//     __s_IClockPuzzleScriptDef.__Prop_AddInst("Solve trigger", *(int*)&m_solveTrigger, false, 0, aTypes);
// }


void IClockPuzzle::Trigger() // NONMATCHING: needs TGMMesh::SetGlowParams and TGMMesh::m_meshGlow in GMMesh.h
{
	/*
	TRGB glowColor(1.0f, 1.0f, 0.0f);
	TMatrix4 matrix;
	TMatrix4 hourMatrix;
	float angle;
	TMatrix4 minuteMatrix;
	unsigned char valid;
	TButtonPrompt* hintPrompt;

	m_curHand = m_hourHand;
	m_curHand->Mesh()->SetGlowParams(glowColor);
	m_curHand->Mesh()->m_meshGlow = true;
	m_minuteHand->Mesh()->m_meshGlow = false;
	matrix = m_hourHand->Mtx_GetWorld();
	m_twelveMtx.rz = Cross(matrix.ry, matrix.rx);
	m_twelveMtx.rx = Cross(matrix.rz, m_twelveMtx.rz);
	m_twelveMtx.rx.Normalize();
	m_twelveMtx.ry = Cross(m_twelveMtx.rz, m_twelveMtx.rx);
	hourMatrix = m_hourHand->Mtx_GetWorld();
	angle = MATan(Dot(hourMatrix.ry, m_twelveMtx.ry), Dot(hourMatrix.ry, m_twelveMtx.rx));
	if (Dot(hourMatrix.ry, m_twelveMtx.rx) < 0.0f)
		m_hour = (6.0f * angle) / 3.14159274f;
	else
		m_hour = 12.0f - (6.0f * angle) / 3.14159274f;
	minuteMatrix = m_minuteHand->Mtx_GetWorld();
	angle = MATan(Dot(minuteMatrix.ry, m_twelveMtx.ry), Dot(minuteMatrix.ry, m_twelveMtx.rx));
	if (Dot(minuteMatrix.ry, m_twelveMtx.rx) < 0.0f)
		m_minute = (30.0f * angle) / 3.14159274f;
	else
		m_minute = 60.0f - (30.0f * angle) / 3.14159274f;
	SendTrigger(m_camera, false);
	TPuzzleHUDManager::GetHUD()->Show("ClockPuzzle", true, false, false, false);
	valid = m_pPuzzleHint && m_pPuzzleHint->IsHintValid();
	if (!valid)
	{
		hintPrompt = rtti_cast<TButtonPrompt>(TPuzzleHUDManager::m_instance->m_gui->FindItem(TIDStringLiteral("cpHint")));
		if (hintPrompt)
			hintPrompt->SetHierarchyVisible(false);
	}
	IObject::Trigger();
	m_rotationSpeed = 0.0f;
	UnGhost();
	*/

















}

void IClockPuzzle::UnTrigger()
{
	m_camera->UnTrigger();

	TPuzzleHUDManager::GetHUD()->Hide(true);

	IObject::UnTrigger();
	Ghost();





}

// void IClockPuzzle::Tick(const TGTickParams& params) // NONMATCHING: input/matrix reconstruction incomplete (see func dump)
