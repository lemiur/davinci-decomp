#ifndef IM03STATUEPUZZLE_H
#define IM03STATUEPUZZLE_H
#include "IStatic.h"
#include "Types_Instance.h"
#include "StdMathMatrix.h"
#include "StdString.h"
#include "StdDynArray.h"
#include "ShellCommonScreenItems.h"
class IPuzzleHint;
enum StatueMode { OnTable, PickedUp }; // unit-local; names from the debug info (dvc type StatueMode)




class IStaticStatue : public IStatic
{
public:
	PROPERTY_RTTI(IStaticStatue, IStatic) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual void Tick(const TGTickParams& params);
	virtual void Render(const TGRenderParams& params);
	virtual void InitInLevel();
	unsigned char m_isSelected; // +0x3f0
	unsigned char m_isSolved; // +0x3f1
	unsigned char m_isPickedUp; // +0x3f2
	int m_solvedSlot; // +0x3f4
	TString m_statueName; // +0x3f8
	int m_solvePos; // +0x3fc
	int m_startPos; // +0x400
	int m_currentPos; // +0x404
	int m_currentSlot; // +0x408
	int m_index; // +0x40c
	unsigned char m_soundPlayed; // +0x410
	TSound m_soundStatueUse; // +0x414
	int m_nextPos; // +0x474
	float m_angle; // +0x478
	float m_rotTime; // +0x47c
	float m_startAngle; // +0x480
	float m_endAngle; // +0x484
	TMatrix4 m_worldMatrix; // +0x490
	TMatrix4 m_startMatrix; // +0x4d0
	TMatrix4 m_originalMatrix; // +0x510
	float m_currentAngle; // +0x550
	void RotateY(float angle);
	IStaticStatue();
};






class IStatueSlot : public IStatic
{
public:
	PROPERTY_RTTI(IStatueSlot, IStatic) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual void Render(const TGRenderParams& params);
	int m_index; // +0x3f0
	IStatueSlot();
};
class IM03StatuePuzzle : public IEntity {
public:
	PROPERTY_RTTI(IM03StatuePuzzle, IEntity) virtual bool IsEditorType() const { return true; }
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	IObject* m_cameraControl; // +0x1e0
	IObject* m_triggerOnComplete; // +0x1e4
	IPuzzleHint* m_pPuzzleHint; // +0x1e8
	TArray<IStaticStatue*> m_statueList; // +0x1ec evidence: IM03StatuePuzzle::UnTrigger indexes m_statueList[m_currentStatue] and writes ->m_isSelected, so elements are IStaticStatue*
	TArray<IStatueSlot*> m_slotList; // +0x1f8 evidence: PlaceStatueInSlot indexes m_slotList[m_currentSlot] and calls ->Mtx_GetWorld()
	TArray<IStaticStatue*> m_closestStatues; // +0x204 evidence: SortClosestStatues passes m_closestStatues[i] to IObject::Mtx_GetWorld()
	TArray<IStatueSlot*> m_closestSlots; // +0x210 evidence: SortClosestSlots passes m_closestSlots[i] to IObject::Mtx_GetWorld()
	unsigned char m_buttonThroughTextActive; // +0x21c
	unsigned char m_isActive; // +0x21d
	int m_currentStatue; // +0x220
	int m_currentSlot; // +0x224
	float m_delayTime; // +0x228
	unsigned char m_moveStatueRight; // +0x22c
	unsigned char m_startStatueCountdown; // +0x22d
	unsigned char m_isStatueActive; // +0x22e
	StatueMode m_statueMode; // +0x230
	TTextScreenItem* m_statueName; // +0x234
	TButtonPrompt* m_selectText; // +0x238
	TButtonPrompt* m_actionText; // +0x23c
	unsigned char IsPuzzleSolved();
	void PlaceStatueInSlot(int slotNumber);
	void SortClosestStatues(TVector2 current);
	void SortClosestSlots(TVector2 current);
	IM03StatuePuzzle();
};

// Defined in TDaVinciGameOptions.cpp; the puzzle completion query invokes the game-options auto-solve helper.
unsigned char AutoSolvePuzzle();

#endif // IM03STATUEPUZZLE_H
