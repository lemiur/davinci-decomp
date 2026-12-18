#ifndef SHELLINVENTORYSCREEN_H
#define SHELLINVENTORYSCREEN_H

#include "ShellCommonScreenItems.h"
class IPickupDaVinci;
class TLightDescriptor;



class TDaVinciDirectoryScreen : public TGuiScreen
{
public:
	PROPERTY_RTTI(TDaVinciDirectoryScreen, TGuiScreen)
	virtual void Init();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void TransitionTick(float elapsed);
	virtual void StartTransitionIn();
	virtual void StartTransitionOut(TIDString nextScreen);
	virtual void OnTransitionInCompleted();
	virtual void OnTransitionOutCompleted();
	TDaVinciDirectoryScreen(TNewGui* pGui, TNewScreenItem* pParent);
	void AddScreenItemToFade(TIDString screenItem);
	TArray<TNewScreenItem*> m_dScreenItemsToFade;
	TNewScreenItem* m_pScreenContainer;
	TTextureScreenItem* m_pSelectedFramePointer;
	float m_initialScreenOffset;
};









class TDaVinciInventoryScreen : public TDaVinciDirectoryScreen
{
public:
	GUI_XML_NAME("InventoryScreen")
	PROPERTY_RTTI(TDaVinciInventoryScreen, TDaVinciDirectoryScreen)
	virtual void Init();
	virtual void StartTransitionIn();
	virtual void StartTransitionOut(TIDString nextScreen);
	TDaVinciInventoryScreen(TNewGui* pGui, TNewScreenItem* pParent);
};

class TDaVinciDirectoryCell : public TTextureScreenItem
{
public:
	PROPERTY_RTTI(TDaVinciDirectoryCell, TTextureScreenItem)
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void GetColorCoordinates(TGuiColorCoordinates& colorCoordinates) const;
	virtual void GetTextureCoordinates(TGuiTextureCoordinates& textureCoordinates) const;
	TDaVinciDirectoryCell(TNewGui* pGui, TNewScreenItem* pParent);

	virtual void Reset() { }
	float GetAlphaFromCoordinates() const;
	float m_skewMultiplier;
	float m_movementOffset;
	float m_movementTime;
};










class TDaVinciInventoryCell : public TDaVinciDirectoryCell
{
public:
	GUI_XML_NAME("InventoryCell")
	PROPERTY_RTTI(TDaVinciInventoryCell, TDaVinciDirectoryCell)
	virtual void Init();
	virtual void Render();
	virtual float GetWidth() const;
	virtual float GetHeight() const;
	virtual void GetColorCoordinates(TGuiColorCoordinates& colorCoordinates) const;
	virtual void GetTextureCoordinates(TGuiTextureCoordinates& textureCoordinates) const;
	virtual void Reset();
	TDaVinciInventoryCell(TNewGui* pGui, TNewScreenItem* pParent);
	void* m_pInventoryTexture;
	TNewScreenItem* m_pSelectedFrameGlow;
	bool m_bInventoryTextureRenderMode;
};









