#include "IM03StatuePuzzle.h"
#include "InstanceManager.h"
#include "INewGuiManager.h"
#include "GO.h"
#include "GMMesh.h"
#include "PuzzleHUD.h"
#include "StdMathTrig.h"
GUI_IMPLEMENT_SCRIPT(IStaticStatue, IStatic)
GUI_IMPLEMENT_SCRIPT(IStatueSlot, IStatic)
GUI_IMPLEMENT_SCRIPT(IM03StatuePuzzle, IEntity)
extern const int LAST_POS;
#include "Manager_Object.h"
#include "EGInterface.h"
#include "StdGlobalParams.h"
inline TProperty* Prop_AddInstList(TScriptDef& def, const char* name, TArray<int>& field)
{
	TArray<TTypeInfoPrim> aTypes;
	return def.__Prop_AddInstList(name, field, false, 16, 0, aTypes);
}
template <class T> inline TProperty* Prop_AddInst(TScriptDef& def, const char* name, int& field)
{
	TArray<TTypeInfoPrim> aTypes;
	aTypes.Add(T::GetRTTI());
	return def.__Prop_AddInst(name, field, false, 0, aTypes);
}

IStaticStatue::IStaticStatue()
{
	managerFlags |= 0x9;
	m_isSelected = false;
	m_isSolved = false;
	m_angle = 0.0f;
	m_rotTime = 0.0f;
	m_currentPos = 0;
	m_nextPos = 0;
	m_solvePos = 0;
	m_startPos = 0;
	m_startAngle = 0.0f;
	m_endAngle = 0.0f;
	m_currentAngle = 0.0f;
	m_solvedSlot = 0;
	m_currentSlot = -1;
	m_isPickedUp = false;
	m_soundPlayed = false;
}

void IStaticStatue::InitInLevel()
{
	m_startPos = 0;
	m_startMatrix = Mtx_GetWorld();
	m_originalMatrix = m_startMatrix;
	m_currentPos = m_startPos;
	m_endAngle = 120.0f;
	TRGB glowColor(1.0f, 1.0f, 0.0f);
	TGMMesh::SetGlowParams(glowColor);

	m_soundStatueUse.name.Set("sfx\\%s", "use_statue");
	m_soundStatueUse.volume = 20.0f;
	m_soundStatueUse.Init(GetID());
}


void IStaticStatue::Tick(const TGTickParams& params)
{
	IStatic::Tick(params);
	float t;
	INPUT_STREAM stream = (INPUT_STREAM)IStandard->base.pIF->pDynamicParams->inputstream;

	if (m_isSelected)
	{
		if (m_rotTime > 0.0f)
		{
			m_rotTime -= params.elapsed;

			t = 1.0f - 0.5f * (1.0f + MCos(3.14159274f * (1.0f - m_rotTime / 0.5f)));
			if (m_rotTime <= 0.0f)
			{
				t = 1.0f;
				m_currentPos = m_nextPos;
			}
			m_currentAngle = m_startAngle * (1.0f - t) + m_endAngle * t;
			RotateY(m_currentAngle);
		}
		else if (TGO::GetControl(COMMAND_CAMERA_X, stream) > 0.2f)
		{
			m_rotTime = 0.5f;
			m_startAngle = m_angle;
			m_endAngle = m_startAngle + 120.0f;
			m_nextPos = m_currentPos + 1;
			if (m_nextPos > LAST_POS)
				m_nextPos = 0;
		}
		else if (TGO::GetControl(COMMAND_CAMERA_X, stream) < -0.2f)
		{
			m_rotTime = 0.5f;
			m_startAngle = m_angle;
			m_endAngle = m_startAngle - 120.0f;
			m_nextPos = m_currentPos - 1;
			if (m_nextPos < 0)
				m_nextPos = LAST_POS;
		}
	}

	if (m_rotTime < 0.0f && !m_soundPlayed && m_currentPos == m_solvePos && !m_soundStatueUse.IsPlaying())
	{
		m_soundPlayed = true;
		m_soundStatueUse.Play(1, 1, 50.0f, 1.0f, true, 0);
	}

	if (m_rotTime > 0.0f)
	{
		m_soundPlayed = false;
	}

	if (m_currentPos == m_solvePos && m_currentSlot == m_solvedSlot)
		m_isSolved = true;
	else
		m_isSolved = false;
}

void IStaticStatue::Render(const TGRenderParams& params)
{







	if (m_isSelected)
	{
		TRGB glowColor(1.0f, 1.0f, 0.0f);
		TGMMesh::SetGlowParams(glowColor);
		m_pMesh->m_meshGlow = true;
	}
	else
	{
		m_pMesh->m_meshGlow = false;
	}
	IStatic::Render(params);
}

