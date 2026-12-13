#ifndef IGRIDPUZZLE_H
#define IGRIDPUZZLE_H
#include "IEntity.h"
#include "ShellCommonScreenItems.h"
#include "StdString.h"
#include "StdDynArray.h"
class IPuzzleHint;

















class IGridPuzzle : public IEntity
{
public:
	PROPERTY_RTTI(IGridPuzzle, IEntity) virtual bool IsEditorType() const { return true; }
	virtual ~IGridPuzzle();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Prop_Serialize();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void InitInLevel();
	virtual bool SerializeSaveGame(TArchive& archive);
	unsigned char m_active; // +0x1e0
	IObject* m_topTrigger; // +0x1e4
	IObject* m_bottomTrigger; // +0x1e8
	TTextureScreenItem* m_highlight; // +0x1ec
	TAsciiTextScreenItem* m_textPrompt; // +0x1f0
	TArray<int> m_letterGrid; // +0x1f4 DWARF: element type not recorded
	TAsciiTextureCombo* m_promptItem[7]; // +0x200
	TString m_prompt; // +0x21c
	TString m_solutionText; // +0x220
	TIDString m_gridTextString; // +0x224
	int m_currentIndex; // +0x228
	int m_ticks; // +0x22c
	float m_elasped; // +0x230
	IObject* m_triggerOnComplete; // +0x234
	IPuzzleHint* m_pPuzzleHint; // +0x238
	unsigned char m_bTopTriggered; // +0x23c
	unsigned char m_bBottomTriggered; // +0x23d
	int SelectKey();
	void LoadGridText();
	IGridPuzzle();
};

#endif // IGRIDPUZZLE_H
