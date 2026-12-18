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
// flags: -sdatathreshold 4
// (retail addresses TRandomSequence::Rand's 8-byte static table through HI16/LO16, not gp)
GUI_IMPLEMENT_SCRIPT(ITileMesh, IStatic)
GUI_IMPLEMENT_SCRIPT(ITilePuzzle, IEntity)









ITileMesh::ITileMesh()
{
	managerFlags |= 0x9;
	m_isBlank = false;
	m_isSolved = false;
	m_isSelected = false;
	m_requiresSolution = true;
	m_index = 0;
	m_solvedIndex = 0;
	m_pos.m_row = 0;
	m_pos.m_col = 0;
	m_duration = 0.0f; m_time = 0.0f;
}

bool ITileMesh::Init()
{
	m_startMatrix = Mtx_GetWorld();
	m_solvedMatrix = m_startMatrix;
	TRGB glowColor(1.0f, 1.0f, 0.0f);
	TGMMesh::SetGlowParams(glowColor);
	return IStatic::Init();
}

void ITileMesh::Prop_Serialize()
{
	IStatic::Prop_Serialize();
	__s_ITileMeshScriptDef.Prop_AddBool("Is Blank Tile", m_isBlank, 0)->nSlayEdPropType = 2;
	__s_ITileMeshScriptDef.Prop_AddBool("Required to Solve Puzzle", m_requiresSolution, 0)->nSlayEdPropType = 2;
}

void ITileMesh::Tick(const TGTickParams& params)
{
	IStatic::Tick(params);
	if (m_index == m_solvedIndex)
		m_isSolved = true;
	else
		m_isSolved = false;
}

void ITileMesh::Render(const TGRenderParams& params)
{
	if (!m_isBlank)
	{

		if (m_isSelected)
		{
			m_pMesh->m_meshGlow = true;
		}
		else
		{
			m_pMesh->m_meshGlow = false;
		}
		IStatic::Render(params); }
}











































// The integer overload of MAbs. Its home is StdMathTrig.h beside MAbs(float) and MAbs(double); that header
// is the shell lane's this pass, so it waits here until it can move (proposed in the puzzles lane report).
inline int MAbs(int value) { return value < 0 ? -value : value; }



// UNWRITTEN: unsigned char ITileMesh::Update(float deltaTime)
// {
//   TMatrix4 mat;
//   unsigned char result;
//   float ratio;
//   TVector pos;













// }





ITilePuzzle::ITilePuzzle()
{
	managerFlags |= 0x8;
	m_rows = 0;
	m_cols = 0;
	m_swaps = 11;
	m_totalTiles = 0;
	m_blankTile = 0;
	m_cameraControl = 0;
	m_triggerOnComplete = 0;
	m_triggerOnExit = 0;
	m_rand = TRandomSequence(0);
	m_isActive = false;
	m_direction = TILE_Count;
	m_moving = false;
	m_allowAllMoves = false;
	m_liftedTile = 0;
	m_puzzleMode = SWAP_BLANK;
	m_selectDelay = 0.0f;
	m_pPuzzleHint = 0;
}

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

void ITilePuzzle::Untrigger()
{
	ExitPuzzle();
}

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

bool ITilePuzzle::CanMove(ITileMesh* tile) const
{
	if (tile && tile != (ITileMesh*)m_tiles[m_blankTile])
	{

		int emptyRow = m_blankPos.m_row;
		int emptyCol = m_blankPos.m_col;
		int row = tile->m_pos.m_row;
		int col = tile->m_pos.m_col;

		if (emptyRow != row || emptyCol != col)
		{
			row = MAbs(row - emptyRow);
			col = MAbs(col - emptyCol);
			if (m_allowAllMoves)
			{
				return true;
			}


			if (row < 2 && col < 2)
				if ((row == 1) ^ (col == 1))
					return true;
		}
	}

	return false;
}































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



ITileMesh* ITilePuzzle::FindTileAt(int row, int col, TTileDirection dir) // NONMATCHING: register allocation and frame differ (18/73 words, 284 vs 292 bytes)
{
	int i = 0; while (i < m_tiles.Length())
	{
		ITileMesh* t = (ITileMesh*)m_tiles[i]; if (t->m_pos.m_row != row || t->m_pos.m_col != col)
			continue;


		if (m_puzzleMode != 0)
			return t;
		if (m_blankPos.m_row != t->m_pos.m_row || m_blankPos.m_col != t->m_pos.m_col)
			return t;
		if (dir == TILE_Up)
		{
			return FindTileAt(m_blankPos.m_row + 1, m_blankPos.m_col, TILE_Up);
		}
		if (dir == TILE_Down)
		{
			return FindTileAt(m_blankPos.m_row - 1, m_blankPos.m_col, TILE_Up);
		}
		if (dir == TILE_Left)
		{
			return FindTileAt(m_blankPos.m_row, m_blankPos.m_col + 1, TILE_Up);
		}
		if (dir == TILE_Right)
		{
			return FindTileAt(m_blankPos.m_row, m_blankPos.m_col - 1, TILE_Up);
		}




		i++; }
	return 0;
}









































































// UNWRITTEN: void ITilePuzzle::Prop_Serialize()
// {











// }
