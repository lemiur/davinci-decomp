#ifndef ITILEPUZZLE_H
#define ITILEPUZZLE_H
#include "IStatic.h"
#include "StdDynArray.h"
#include "StdRandomSequence.h"
#include "Types_Instance.h"
#include "StdMathMatrix.h"
#include "StdString.h"
class IPuzzleHint;
// Names reconstructed: the debug info records no definition for these unit-local helper types.
struct TilePosition { int row; int col; };
enum TTileDirection { TILE_DOWN = 0, TILE_UP = 1, TILE_RIGHT = 2, TILE_LEFT = 3 };
enum TilePuzzleMode { TILE_PUZZLE_MODE_NONE = 0 };


















class ITileMesh : public IStatic
{
public:
	PROPERTY_RTTI(ITileMesh, IStatic) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	TilePosition m_pos; // +0x3f0
	int m_index; // +0x3f8
	int m_solvedIndex; // +0x3fc
	bool m_isBlank; // +0x400
	bool m_isSolved; // +0x401
	bool m_isSelected; // +0x402
	bool m_requiresSolution; // +0x403
	TMatrix4 m_worldMatrix; // +0x410
	TMatrix4 m_startMatrix; // +0x450
	TMatrix4 m_solvedMatrix; // +0x490
	float m_time; // +0x4d0
	float m_duration; // +0x4d4
	TVector m_startPos; // +0x4e0
	TVector m_endPos; // +0x4f0
	bool Update(float deltaTime);
	ITileMesh();
};










class ITilePuzzle : public IEntity
{
public:
	PROPERTY_RTTI(ITilePuzzle, IEntity) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void Untrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void InitInLevel();
	TArray<ITileMesh*> m_tiles; // +0x1e0
	IObject* m_cameraControl; // +0x1ec
	IObject* m_triggerOnComplete; // +0x1f0
	IObject* m_triggerOnExit; // +0x1f4
	IPuzzleHint* m_pPuzzleHint; // +0x1f8
	bool m_isActive; // +0x1fc
	bool m_allowAllMoves; // +0x1fd
	int m_rows; // +0x200
	int m_swaps; // +0x204
	int m_cols; // +0x208
	TilePosition m_blankPos; // +0x20c
	int m_blankTile; // +0x214
	int m_totalTiles; // +0x218
	TTileDirection m_direction; // +0x21c
	TRandomSequence m_rand; // +0x220
	bool m_moving; // +0xbe8
	float m_selectDelay; // +0xbec
	ITileMesh* m_liftedTile; // +0xbf0
	TilePuzzleMode m_puzzleMode; // +0xbf4
	TSound m_soundSlideTile1; // +0xbf8
	TSound m_soundSlideTile2; // +0xc58
	TSound m_soundSlideTile3; // +0xcb8
	TSound m_soundSlideTile4; // +0xd18
	ITileMesh* FindTileAt(int row, int col, TTileDirection dir);
	void SwapMulTiles(ITileMesh* swapTile1, ITileMesh* swapTile2, bool interpolate);
	void SwapTiles(ITileMesh* swapTile, bool interpolate);
	bool CanMove(ITileMesh* tile) const;
	void ExitPuzzle();
	ITilePuzzle();
};

#endif // ITILEPUZZLE_H
