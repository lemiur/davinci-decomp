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


// UNWRITTEN: void IStaticStatue::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM stream;
//   float t;




















































// }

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

// UNWRITTEN: void IStaticStatue::Prop_Serialize()
// {




// }





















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










// UNWRITTEN: IM03StatuePuzzle::IM03StatuePuzzle()
// {















// }
// UNWRITTEN: unsigned char IM03StatuePuzzle::Init()
// {
//   int i;
//   int i;













// }

// UNWRITTEN: void IM03StatuePuzzle::Prop_Serialize()
// {






// }













// UNWRITTEN: void IM03StatuePuzzle::Trigger()
// {
//   unsigned char valid;



























// }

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








// UNWRITTEN: void IM03StatuePuzzle::SortClosestSlots(TVector2 current)
// {
//   int i;
//   TVector2 slotVector;
//   int j;
//   TVector2 slot2Vector;
//   IStatueSlot* t;













// }

// UNWRITTEN: void IM03StatuePuzzle::SortClosestStatues(TVector2 current)
// {
//   int i;
//   TVector2 statueVector;
//   int j;
//   TVector2 statue2Vector;
//   IStaticStatue* t;













// }































// UNWRITTEN: void IM03StatuePuzzle::PlaceStatueInSlot(int slotNumber)
// {
//   TMatrix4 slotMatrix;











// }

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
