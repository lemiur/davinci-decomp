#ifndef SHELLDATABASESCREEN_H
#define SHELLDATABASESCREEN_H

#include "ShellInventoryScreen.h"
#include "IVisualDatabaseManager.h"
class TDaVinciDatabaseTextWindow;
class TDaVinciDatabaseMainMenu;
class TDaVinciDatabaseSubMenu;







class TDaVinciDatabaseScreen : public TDaVinciDirectoryScreen
{
public:
	GUI_XML_NAME("DatabaseScreen")
	PROPERTY_RTTI(TDaVinciDatabaseScreen, TDaVinciDirectoryScreen)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void OnTransitionInCompleted();
	static TIDString m_sAutomaticOpenCategory;
	TDaVinciDatabaseScreen(TNewGui* pGui, TNewScreenItem* pParent);
	static void SetAutomaticOpenCategory(TIDString categoryName);
	static void ResetAutomaticOpenCategory();
	TNewScreenItem* m_pDatabaseContainer;
	TNewScreenItem* m_pRulerTop;
	TNewScreenItem* m_pRulerBottom;
	TDaVinciDatabaseMainMenu* m_pMainMenu;
	TDaVinciDatabaseSubMenu* m_pSubMenu;
	TDaVinciDatabaseTextWindow* m_pTextWindow;
	float m_currentOffset;
	float m_targetOffset;
	float m_startOffset;
	float m_movementElapsed;
	float m_rulerCurrentOffset;
	float m_rulerTargetOffset;
	float m_rulerStartOffset;
	float m_rulerMovementElapsed;
	static bool m_sbAutomaticClose;
};




















class TDaVinciDatabaseCell : public TDaVinciDirectoryCell
{
public:
	GUI_XML_NAME("DatabaseCell")
	PROPERTY_RTTI(TDaVinciDatabaseCell, TDaVinciDirectoryCell)
	virtual void Init();
	virtual void Render();
	virtual void XML_Serialize(TXMLPropertyFormatter& f);
	virtual void Reset();
	TDaVinciDatabaseCell(TNewGui* pGui, TNewScreenItem* pParent);
	localization::TTextModified m_modifiedText;
	TTextScreenItem* m_pTextItem;
	TNewScreenItem* m_pGlowStreak;
	float m_maxTextLength;
};








class TDaVinciDatabaseMenu : public TDaVinciDirectoryMenu
{
public:
	PROPERTY_RTTI(TDaVinciDatabaseMenu, TDaVinciDirectoryMenu)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual int GetListLength() const;
	virtual void PopulateCells();
	virtual void StartMovingDownward();
	virtual void StartMovingUpward();
	virtual void OnStoppedMoving();
	virtual void SetMiddleCellColor(int colorID);
	TDaVinciDatabaseMenu(TNewGui* pGui, TNewScreenItem* pParent)
		: TDaVinciDirectoryMenu(pGui, pParent), m_bAlphabetize(true), m_bColorizeUnviewedCategories(false) {}
	void SetDataTable(TIDString tableName);
	TArray<TDaVinciDatabaseCategory> m_dCategories;
	TDaVinciDatabaseScreen* m_pScreen;
	bool m_bAlphabetize;
	bool m_bColorizeUnviewedCategories;
};











class TDaVinciDatabaseMainMenu : public TDaVinciDatabaseMenu
{
public:
	GUI_XML_NAME("DatabaseMainMenu")
	PROPERTY_RTTI(TDaVinciDatabaseMainMenu, TDaVinciDatabaseMenu)
	virtual void Init();
	virtual void InitInLevel();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnScreenSetFocus();
	TDaVinciDatabaseMainMenu(TNewGui* pGui, TNewScreenItem* pParent);
	void ActivateSubMenu();
	TDaVinciDatabaseSubMenu* m_pSubMenu;
	TNewScreenItem* m_pRulerTop;
	TNewScreenItem* m_pRulerBottom;
};







