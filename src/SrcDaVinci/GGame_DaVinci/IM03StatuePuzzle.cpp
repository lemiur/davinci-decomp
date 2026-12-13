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
















// UNWRITTEN: IStaticStatue::IStaticStatue()
// {
















// }

// UNWRITTEN: void IStaticStatue::InitInLevel()
// {
//   TRGB glowColor;










// }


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





















// UNWRITTEN: void IStaticStatue::RotateY(float angle)
// {
//   TMatrix4 mat;
//   TRotation rot;




// }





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

// UNWRITTEN: void IM03StatuePuzzle::UnTrigger()
// {














// }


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

// UNWRITTEN: unsigned char IM03StatuePuzzle::IsPuzzleSolved()
// {
//   unsigned char isAllSolved;
//   int i;















// }
