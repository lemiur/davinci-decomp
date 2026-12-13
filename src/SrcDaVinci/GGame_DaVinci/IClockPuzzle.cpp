// Line table: IClockPuzzle.h, StdMathMatrix.h, StdMathVector.h, StdMathTrig.h, ps2_vu0.h, InstanceManager.h
#include "IClockPuzzle.h"
#include "InstanceManager.h"
#include "PuzzleHUD.h"
#include "StdMathTrig.h"
#include "INewGuiManager.h"
#include "GMMesh.h"
#include "ShellCommonScreenItems.h"
#include <limits.h>
#define PROP_ADD_INST(DEF, NAME, MEMBER, TYPE) \
	{ TArray<TTypeInfoPrim> aTypes; aTypes.Add(TYPE::GetRTTI()); (DEF).__Prop_AddInst(NAME, *(int*)&(MEMBER), false, 0, aTypes); } // macro name invented: the recorded home of this property macro is not reconstructed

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

void IClockPuzzle::Prop_Serialize() // NONMATCHING: temp-array stack slots differ; 170/206 words aligned, same size, lines ok
{
	IObject::Prop_Serialize();

	PROP_ADD_INST(__s_IClockPuzzleScriptDef, "Puzzle camera", m_camera, IObject)
	PROP_ADD_INST(__s_IClockPuzzleScriptDef, "Puzzle Hint Object", m_pPuzzleHint, IPuzzleHint)

	PROP_ADD_INST(__s_IClockPuzzleScriptDef, "Hour hand", m_hourHand, IObject)
	PROP_ADD_INST(__s_IClockPuzzleScriptDef, "Minute hand", m_minuteHand, IObject)

	__s_IClockPuzzleScriptDef.Prop_AddInt("Solution hour", m_solutionHours, 0, INT_MIN, INT_MAX);
	__s_IClockPuzzleScriptDef.Prop_AddInt("Solution minutes", m_solutionMinutes, 0, INT_MIN, INT_MAX);
	PROP_ADD_INST(__s_IClockPuzzleScriptDef, "Solve trigger", m_solveTrigger, IObject)
}

void IClockPuzzle::Trigger() // NONMATCHING: line 93's in-place VU normalize (vmulq.xyz + sqc2, no float result) has no reconstructed helper; Cross temporaries and frame differ
{
	m_curHand = m_hourHand;
	TRGB glowColor(1.0f, 1.0f, 0.0f);
	m_curHand->Mesh()->SetGlowParams(glowColor);
	m_curHand->Mesh()->m_meshGlow = true;
	m_minuteHand->Mesh()->m_meshGlow = false;

	TMatrix4 matrix = m_hourHand->Mtx_GetWorld();
	m_twelveMtx.Identity();
	m_twelveMtx.rz = matrix.rz;
	m_twelveMtx.rx = Cross(m_twelveMtx.ry, m_twelveMtx.rz);
	m_twelveMtx.rx.Normalize();
	m_twelveMtx.ry = Cross(m_twelveMtx.rz, m_twelveMtx.rx);

	TMatrix4 hourMatrix = m_hourHand->Mtx_GetWorld();
	float angle = MACos(Dot(hourMatrix.ry, m_twelveMtx.ry));
	if (Dot(hourMatrix.ry, m_twelveMtx.rx) < 0.0f)
		m_hour = (6.0f * angle) / 3.14159274f;
	else
		m_hour = 12.0f - (6.0f * angle) / 3.14159274f;

	TMatrix4 minuteMatrix = m_minuteHand->Mtx_GetWorld();
	angle = MACos(Dot(minuteMatrix.ry, m_twelveMtx.ry));
	if (Dot(minuteMatrix.ry, m_twelveMtx.rx) < 0.0f)
		m_minute = (30.0f * angle) / 3.14159274f;
	else
		m_minute = 60.0f - (30.0f * angle) / 3.14159274f;

	SendTrigger(m_camera, false);

	TPuzzleHUDManager::GetHUD()->Show("ClockPuzzle", true, false, false, false);

	unsigned char valid = 0;
	if (m_pPuzzleHint)
		valid = m_pPuzzleHint->IsHintValid();


	if (!valid)
	{
		TButtonPrompt* hintPrompt = rtti_cast<TButtonPrompt>(TPuzzleHUDManager::m_instance->m_gui->FindItem(TIDStringLiteral("cpHint")));
		if (hintPrompt)
			hintPrompt->SetHierarchyVisible(false);
	}

	m_rotationSpeed = 0.0f;

	IObject::Trigger();
	UnGhost();













}


void IClockPuzzle::UnTrigger()
{
	m_camera->UnTrigger();

	TPuzzleHUDManager::GetHUD()->Hide(true);

	IObject::UnTrigger();
	Ghost();





}

// void IClockPuzzle::Tick(const TGTickParams& params) // NONMATCHING: input/matrix reconstruction incomplete (see func dump)