void IStaticStatue::Prop_Serialize()
{
	IStatic::Prop_Serialize();
	__s_IStaticStatueScriptDef.Prop_AddInt("Solved Slot", m_solvedSlot, 0, 0, 5)->nSlayEdPropType = 2;
	__s_IStaticStatueScriptDef.Prop_AddInt("Solved Position", m_solvePos, 0, 0, LAST_POS)->nSlayEdPropType = 2;
	__s_IStaticStatueScriptDef.Prop_AddStr("Information name base", m_statueName, 0)->nSlayEdPropType = 2;
}
const int LAST_POS = 0;




















void IStaticStatue::RotateY(float angle)
{
	m_angle = angle;
	TMatrix4 mat = m_startMatrix;
	TRotation rot(TVector(0, 1, 0), angle);

	*mat.Get_Matrix3() *= rot.ToMatrix();
	Mtx_SetWorld(mat);
}





IStatueSlot::IStatueSlot()
{
	managerFlags = 1;
	m_index = 0;
}
void IStatueSlot::Prop_Serialize()
{
	IStatic::Prop_Serialize();
}



void IStatueSlot::Render(const TGRenderParams&) { }










IM03StatuePuzzle::IM03StatuePuzzle()
{
	managerFlags |= 0x8;
	m_cameraControl = 0;
	m_currentStatue = 0;
	m_currentSlot = 0;
	m_isActive = false;
	m_delayTime = 0.0f;
	m_moveStatueRight = false;
	m_startStatueCountdown = false;
	m_isStatueActive = false;
	m_statueName = 0;
	m_statueMode = OnTable;
	m_selectText = 0;
	m_actionText = 0;
	m_triggerOnComplete = 0;
	m_pPuzzleHint = 0;
}
bool IM03StatuePuzzle::Init()
{
	for (int i = 0; i < m_statueList.Length(); i++)
	{
		m_statueList[i]->m_index = i;
		m_closestStatues.Add(m_statueList[i]);
		m_closestStatues[i]->m_index = i;
	}

	for (int i = 0; i < m_slotList.Length(); i++)
	{
		m_slotList[i]->m_index = i;
		m_closestSlots.Add(m_slotList[i]);
		m_closestSlots[i]->m_index = i;
	}

	return IObject::Init();
}

void IM03StatuePuzzle::Prop_Serialize()
{
	IObject::Prop_Serialize();
	Prop_AddInstList(__s_IM03StatuePuzzleScriptDef, "Statues", *(TArray<int>*)&m_statueList)->nSlayEdPropType = 2;
	Prop_AddInstList(__s_IM03StatuePuzzleScriptDef, "Slots", *(TArray<int>*)&m_slotList)->nSlayEdPropType = 2;
	Prop_AddInst<IObject>(__s_IM03StatuePuzzleScriptDef, "Trigger On Complete", *(int*)&m_triggerOnComplete)->nSlayEdPropType = 2;
	Prop_AddInst<IObject>(__s_IM03StatuePuzzleScriptDef, "Camera Control", *(int*)&m_cameraControl)->nSlayEdPropType = 2;
	Prop_AddInst<IPuzzleHint>(__s_IM03StatuePuzzleScriptDef, "Puzzle Hint Object", *(int*)&m_pPuzzleHint);
}













void IM03StatuePuzzle::Trigger()
{
	m_isActive = true;

	TPuzzleHUDManager::GetHUD()->Show("M03Statue", true, false, false, false);
	unsigned char valid = 0;
	if (m_pPuzzleHint)
	{
		valid = m_pPuzzleHint->IsHintValid();
	}

	if (!valid)
	{
		TButtonPrompt* hintPrompt = rtti_cast<TButtonPrompt>(TPuzzleHUDManager::GetGui()->FindItem(TIDStringLiteral("spHint")));
		if (hintPrompt)
			hintPrompt->SetHierarchyVisible(false);
	}
	m_selectText = rtti_cast<TButtonPrompt>(TPuzzleHUDManager::GetHUD()->FindChild(TIDStringLiteral("SelectStatue")));
	m_actionText = rtti_cast<TButtonPrompt>(TPuzzleHUDManager::GetHUD()->FindChild(TIDStringLiteral("ActionStatue")));
	m_statueName = rtti_cast<TTextScreenItem>(TPuzzleHUDManager::GetHUD()->FindChild(TIDStringLiteral("InfoHeaderText")));
	if (m_statueName)
	{
		m_statueName->SetVisible(true);
	}
	if (m_statueList.Length() > 0)
		m_statueList[m_currentStatue]->m_isSelected = true;
	if (m_cameraControl)
		SendTrigger(m_cameraControl, false);

	IObject::Trigger();
}

