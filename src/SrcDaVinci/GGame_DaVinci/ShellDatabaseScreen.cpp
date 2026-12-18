#include "ShellDatabaseScreen.h"
#include "TXMLPropertyFormatter.h"
TIDString TDaVinciDatabaseScreen::m_sAutomaticOpenCategory;
int TDaVinciDatabaseLineWrappedText::m_imbeddedTextureHeight;
int TDaVinciDatabaseLineWrappedText::m_imbeddedTextureWidth;
bool TDaVinciDatabaseScreen::m_sbAutomaticClose;
















TDaVinciDatabaseScreen::TDaVinciDatabaseScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDirectoryScreen(pGui, pParent), m_currentOffset(0.0f), m_targetOffset(0.0f),
	  m_startOffset(0.0f), m_movementElapsed(0.0f), m_rulerCurrentOffset(0.0f),
	  m_rulerTargetOffset(0.0f), m_rulerStartOffset(0.0f), m_rulerMovementElapsed(0.0f)
{

}

void TDaVinciDatabaseScreen::Init()
{
	TDaVinciDirectoryScreen::Init();

	AddScreenItemToFade(TIDStringLiteral("HeaderLeftArrow"));
	AddScreenItemToFade(TIDStringLiteral("HeaderRightArrow"));
	AddScreenItemToFade(TIDStringLiteral("HeaderLeftLine"));
	AddScreenItemToFade(TIDStringLiteral("HeaderRightLine"));
	AddScreenItemToFade(TIDStringLiteral("HeaderSymbol"));
	AddScreenItemToFade(TIDStringLiteral("HeaderSymbolBackground"));

	TNewScreenItem* pScreenContainer = GetParentGui()->FindItem(TIDStringLiteral("DatabaseContainer"));
	m_pScreenContainer = pScreenContainer;

	m_pDatabaseContainer = pScreenContainer;

	m_pRulerBottom = GetParentGui()->FindItem(TIDStringLiteral("RulerFrontTop"));
	m_pRulerTop = GetParentGui()->FindItem(TIDStringLiteral("RulerFrontBottom"));

	m_pMainMenu = rtti_cast<TDaVinciDatabaseMainMenu>(GetParentGui()->FindItem(TIDStringLiteral("MainMenu")));
	m_pSubMenu = rtti_cast<TDaVinciDatabaseSubMenu>(GetParentGui()->FindItem(TIDStringLiteral("SubMenu")));
	m_pTextWindow = rtti_cast<TDaVinciDatabaseTextWindow>(GetParentGui()->FindItem(TIDStringLiteral("DatabaseTextWindow")));
}

// UNWRITTEN: void TDaVinciDatabaseScreen::OnTransitionInCompleted()
// {
//   TIDString tableName;
//   TDaVinciDatabaseCategory category;




























// }

// UNWRITTEN: void TDaVinciDatabaseScreen::Tick(float elapsed)
// {
//   float t;
//   float lastT;
//   float offset;
//   float offset;











































// }















// UNWRITTEN: /* static */ void TDaVinciDatabaseScreen::SetAutomaticOpenCategory(TIDString categoryName)
// {
//   TDaVinciDatabaseCategory category;













// }

void TDaVinciDatabaseScreen::ResetAutomaticOpenCategory()
{
	m_sAutomaticOpenCategory = TIDStringLiteral("");
}








