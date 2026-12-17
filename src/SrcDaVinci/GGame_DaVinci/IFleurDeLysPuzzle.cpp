// Line table: IFleurDeLysPuzzle.h, ps2_vu0.h, InstanceManager.h
#include "IFleurDeLysPuzzle.h"
#include "InstanceManager.h"
#include "INewGuiManager.h"
#include "ShellCommonScreenItems.h"
#include "IDaVinciGameShell.h"
#include "GO.h"
#include "StdMathTrig.h"
#include "GMMesh.h"
#include "PuzzleHUD.h"
#include <limits.h>





GUI_IMPLEMENT_SCRIPT(IFleurDeLysDisc, IStatic)
GUI_IMPLEMENT_SCRIPT(IFleurDeLysPuzzle, IInvestigationMode)




IFleurDeLysDisc::IFleurDeLysDisc()
{
	managerFlags |= 0x8;
	m_isSelected = false;
	m_isSolved = false;
	m_angle = 0.0f;
	m_rotTime = 0.0f;
	m_currentPos = 0;
	m_nextPos = 0;
	m_solvePos = 0;
	m_startPos = 0;
	m_startAngle = 0.0f;
	m_endAngle = 45.0f;
	m_rotationAngle = 45.0f;
	m_isRotating = false;
	m_triggerWhenRotated = 0;

	m_pHandle = 0;
	m_activateTrigger = 0;
}

bool IFleurDeLysDisc::Init()
{
	TRGB glowColor(1.0f, 1.0f, 0.0f);
	TGMMesh::SetGlowParams(glowColor);

	m_soundRotateDisc.name.Set("sfx\\%s", "disk_spin_lp");
	m_soundRotateDisc.Init(GetID());
	m_soundUseDisc.name.Set("sfx\\%s", "use_disk");
	m_soundUseDisc.Init(GetID());

	return IStatic::Init();
}

void IFleurDeLysDisc::UnGhost()
{
	IStatic::UnGhost();
	m_soundUseDisc.Play(1, 1, 100.0f, 1.0f, true, 0);
}














// UNWRITTEN: void IFleurDeLysDisc::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM stream;
//   float t;









































































// }

void IFleurDeLysDisc::Render(const TGRenderParams& params)
{
	if (m_isSelected)
	{
		m_pMesh->m_meshGlow = true;
	}
	else
	{
		m_pMesh->m_meshGlow = false;


		if (m_pHandle && !m_pHandle->m_ghosted)
			m_pHandle->Ghost();
	}
	IStatic::Render(params);
}

void IFleurDeLysDisc::DisableGlow()
{
	m_pMesh->m_meshGlow = false;
}

void IFleurDeLysDisc::RotateZ(float angle)
{

	m_angle = angle;
	TMatrix4 mat = m_startMatrix;
	TRotation rot(m_startMatrix.rx, angle);

	*mat.Get_Matrix3() *= rot.ToMatrix();
	Mtx_SetWorld(mat);


	if (m_pHandle)
	{
		TMatrix4 hMat = m_handleMatrix;
		TRotation hRot(m_handleMatrix.rx, angle);
		*hMat.Get_Matrix3() *= hRot.ToMatrix();
		m_pHandle->Mtx_SetWorld(hMat);
	}
}










































void IFleurDeLysDisc::Prop_Serialize()
{
	IStatic::Prop_Serialize();

	TScriptDef* pScriptDef = IFleurDeLysDisc::GetScriptDef();

	pScriptDef->Prop_AddInt("Start Position", m_startPos, 0, INT_MIN, INT_MAX)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddInt("Solved Position", m_solvePos, 0, INT_MIN, INT_MAX)->nSlayEdPropType = 2;

	pScriptDef->Prop_AddInst("Activate Trigger", m_activateTrigger, 0)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddInst("Handle Object", m_pHandle, 0)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddInst("Trigger When Rotated", m_triggerWhenRotated, 0)->nSlayEdPropType = 2;
}















































