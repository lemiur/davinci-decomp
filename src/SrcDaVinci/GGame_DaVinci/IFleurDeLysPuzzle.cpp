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
#include "Manager_Object.h"
#include "EGInterface.h"
#include "StdGlobalParams.h"
#include "IM03StatuePuzzle.h"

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














void IFleurDeLysDisc::Tick(const TGTickParams& params)
{
	INPUT_STREAM stream;
	float t;
	stream = (INPUT_STREAM)IStandard->base.pIF->pDynamicParams->inputstream;


	IStatic::Tick(params);
	if (m_isSelected)
	{












		if (m_rotTime > 0.0f)
		{
			m_rotTime -= params.elapsed;

			t = 1.0f - 0.5f * (1.0f + Vu0Cosine(3.14159274f * (1.0f - m_rotTime / m_totalRotTime)));
			if (m_rotTime <= 0.0f)
			{
				t = 1.0f;
				m_currentPos = m_nextPos;

				m_isRotating = false; m_soundRotateDisc.Stop();


				while (m_currentPos < 0)
					m_currentPos += m_lastPost + 1;
				while (m_currentPos > m_lastPost)
					m_currentPos -= m_lastPost + 1;
			}
			else
			{
				m_isRotating = true;
				if (!m_soundRotateDisc.IsPlaying())
					m_soundRotateDisc.Play(0, 1, 100.0f, 1.0f, true, 0);
			}


			RotateZ(m_startAngle * (1.0f - t) + m_endAngle * t);
		}
		else
		{
			if (TGO::GetButton(COMMAND_UI_DOWN, stream, false))
			{
				m_rotTime = 0.5f; m_totalRotTime = 0.5f;
				m_startAngle = m_angle;
				m_endAngle = m_startAngle + m_rotationAngle;
				m_nextPos = m_currentPos + 1;
				if (m_nextPos > m_lastPost)

					m_nextPos = 0; }
			else if (TGO::GetButton(COMMAND_UI_UP, stream, false))
			{
				m_rotTime = 0.5f; m_totalRotTime = 0.5f;
				m_startAngle = m_angle;
				m_endAngle = m_startAngle - m_rotationAngle;
				m_nextPos = m_currentPos - 1;
				if (m_nextPos < 0)
					m_nextPos = m_lastPost;
			}
		}
	}

	if (m_currentPos == m_solvePos || AutoSolvePuzzle())
		m_isSolved = true;
	else
		m_isSolved = false;
}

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

void IFleurDeLysPuzzle::InitInLevel()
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

void IFleurDeLysPuzzle::Trigger()
{
	int i;
	for (i = 0; i < m_discList.Length(); i++)
	{
		((IFleurDeLysDisc*)m_discList[i])->m_isSelected = false;
		if (((IFleurDeLysDisc*)m_discList[i])->m_pHandle && !((IFleurDeLysDisc*)m_discList[i])->m_pHandle->m_ghosted) ((IFleurDeLysDisc*)m_discList[i])->m_pHandle->Ghost();
	}

	if (m_discList.Length() > 0)
	{
		m_currentDisc = 0;
		((IFleurDeLysDisc*)m_discList[0])->m_isSelected = true;
		((IFleurDeLysDisc*)m_discList[0])->Trigger();
	}

	m_overrideHUD = true;

	TPuzzleHUDManager::GetHUD()->Show("IFleurDeLysPuzzle", true, false, false, false);

	unsigned char valid = 0; if (m_pPuzzleHint)
	{
		valid = m_pPuzzleHint->IsHintValid();
	}

	if (!valid)
	{
		TButtonPrompt* hintPrompt = rtti_cast<TButtonPrompt>(TPuzzleHUDManager::GetGui()->FindItem(TIDStringLiteral("fHint")));
		if (hintPrompt)
			hintPrompt->SetHierarchyVisible(false);
	}

	if (!m_overrideCamera)
	{
		TVector firstDiscPos = ((IFleurDeLysDisc*)m_discList[0])->Mtx_GetWorld().rl;
		TVector lastDiscPos = ((IFleurDeLysDisc*)m_discList[m_discList.Length() - 1])->Mtx_GetWorld().rl;

		TVector foc = (firstDiscPos + lastDiscPos) / 2.0f;

		m_cameraComponent->SetFocalPoint(foc.x, foc.y, foc.z);

		TVector world = Mtx_GetWorld().rl;
		m_cameraComponent->SetPos(world.x, world.y, world.z);
	}

	if (m_hoverTextItem)
		m_hoverTextItem->SetHierarchyVisible(false);

	if (m_backScreenItem)
		m_backScreenItem->SetHierarchyVisible(false);

	if (m_takeScreenItem)
		m_takeScreenItem->SetHierarchyVisible(false);

	if (m_examineScreenItem)
		m_examineScreenItem->SetHierarchyVisible(false);

	if (m_exitScreenItem)
		m_exitScreenItem->SetHierarchyVisible(false);

	if (m_resetScreenItem)
		m_resetScreenItem->SetHierarchyVisible(false);

	if (m_panScreenItem)
		m_panScreenItem->SetHierarchyVisible(false);













	IInvestigationMode::Trigger();
}

void IFleurDeLysPuzzle::UnTrigger()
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