class TDaVinciDatabaseSubMenu : public TDaVinciDatabaseMenu
{
public:
	GUI_XML_NAME("DatabaseSubMenu")
	PROPERTY_RTTI(TDaVinciDatabaseSubMenu, TDaVinciDatabaseMenu)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnScreenSetFocus();
	virtual void SetRunTimeAlpha(float alpha);
	virtual void OnHelperFinished(TScreenItemHelper* pHelper);
	TDaVinciDatabaseSubMenu(TNewGui* pGui, TNewScreenItem* pParent);
	void Activate(TIDString tableName);
	void ActivateTextWindow(TDaVinciDatabaseCategory selectedCategory);
	void SwitchCategory(TIDString categoryName);
	TDaVinciDatabaseMainMenu* m_pMainMenu;
	TDaVinciDatabaseTextWindow* m_pTextWindow;
	TNewScreenItem* m_pRulerTop;
	TNewScreenItem* m_pRulerBottom;
	bool m_bDeactivating;
};











class TDaVinciDatabaseLinkMenu : public TDaVinciDirectoryMenu
{
public:
	GUI_XML_NAME("DatabaseLinkMenu")
	PROPERTY_RTTI(TDaVinciDatabaseLinkMenu, TDaVinciDirectoryMenu)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void OnScreenSetFocus();
	TDaVinciDatabaseLinkMenu(TNewGui* pGui, TNewScreenItem* pParent);
	void Activate(TDaVinciDatabaseCategory selectedCategory);
	TDaVinciDatabaseTextWindow* m_pTextWindow;
	TArray<TIDString> m_dLinks;



	virtual int GetListLength() const { return m_dLinks.Length(); }
	virtual void PopulateCells();
	virtual void StartMovingDownward();
	virtual void StartMovingUpward();
	virtual void OnStoppedMoving();
	virtual void SetMiddleCellColor(int colorID);
};



class TDaVinciDatabaseLineWrappedText : public TLineWrappedTextScreenItem
{
public:
	GUI_XML_NAME("DatabaseLineWrappedText")
	PROPERTY_RTTI(TDaVinciDatabaseLineWrappedText, TLineWrappedTextScreenItem)
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	TDaVinciDatabaseLineWrappedText(TNewGui* pGui, TNewScreenItem* pParent);
	static void OnLineBreak(const unsigned char*, unsigned short&, TRGBA&, const TRectangle&, int& newCursorX, int&, unsigned char nLineHeight, int lineNumber, bool bMeasureOnly, void*);
	TTextureScreenItem* m_pPageUpArrow;
	TTextureScreenItem* m_pPageDownArrow;
	TTextureScreenItem* m_pWindowTexture;
	float m_pulseElapsed;
	static int m_imbeddedTextureHeight;
	static int m_imbeddedTextureWidth;
};











class TDaVinciDatabaseTextWindow : public TNewScreenItem
{
public:
	void SetBarTextureIndex(unsigned short index);
	GUI_XML_NAME("DatabaseTextWindow")
	PROPERTY_RTTI(TDaVinciDatabaseTextWindow, TNewScreenItem)
	virtual void Init();
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual void OnRemoveFocus();
	virtual void OnScreenSetFocus();
	virtual void SetRunTimeAlpha(float alpha);
	virtual void OnHelperFinished(TScreenItemHelper* pHelper);
	TDaVinciDatabaseTextWindow(TNewGui* pGui, TNewScreenItem* pParent);
	void SetCurrentCategory(TDaVinciDatabaseCategory selectedCategory);
	void SwitchCategory(TDaVinciDatabaseCategory selectedCategory);
	void Activate(TDaVinciDatabaseCategory selectedCategory);
	TDaVinciDatabaseSubMenu* m_pSubMenu;
	TDaVinciDatabaseScreen* m_pScreen;
	TDaVinciDatabaseLinkMenu* m_pLinkMenu;
	TDaVinciDatabaseLineWrappedText* m_pLineWrappedText;
	TTextScreenItem* m_pWindowTitle;
	TTextureScreenItem* m_pTopLeftBar;
	TTextureScreenItem* m_pBottomLeftBar;
	TTextureScreenItem* m_pTopBar;
	TTextureScreenItem* m_pBottomBar;
	TTextureScreenItem* m_pTopRightBar;
	TTextureScreenItem* m_pBottomRightBar;
	TTextureScreenItem* m_pWindowTexture;
	TNewTexture* m_pCachedTexture;
	TDaVinciDatabaseCategory m_selectedCategory;
	localization::TTextModified m_modifiedText;
	bool m_bDeactivating;
};

#endif // SHELLDATABASESCREEN_H