void IFleurDeLysDisc::Trigger()
{
	if (m_activateTrigger)
		m_activateTrigger->Trigger();

	if (m_pHandle && m_pHandle->m_ghosted)
		m_pHandle->UnGhost();
}



void IFleurDeLysDisc::UnTrigger()
{
	if (m_activateTrigger)
		m_activateTrigger->UnTrigger();

	if (m_pHandle && !m_pHandle->m_ghosted)
		m_pHandle->Ghost();
}
















IFleurDeLysPuzzle::IFleurDeLysPuzzle()
{
	Sleep_Allow(false);
	managerFlags |= 0x100008;
	m_currentDisc = 0;
	m_selectionTime = 0.0f;
	m_moveRight = false;
	m_startCountdown = false;
	m_mouseDrag = false;
	m_rotationAngle = 45.0f;
	m_overrideCamera = false;
}

bool IFleurDeLysPuzzle::Init()
{
	return IInvestigationMode::Init();
}

void IFleurDeLysPuzzle::InitInLevel() // MATCH-PENDING: R17, TArray<int> with casts; typed TArray<IFleurDeLysDisc*> costs the TArray<int>::~TArray template match (pointer-storage destructor symbols are absent from target)
{
	IInvestigationMode::InitInLevel();

	for (int i = 0; i < m_discList.Length(); i++)
	{
		((IFleurDeLysDisc*)m_discList[i])->m_rotationAngle = m_rotationAngle;
		((IFleurDeLysDisc*)m_discList[i])->m_endAngle = m_rotationAngle;
		((IFleurDeLysDisc*)m_discList[i])->Reset();
		((IFleurDeLysDisc*)m_discList[i])->m_isSelected = false;
		((IFleurDeLysDisc*)m_discList[i])->DisableGlow();
	}

	m_isCameraStationary = true;
	m_overrideHUD = true;
	m_overrideSolve = true;
	m_overrideCamera = false;

}


// UNWRITTEN: void IFleurDeLysPuzzle::Trigger()
// {
//   int i;
//   unsigned char valid;
//   TButtonPrompt* hintPrompt;
//   TVector firstDiscPos;
//   TVector lastDiscPos;
//   TVector foc;
//   TVector world;






































































// }
void IFleurDeLysPuzzle::UnTrigger() // MATCH-PENDING: R17, TArray<int> with casts; typed TArray<IFleurDeLysDisc*> costs the TArray<int>::~TArray template match (pointer-storage destructor symbols are absent from target)
{
	for (int i = 0; i < m_discList.Length(); i++)
		((IFleurDeLysDisc*)m_discList[i])->m_isSelected = false;

	IInvestigationMode::UnTrigger();

	TPuzzleHUDManager::GetHUD()->Hide(true);


	if (m_currentDisc && ((IFleurDeLysDisc*)m_discList[m_currentDisc])->m_isSelected)
		((IFleurDeLysDisc*)m_discList[m_currentDisc])->UnTrigger();





}


PuzzleControllerDirection IFleurDeLysPuzzle::GetControllerDirection(TVector2 controller) // NONMATCHING: retail materializes four anonymous TVector2 temporaries on the stack (frame 80); with the inline Dot helper the compiler scalarizes them (frame 48)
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


// UNWRITTEN: void IFleurDeLysPuzzle::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM stream;
//   unsigned char isAllSolved;
//   unsigned char oldDiscActive;
//   int i;
//   PuzzleControllerDirection direction;
//   int i;
//   int i;
//   TIDString hudName;
//   signed char @36901;








































































































































































































// }












void IFleurDeLysPuzzle::Prop_Serialize()
{
	IInvestigationMode::Prop_Serialize();
	__s_IFleurDeLysPuzzleScriptDef.Prop_AddInstList("Puzzle Discs", m_discList, 16, 0)->nSlayEdPropType = 2;
	__s_IFleurDeLysPuzzleScriptDef.Prop_AddFlt("Rotation Angle", m_rotationAngle, 0, 0.0f, 1.0e38f);
	__s_IFleurDeLysPuzzleScriptDef.Prop_AddBool("Override Camera", m_overrideCamera, 0);
}