void IM03StatuePuzzle::UnTrigger()
{
	m_isActive = false;
	m_statueList[m_currentStatue]->m_isSelected = false;
	if (m_cameraControl)
	{
		SendTrigger(m_cameraControl, true);
	}

	if (m_statueName)
	{
		m_statueName->SetVisible(false);
	}
	TPuzzleHUDManager::GetHUD()->Hide(true);

	IObject::UnTrigger();
}


// UNWRITTEN: void IM03StatuePuzzle::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM stream;
//   float minAngle;
//   TVector2 vControl;
//   TVector2 vClosetObject;
//   TVector2 vRel;
//   TVector2 vCurrent;
//   int slot;
//   int i;
//   float angle;
//   unsigned char statueFound;
//   int statue;
//   int i;
//   float minSwitchAngle;
//   int i;
//   float angle;
//   TMatrix4 m;
//   float currentAngle;
//   TIDString id;
//   TText text;




































































































































































// }








void IM03StatuePuzzle::SortClosestSlots(TVector2 current) // NONMATCHING: needs the TVector2 subtraction and length-squared inline helpers in StdMathVector.h; retail keeps two anonymous TVector2 temporaries (frame 160, ours 144)
{
	for (int i = 0; i < m_closestSlots.Length(); i++)
	{
		TVector2 slotVector;
		TGO::WorldToScreen(slotVector, m_closestSlots[i]->Mtx_GetWorld().rl);
		float dist = (current.x - slotVector.x) * (current.x - slotVector.x) + (current.y - slotVector.y) * (current.y - slotVector.y);
		for (int j = i; j < m_closestSlots.Length(); j++)
		{
			TVector2 slot2Vector;
			TGO::WorldToScreen(slot2Vector, m_closestSlots[j]->Mtx_GetWorld().rl);
			float dist2 = (current.x - slot2Vector.x) * (current.x - slot2Vector.x) + (current.y - slot2Vector.y) * (current.y - slot2Vector.y);
			if (dist2 < dist)
			{
				IStatueSlot* t = m_closestSlots[j];
				m_closestSlots[j] = m_closestSlots[i];
				m_closestSlots[i] = t;
			}
		}
	}
}

void IM03StatuePuzzle::SortClosestStatues(TVector2 current) // NONMATCHING: needs the TVector2 subtraction and length-squared inline helpers in StdMathVector.h; retail keeps two anonymous TVector2 temporaries (frame 160, ours 144)
{
	for (int i = 0; i < m_closestStatues.Length(); i++)
	{
		TVector2 statueVector;
		TGO::WorldToScreen(statueVector, m_closestStatues[i]->Mtx_GetWorld().rl);
		float dist = (current.x - statueVector.x) * (current.x - statueVector.x) + (current.y - statueVector.y) * (current.y - statueVector.y);
		for (int j = i; j < m_closestStatues.Length(); j++)
		{
			TVector2 statue2Vector;
			TGO::WorldToScreen(statue2Vector, m_closestStatues[j]->Mtx_GetWorld().rl);
			float dist2 = (current.x - statue2Vector.x) * (current.x - statue2Vector.x) + (current.y - statue2Vector.y) * (current.y - statue2Vector.y);
			if (dist2 < dist)
			{
				IStaticStatue* t = m_closestStatues[j];
				m_closestStatues[j] = m_closestStatues[i];
				m_closestStatues[i] = t;
			}
		}
	}
}































void IM03StatuePuzzle::PlaceStatueInSlot(int slotNumber) // NONMATCHING: IStaticStatue::RotateY is inlined here (ours 428 bytes, retail calls it out-of-line for 300 bytes); the body matches byte-for-byte when RotateY is not inlined
{
	if (slotNumber < 0 || slotNumber > m_slotList.Length())
		return;
	m_currentSlot = slotNumber;
	m_statueList[m_currentStatue]->m_currentSlot = slotNumber;
	TMatrix4 slotMatrix = m_slotList[m_currentSlot]->Mtx_GetWorld();
	slotMatrix.rl.y += 2.0f;
	IStaticStatue* statue = m_statueList[m_currentStatue];
	float angle = statue->m_currentAngle;
	statue->Mtx_SetWorld(slotMatrix);
	statue->m_startMatrix = slotMatrix;
	m_statueList[m_currentStatue]->RotateY(angle);

}

unsigned char IM03StatuePuzzle::IsPuzzleSolved()
{
	unsigned char isAllSolved = true;
	for (int i = 0; i < m_statueList.Length(); i++)
	{
		if (m_statueList[i]->m_isPickedUp)
			isAllSolved = false;
		if (m_statueList[i]->m_currentSlot < 0)
			isAllSolved = false;
		if (!m_statueList[i]->m_isSolved)
			isAllSolved = false;
	}
	if (isAllSolved || AutoSolvePuzzle())
	{
		UnTrigger();
		SendTrigger(m_triggerOnComplete, false);
		Ghost();
	}
	return isAllSolved;
}