TDaVinciDatabaseCell::TDaVinciDatabaseCell(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDirectoryCell(pGui, pParent), m_maxTextLength(20.0f)
{


}

void TDaVinciDatabaseCell::Init()
{
	TDaVinciDirectoryCell::Init();

	m_pTextItem = rtti_cast<TTextScreenItem>(FindChild(TIDStringLiteral("CellText")));
	m_pGlowStreak = FindChild(TIDStringLiteral("GlowStreak"));

	if (m_pGlowStreak)
		m_pGlowStreak->SetVisible(false);
}

// UNWRITTEN: void TDaVinciDatabaseCell::Render()
// {

































// }

























void TDaVinciDatabaseCell::Reset()
{
	if (m_pTextItem)
		m_pTextItem->m_text = 0;
}

void TDaVinciDatabaseCell::XML_Serialize(TXMLPropertyFormatter& f)
{
	TDaVinciDirectoryCell::XML_Serialize(f);
	f.XML_Attr("MaxTextLength", m_maxTextLength);
}










void TDaVinciDatabaseMenu::Init()
{
	TDaVinciDirectoryMenu::Init();
	m_pScreen = rtti_cast<TDaVinciDatabaseScreen>(GetParentGui()->m_pScreen);
}

void TDaVinciDatabaseMenu::OnSetFocus()
{
	TDaVinciDirectoryMenu::OnSetFocus();
	SetMiddleCellColor(8);
}
























// UNWRITTEN: void TDaVinciDatabaseMenu::PopulateCells()
// {
//   int totalCells;
//   int indexOfMiddleCell;
//   int i;
//   int inventoryIndex;



















// }

// UNWRITTEN: void TDaVinciDatabaseMenu::SetMiddleCellColor(int colorID)
// {
//   int indexOfMiddleCell;







// }

void TDaVinciDatabaseMenu::StartMovingDownward()
{
	TDaVinciDirectoryMenu::StartMovingDownward();
	SetMiddleCellColor(7);
}

void TDaVinciDatabaseMenu::StartMovingUpward()
{
	TDaVinciDirectoryMenu::StartMovingUpward();
	SetMiddleCellColor(7);
}

void TDaVinciDatabaseMenu::OnStoppedMoving()
{
	TDaVinciDirectoryMenu::OnStoppedMoving();
	SetMiddleCellColor(8);
}




int TDaVinciDatabaseMenu::GetListLength() const { return m_dCategories.Length(); }

// UNWRITTEN: void AlphabetizeBubbleSort(TArray<TDaVinciDatabaseCategory>& dCategories)
// {
//   int length;
//   int i;
//   int j;
//   char* firstString;
//   TDaVinciDatabaseCategory temp;













// }

// UNWRITTEN: void AlphabetizeBubbleSort(TArray<TIDString>& dCategories)
// {
//   int length;
//   int i;
//   int j;
//   TDaVinciDatabaseCategory firstCategory;
//   TDaVinciDatabaseCategory secondCategory;
//   char* firstString;


















// }

// UNWRITTEN: void TDaVinciDatabaseMenu::SetDataTable(TIDString tableName)
// {
//   TDaVinciDatabaseTable dataTable;











// }

bool TDaVinciDatabaseMenu::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
{
	if (TDaVinciDatabaseScreen::m_sbAutomaticClose == true)
		return true;

	if (TDaVinciDirectoryMenu::ProcessInput(command, inputStream) == true)
		return true;

	return false;
}















TDaVinciDatabaseMainMenu::TDaVinciDatabaseMainMenu(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDatabaseMenu(pGui, pParent)
{

}

void TDaVinciDatabaseMainMenu::Init()
{
	m_bAlphabetize = false;

	TDaVinciDatabaseMenu::Init();
	m_pSubMenu = rtti_cast<TDaVinciDatabaseSubMenu>(GetParentGui()->FindItem(TIDStringLiteral("SubMenu")));

	m_pRulerTop = GetParentGui()->FindItem(TIDStringLiteral("MainMenuRulerFrontTop"));
	m_pRulerBottom = GetParentGui()->FindItem(TIDStringLiteral("MainMenuRulerFrontBottom"));
}

void TDaVinciDatabaseMainMenu::InitInLevel()
{

	SetDataTable(TIDStringLiteral("MainMenuTable"));
}

// UNWRITTEN: void TDaVinciDatabaseMainMenu::OnSetFocus()
// {






// }

void TDaVinciDatabaseMainMenu::OnScreenSetFocus()
{
	TDaVinciDirectoryMenu::OnScreenSetFocus();
	GetManager()->PlaySound(2, false);
}

// UNWRITTEN: void TDaVinciDatabaseMainMenu::ActivateSubMenu()
// {









// }












// UNWRITTEN: unsigned char TDaVinciDatabaseMainMenu::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {























// }



TDaVinciDatabaseSubMenu::TDaVinciDatabaseSubMenu(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDatabaseMenu(pGui, pParent), m_bDeactivating(false)
{


}

void TDaVinciDatabaseSubMenu::Init()
{
	TDaVinciDatabaseMenu::Init();

	m_pMainMenu = rtti_cast<TDaVinciDatabaseMainMenu>(GetParentGui()->FindItem(TIDStringLiteral("MainMenu")));
	m_pTextWindow = rtti_cast<TDaVinciDatabaseTextWindow>(GetParentGui()->FindItem(TIDStringLiteral("DatabaseTextWindow")));
	m_pSelectedFrame = FindChild(TIDStringLiteral("SelectedFrame"));
	m_pSelectedFrameGlow = FindChild(TIDStringLiteral("SelectedFrameGlow"));

	m_pRulerTop = GetParentGui()->FindItem(TIDStringLiteral("SubMenuRulerFrontTop"));
	m_pRulerBottom = GetParentGui()->FindItem(TIDStringLiteral("SubMenuRulerFrontBottom"));

	m_bColorizeUnviewedCategories = true;
}



void TDaVinciDatabaseSubMenu::OnScreenSetFocus() { SetChildrenVisible(false); }


// UNWRITTEN: void TDaVinciDatabaseSubMenu::OnSetFocus()
// {






// }




















// UNWRITTEN: void TDaVinciDatabaseSubMenu::OnHelperFinished(TScreenItemHelper* pHelper)
// {









// }

void TDaVinciDatabaseSubMenu::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);
	SetChildrenAlpha(alpha);
}

// UNWRITTEN: void TDaVinciDatabaseSubMenu::Activate(TIDString tableName)
// {




















// }















// UNWRITTEN: void TDaVinciDatabaseSubMenu::ActivateTextWindow(TDaVinciDatabaseCategory selectedCategory)
// {









// }

// UNWRITTEN: unsigned char TDaVinciDatabaseSubMenu::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {

































// }

// UNWRITTEN: void TDaVinciDatabaseSubMenu::SwitchCategory(TIDString categoryName)
// {
//   TIDString tableName;









// }



TDaVinciDatabaseLinkMenu::TDaVinciDatabaseLinkMenu(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDirectoryMenu(pGui, pParent)
{

}

void TDaVinciDatabaseLinkMenu::Init()
{
	TDaVinciDirectoryMenu::Init();
	m_pTextWindow = rtti_cast<TDaVinciDatabaseTextWindow>(GetParentGui()->FindItem(TIDStringLiteral("DatabaseTextWindow")));
	m_pSelectedFrame = FindChild(TIDStringLiteral("SelectedFrame"));
	m_pSelectedFrameGlow = FindChild(TIDStringLiteral("SelectedFrameGlow"));
}

void TDaVinciDatabaseLinkMenu::OnScreenSetFocus()
{
	TDaVinciDirectoryMenu::OnScreenSetFocus();
	SetChildrenVisible(false);
}

void TDaVinciDatabaseLinkMenu::OnSetFocus()
{
	TDaVinciDirectoryMenu::OnSetFocus();
	SetMiddleCellColor(8);

	if (m_pSelectedFrame)
		m_pSelectedFrame->SetVisible(true);
	if (m_pSelectedFrameGlow)
		m_pSelectedFrameGlow->SetVisible(true);
}

void TDaVinciDatabaseLinkMenu::OnRemoveFocus()
{
	TDaVinciDirectoryMenu::OnRemoveFocus();
	SetMiddleCellColor(7);

	if (m_pSelectedFrame)
		m_pSelectedFrame->SetVisible(false);
	if (m_pSelectedFrameGlow)
		m_pSelectedFrameGlow->SetVisible(false);

}

void TDaVinciDatabaseLinkMenu::SetMiddleCellColor(int colorID)
{
	int indexOfMiddleCell = GetIndexOfMiddleCell();

	TDaVinciDatabaseCell* pCell = rtti_cast<TDaVinciDatabaseCell>(m_dCellList[indexOfMiddleCell]);

	if (pCell)
		if (pCell->m_pTextItem) pCell->m_pTextItem->SetColorID(colorID);
}

void TDaVinciDatabaseLinkMenu::StartMovingDownward()
{
	TDaVinciDirectoryMenu::StartMovingDownward();
	SetMiddleCellColor(7);
}

void TDaVinciDatabaseLinkMenu::StartMovingUpward()
{
	TDaVinciDirectoryMenu::StartMovingUpward();
	SetMiddleCellColor(7);
}

void TDaVinciDatabaseLinkMenu::OnStoppedMoving()
{
	TDaVinciDirectoryMenu::OnStoppedMoving();
	SetMiddleCellColor(8);
}

// UNWRITTEN: unsigned char TDaVinciDatabaseLinkMenu::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TDaVinciDatabaseCategory lastCategory;
//   TDaVinciDatabaseCategory category;
//   int i;



























































// }

// UNWRITTEN: void TDaVinciDatabaseLinkMenu::Activate(TDaVinciDatabaseCategory selectedCategory)
// {












// }

// UNWRITTEN: void TDaVinciDatabaseLinkMenu::PopulateCells()
// {
//   int totalCells;
//   int indexOfMiddleCell;
//   int i;
//   int inventoryIndex;
//   TDaVinciDatabaseCategory category;
















// }








TDaVinciDatabaseLineWrappedText::TDaVinciDatabaseLineWrappedText(TNewGui* pGui, TNewScreenItem* pParent)
	: TLineWrappedTextScreenItem(pGui, pParent), m_pulseElapsed(0.0f)
{


}

void TDaVinciDatabaseLineWrappedText::Init()
{


	m_pPageUpArrow = rtti_cast<TTextureScreenItem>(GetParentGui()->FindItem(TIDStringLiteral("PageUpArrow")));
	m_pPageDownArrow = rtti_cast<TTextureScreenItem>(GetParentGui()->FindItem(TIDStringLiteral("PageDownArrow")));

	m_pWindowTexture = rtti_cast<TTextureScreenItem>(GetParentGui()->FindItem(TIDStringLiteral("WindowTexture")));

	m_pLineBreakCallback = OnLineBreak;
}















































void TDaVinciDatabaseLineWrappedText::OnLineBreak(const unsigned char*, unsigned short&, TRGBA&, const TRectangle&, int& newCursorX, int&, unsigned char nLineHeight, int lineNumber, bool bMeasureOnly, void*)
{
	if (bMeasureOnly == true && lineNumber * nLineHeight < m_imbeddedTextureHeight)
	{
		newCursorX += m_imbeddedTextureWidth + 13;
	}
}

void TDaVinciDatabaseLineWrappedText::Tick(float elapsed)
{
	TNewScreenItem::Tick(elapsed);
	float alpha;
	m_pulseElapsed += elapsed;
	alpha = m_runTimeAlpha;

	if (m_pParentScreenItem->IsFocus() == true)
		alpha *= 0.5f * (0.5f + 0.5f * (1.0f + Vu0Cosine(m_pulseElapsed * 8.0f)));

	if (m_pPageUpArrow && m_pPageUpArrow->m_textureIndex > 0)
		m_pPageUpArrow->SetRunTimeAlpha(alpha);

	if (m_pPageDownArrow && m_pPageDownArrow->m_textureIndex > 0)
		m_pPageDownArrow->SetRunTimeAlpha(alpha);
}

// UNWRITTEN: void TDaVinciDatabaseLineWrappedText::Render()
// {
//   TRGBA color;
//   TVector2 location;
//   TRGBA dropShadowColor;
//   int leftMargin;
//   int topMargin;
//   int i;
//   int originalLeftMargin;
//   int originalTopMargin;



































// }



TDaVinciDatabaseTextWindow::TDaVinciDatabaseTextWindow(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_pCachedTexture(0), m_bDeactivating(false)
{


}

// UNWRITTEN: void TDaVinciDatabaseTextWindow::Init()
// {

















// }




void TDaVinciDatabaseTextWindow::OnScreenSetFocus() { SetChildrenVisible(false); }


// UNWRITTEN: void TDaVinciDatabaseTextWindow::SetCurrentCategory(TDaVinciDatabaseCategory selectedCategory)
// {
//   int textureHeight;
//   int textureWidth;
//   void* pTexture;































// }






















// UNWRITTEN: void TDaVinciDatabaseTextWindow::SetRunTimeAlpha(float alpha)
// {




// }


















// UNWRITTEN: void TDaVinciDatabaseTextWindow::SwitchCategory(TDaVinciDatabaseCategory selectedCategory)
// {

// }


























// UNWRITTEN: void TDaVinciDatabaseTextWindow::OnHelperFinished(TScreenItemHelper* pHelper)
// {









// }

// UNWRITTEN: void TDaVinciDatabaseTextWindow::Activate(TDaVinciDatabaseCategory selectedCategory)
// {














// }

inline void TDaVinciDatabaseTextWindow::SetBarTextureIndex(unsigned short index)
{
	if (m_pTopBar)
		m_pTopBar->SetTextureIndex(index);
	if (m_pBottomBar)
		m_pBottomBar->SetTextureIndex(index);
	if (m_pTopLeftBar)
		m_pTopLeftBar->SetTextureIndex(index);
	if (m_pBottomLeftBar)
		m_pBottomLeftBar->SetTextureIndex(index);
	if (m_pTopRightBar)
		m_pTopRightBar->SetTextureIndex(index);
	if (m_pBottomRightBar)
		m_pBottomRightBar->SetTextureIndex(index);
}







void TDaVinciDatabaseTextWindow::OnSetFocus()
{

	SetBarTextureIndex(1);
}

void TDaVinciDatabaseTextWindow::OnRemoveFocus()
{

	SetBarTextureIndex(0);
}

// UNWRITTEN: unsigned char TDaVinciDatabaseTextWindow::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {


























































// }
