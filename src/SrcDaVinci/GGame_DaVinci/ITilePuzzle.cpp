// Line table: ITilePuzzle.h, StdRandomSequence.h, ps2_vu0.h, InstanceManager.h
#include "ITilePuzzle.h"
#include "InstanceManager.h"
#include "INewGuiManager.h"
#include "ShellCommonScreenItems.h"
#include "IDaVinciGameShell.h"
#include "GO.h"
#include "GMMesh.h"
#include "PuzzleHUD.h"
#include "StdMathTrig.h"


GUI_IMPLEMENT_SCRIPT(ITileMesh, IStatic)
GUI_IMPLEMENT_SCRIPT(ITilePuzzle, IEntity)









// UNWRITTEN: ITileMesh::ITileMesh()
// {










// }

// UNWRITTEN: unsigned char ITileMesh::Init()
// {
//   TRGB glowColor;




// }

// UNWRITTEN: void ITileMesh::Prop_Serialize()
// {



// }

// UNWRITTEN: void ITileMesh::Tick(const TGTickParams& params)
// {





// }

// UNWRITTEN: void ITileMesh::Render(const TGRenderParams& params)
// {












// }

















































// UNWRITTEN: unsigned char ITileMesh::Update(float deltaTime)
// {
//   TMatrix4 mat;
//   unsigned char result;
//   float ratio;
//   TVector pos;













// }





// UNWRITTEN: ITilePuzzle::ITilePuzzle()
// {


















// }

// UNWRITTEN: unsigned char ITilePuzzle::Init()
// {




























// }

// UNWRITTEN: void ITilePuzzle::InitInLevel()
// {
//   int div;
//   int i;
//   TArray m_randTiles;
//   ITileMesh* nextTile;
//   int i;
//   int i;

















































// }
























// UNWRITTEN: void ITilePuzzle::Trigger()
// {
//   unsigned char valid;
//   int i;

























































// }

// UNWRITTEN: void ITilePuzzle::Untrigger()
// {

// }

// UNWRITTEN: void ITilePuzzle::ExitPuzzle()
// {
//   int i;
































// }

// UNWRITTEN: void ITilePuzzle::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM stream;
//   unsigned char result;
//   int selectedIndex;
//   int i;
//   ITileMesh* selectedTile;
//   ITileMesh* nextTile;


















































































































































































































// }

// UNWRITTEN: unsigned char ITilePuzzle::CanMove(ITileMesh* tile) const
// {
//   int emptyRow;
//   int emptyCol;
//   int row;
//   int col;





















// }































// UNWRITTEN: void ITilePuzzle::SwapTiles(ITileMesh* swapTile, bool interpolate)
// {
//   TMatrix4 dest;
//   TMatrix4 src;
//   TilePosition t;
//   int swap_index;

























// }

// UNWRITTEN: void ITilePuzzle::SwapMulTiles(ITileMesh* swapTile1, ITileMesh* swapTile2, bool interpolate)
// {
//   TMatrix4 dest;
//   TMatrix4 src;
//   float destY;
//   float srcY;
//   TilePosition t;
//   int swap_index;
























// }



// UNWRITTEN: ITileMesh* ITilePuzzle::FindTileAt(int row, int col, TTileDirection dir)
// {
//   int i;
//   ITileMesh* t;






























// }









































































// UNWRITTEN: void ITilePuzzle::Prop_Serialize()
// {











// }
