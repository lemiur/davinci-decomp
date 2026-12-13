// Line table: IGridPuzzle.h, INewGuiManager.h, ICameraControl.h, StdDynArray.hpp, InstanceManager.h
#include "IGridPuzzle.h"
#include "InstanceManager.h"
#include "INewGuiManager.h"
#include "ShellCommonScreenItems.h"
#include "IDaVinciGameShell.h"
#include "GO.h"
#include "PuzzleHUD.h"
#include "ICameraControl.h"
#include "StdMathTrig.h"





 
GUI_IMPLEMENT_SCRIPT(IGridPuzzle, IEntity)







// UNWRITTEN: IGridPuzzle::IGridPuzzle()
// {
//   int i;















// }

// UNWRITTEN: IGridPuzzle::~IGridPuzzle()
// {
//   int i;


// }

bool IGridPuzzle::Init()
{
	if (IObject::Init() == false) {
		return false;
	}



	return (unsigned char)IDaVinciGameShell::m_instance->LoadXMLFile("interfc\\front_end\\xml\\pause\\grid_puzzle.xml", true) != 0;




}

// UNWRITTEN: void IGridPuzzle::InitInLevel()
// {
//   TText text;
//   TString m_gridText;
//   TNewGui* gui;
//   int counter;
//   TString character;
//   int i;
//   char c;
//   TString letter;
//   int i;
//   TString letter;



























// }

// UNWRITTEN: void IGridPuzzle::LoadGridText()
// {
//   TText text;
//   TString m_gridText;
//   TNewGui* gui;
//   int counter;
//   TString character;
//   int i;
//   char c;
//   TString letter;
//   int i;
//   TString letter;



























// }





















// UNWRITTEN: unsigned char IGridPuzzle::SerializeSaveGame(TArchive& archive)
// {
//   unsigned char bTop;
//   unsigned char bBottom;








// }

// UNWRITTEN: void IGridPuzzle::Trigger()
// {
//   TVector2 rp;
//   unsigned char triggered;
//   int offset;
























































































// }

// UNWRITTEN: void IGridPuzzle::UnTrigger()
// {
//   IObject* camera;









// }












// UNWRITTEN: void IGridPuzzle::Tick(const TGTickParams& params)
// {
//   unsigned char valid;
//   TString solution;
//   TText solText;
//   INPUT_STREAM stream;
//   TString c;
//   TVector2 rp;






































































// }

// UNWRITTEN: int IGridPuzzle::SelectKey()
// {
//   int nextKey;
//   INPUT_STREAM stream;


















// }

// UNWRITTEN: void IGridPuzzle::Prop_Serialize()
// {







// }