class TDaVinciDirectoryMenu : public TNewScreenItem
{
public:
	PROPERTY_RTTI(TDaVinciDirectoryMenu, TNewScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void OnScreenSetFocus();
	TDaVinciDirectoryMenu(TNewGui* pGui, TNewScreenItem* pParent);

	virtual int GetListLength() const { return 0; }
	void InitializeCells();
	void AdjustCells(float elapsed);

	virtual void PopulateCells() { }
	virtual void ResetCells();
	virtual void StartMovingDownward();
	virtual void StartMovingUpward();
	virtual void OnStoppedMoving();
	int GetIndexOfMiddleCell() const;
	TArray<TDaVinciDirectoryCell*> m_dCellList;
	int m_currentIndex;
	TNewScreenItem* m_pSelectedFrame;
	TNewScreenItem* m_pSelectedFrameGlow;
	float m_cellOffset;
	float m_pulseElapsed;
};







class TDaVinciInventoryMenu : public TDaVinciDirectoryMenu
{
public:
	GUI_XML_NAME("InventoryMenu")
	PROPERTY_RTTI(TDaVinciInventoryMenu, TDaVinciDirectoryMenu)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM);
	virtual void OnScreenSetFocus();
	virtual void OnScreenRemoveFocus();
	TDaVinciInventoryMenu(TNewGui* pGui, TNewScreenItem* pParent);
	void PopulateInventory();
	void UpdateSelectedItemName();
	void SetSubMenuVisible(bool bVisible);
	void ActivateCombineMode();
	void OnFinishedCombining();
	void CombineItems();
	void ActivateExamineModeMenu();
	void ActivateExamineMode();
	void ExamineModeOpeningTick();
	void ExamineModeTick();
	TArray<IPickupDaVinci*> m_dInventory;
	TArray<int> m_dInventoryRepeats;
	TNewScreenItem* m_pCombineModeContainer;
	TLineWrappedTextScreenItem* m_pSelectedItemName;
	TLineWrappedTextScreenItem* m_pCombineItemName;
	TAsciiTextScreenItem* m_pItemNumber;
	TDaVinciInventoryCell* m_pCombineCell;
	IPickupDaVinci* m_pActiveCombineItem;
	IPickupDaVinci* m_pResultOfCombine;
	void CloseSubMenu();
	virtual int GetListLength() const { return m_dInventory.Length(); }
	virtual void PopulateCells();
	virtual void StartMovingDownward();
	virtual void StartMovingUpward();
	TLightDescriptor* m_rightLight;
	TLightDescriptor* m_leftLight;
	float m_combineOffset;
	IPickupDaVinci* m_activeExamineItem;
	bool m_alreadyExamined;
	float m_examineAnimationTimer;
	float m_examineScale;
	float m_examineZoomLevel;
	TArray<TTextureScreenItem*> m_examineBorder;
};
inline void TDaVinciInventoryMenu::CloseSubMenu()
{
	SetSubMenuVisible(false);
	GetParentGui()->SetFocus(this);
}









































class TDaVinciInventorySelection : public TTextScreenItem
{
public:
	void TurnOn();
	void TurnOff();
	GUI_XML_NAME("InventorySelection")
	PROPERTY_RTTI(TDaVinciInventorySelection, TTextScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void SetVisible(bool visible);
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	TDaVinciInventorySelection(TNewGui* pGui, TNewScreenItem* pParent);
	void OnSelectedCombine();
	TTextureScreenItem* m_pFrame;
	float m_pulseElapsed;
	float m_turnOnAlpha;
	int m_eSelectionType; // SelectionType
	bool m_bTurnedOn;
};
inline void TDaVinciInventorySelection::TurnOn()
{
	SetVisible(true);
	m_bTurnedOn = true;
	m_turnOnAlpha = 0.25f;
}

inline void TDaVinciInventorySelection::TurnOff()
{
	m_bTurnedOn = false;
}



class TDavinciDirectoryHeader : public TNewScreenItem
{
public:
	GUI_XML_NAME("DirectoryHeader")
	PROPERTY_RTTI(TDavinciDirectoryHeader, TNewScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	TDavinciDirectoryHeader(TNewGui* pGui, TNewScreenItem* pParent);
	TNewScreenItem* m_pLeftArrow;
	TNewScreenItem* m_pRightArrow;
	TTextureScreenItem* m_pLeftLine;
	TTextureScreenItem* m_pRightLine;
	float m_elapsedAnimatonTime;
	float m_maxAnimationTime;
	float m_maxAnimationOffset;
	bool m_bTriggered;
};







class TDaVinciHealthChalice : public TTextureScreenItem
{
public:
	GUI_XML_NAME("HealthChalice")
	PROPERTY_RTTI(TDaVinciHealthChalice, TTextureScreenItem)
	virtual void Init();
	virtual void Tick(float elapsed);
	TDaVinciHealthChalice(TNewGui* pGui, TNewScreenItem* pParent);
	TNewScreenItem* m_pHealthGlow;
};

class ITriggerInventoryClose : public ITrigger
{
public:
	GUI_DECLARE_SCRIPT(ITriggerInventoryClose, ITrigger)
	virtual void Trigger();
	ITriggerInventoryClose();
};

#endif // SHELLINVENTORYSCREEN_H
