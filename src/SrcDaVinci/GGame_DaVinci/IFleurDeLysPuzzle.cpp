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

// UNWRITTEN: unsigned char IFleurDeLysDisc::Init()
// {
//   TRGB glowColor;








// }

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

// UNWRITTEN: void IFleurDeLysDisc::RotateZ(float angle)
// {
//   TMatrix4 mat;
//   TRotation rot;
//   TMatrix4 hMat;
//   TRotation hRot;












// }










































// UNWRITTEN: void IFleurDeLysDisc::Prop_Serialize()
// {
//   TScriptDef* pScriptDef;









// }















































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


// UNWRITTEN: void IFleurDeLysPuzzle::InitInLevel()
// {
//   int i;















// }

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

// UNWRITTEN: void IFleurDeLysPuzzle::UnTrigger()
// {
//   int i;














// }


// UNWRITTEN: PuzzleControllerDirection IFleurDeLysPuzzle::GetControllerDirection(TVector2 controller)
// {
//   float angle;
//   float temp;
//   PuzzleControllerDirection direction;


























// }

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












void IFleurDeLysPuzzle::Prop_Serialize() // NONMATCHING: the property store precedes the block's array destructor (48/61 words, 240 vs 244 bytes)
{
	IInvestigationMode::Prop_Serialize();
	{ TArray<TTypeInfoPrim> aTypes; __s_IFleurDeLysPuzzleScriptDef.__Prop_AddInstList("Puzzle Discs", m_discList, false, 16, 0, aTypes)->nSlayEdPropType = 2; }
	__s_IFleurDeLysPuzzleScriptDef.Prop_AddFlt("Rotation Angle", m_rotationAngle, 0, 0.0f, 1.0e38f);
	__s_IFleurDeLysPuzzleScriptDef.Prop_AddBool("Override Camera", m_overrideCamera, 0);
}