void IFleurDeLysPuzzle::Tick(const TGTickParams& params) // MATCH-PENDING: R17, oldDisc and current are locals the debug info does not record; lines 578 and 587 are an inlined selection loop squeezed onto one line, the helper the original called is not recovered
{
	static TIDString hudName = TIDStringLiteral("puzzle_hud");
	if (!IDaVinciGameShell::m_instance->IsGameHudActive(hudName)) return;
	INPUT_STREAM stream;
	bool isAllSolved;
	stream = (INPUT_STREAM)IStandard->base.pIF->pDynamicParams->inputstream;
	bool oldDiscActive;
	if (!m_active) return;
	PuzzleControllerDirection direction;
	int oldDisc;
	TButtonPrompt* hintPrompt = rtti_cast<TButtonPrompt>(TPuzzleHUDManager::GetGui()->FindItem(TIDStringLiteral("InvestigationHint")));
	if (hintPrompt)
		hintPrompt->SetHierarchyVisible(false);

	oldDisc = m_currentDisc; isAllSolved = true;

	oldDiscActive = ((IFleurDeLysDisc*)m_discList[oldDisc])->m_isSelected;

	for (int i = 0; i < m_discList.Length(); i++)
	{

		isAllSolved = isAllSolved & ((IFleurDeLysDisc*)m_discList[i])->m_isSolved;
	}

	if (!isAllSolved)
	{
		if (((IFleurDeLysDisc*)m_discList[oldDisc])->m_isRotating) return;

		TVector2 vControl(TGO::GetControl(COMMAND_LEFT, stream) + TGO::GetControl(COMMAND_RIGHT, stream), TGO::GetControl(COMMAND_BACKWARD, stream) + TGO::GetControl(COMMAND_FORWARD, stream));




		direction = PUZZLE_CONTROL_NULL; if (vControl.LengthSquared() > 0.75f)
			direction = GetControllerDirection(vControl);


		if (direction == PUZZLE_CONTROL_LEFT)
		{
			if (!m_startCountdown)
			{
				m_selectionTime = 0.15f;
				m_moveRight = false;
			}
		}

		if (direction == PUZZLE_CONTROL_RIGHT)
		{

			if (!m_startCountdown)
			{

				m_selectionTime = 0.15f;
				m_moveRight = true;
			}
		}
	}

		if (m_selectionTime > 0.0f)
		{
			m_selectionTime -= params.elapsed;
			m_startCountdown = true;
		}
		else if (m_selectionTime < 0.0f)
		{
			if (m_moveRight)
			{
				((IFleurDeLysDisc*)m_discList[m_currentDisc])->m_isSelected = false;
				m_currentDisc++;
				if (m_currentDisc > m_discList.Length() - 1)
					m_currentDisc = 0;
				((IFleurDeLysDisc*)m_discList[m_currentDisc])->m_isSelected = true;
				int current = m_currentDisc; for (int i = 0; i < m_discList.Length(); i++) { if (i == current) ((IFleurDeLysDisc*)m_discList[i])->m_isSelected = true; else ((IFleurDeLysDisc*)m_discList[i])->m_isSelected = false; }
			}
			else
			{
				((IFleurDeLysDisc*)m_discList[m_currentDisc])->m_isSelected = false;
				m_currentDisc--;
				if (m_currentDisc < 0)
					m_currentDisc = m_discList.Length() - 1;
				((IFleurDeLysDisc*)m_discList[m_currentDisc])->m_isSelected = true;
				int current = m_currentDisc; for (int i = 0; i < m_discList.Length(); i++) { if (i == current) ((IFleurDeLysDisc*)m_discList[i])->m_isSelected = true; else ((IFleurDeLysDisc*)m_discList[i])->m_isSelected = false; }
			}
			m_selectionTime = 0.0f;
			m_startCountdown = false;
		}


	if (isAllSolved)
	{
		for (int i = 0; i < m_discList.Length(); i++)
		{
			((IFleurDeLysDisc*)m_discList[i])->m_isSelected = false;
			((IFleurDeLysDisc*)m_discList[i])->DisableGlow();
		}
		Solve();
	}



	if (TGO::GetButton(COMMAND_UI_BACK, stream, true))
	{
		for (int i = 0; i < m_discList.Length(); i++)
		{
			((IFleurDeLysDisc*)m_discList[i])->m_isSelected = false;
			((IFleurDeLysDisc*)m_discList[i])->DisableGlow();
		}
		UnTrigger();
	}

	if (TGO::GetButton(COMMAND_UI_Y, stream, true))
	{
		if (m_pPuzzleHint)
			m_pPuzzleHint->Trigger();
	}




















































































	if (m_currentDisc == oldDisc && oldDiscActive) return;

	if (oldDiscActive)
		((IFleurDeLysDisc*)m_discList[oldDisc])->UnTrigger();
	((IFleurDeLysDisc*)m_discList[m_currentDisc])->Trigger();






}













void IFleurDeLysPuzzle::Prop_Serialize()
{
	IInvestigationMode::Prop_Serialize();
	__s_IFleurDeLysPuzzleScriptDef.Prop_AddInstList("Puzzle Discs", m_discList, 16, 0)->nSlayEdPropType = 2;
	__s_IFleurDeLysPuzzleScriptDef.Prop_AddFlt("Rotation Angle", m_rotationAngle, 0, 0.0f, 1.0e38f);
	__s_IFleurDeLysPuzzleScriptDef.Prop_AddBool("Override Camera", m_overrideCamera, 0);
}
