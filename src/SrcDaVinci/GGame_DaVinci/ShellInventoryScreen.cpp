#include "ShellInventoryScreen.h"
#include "InstanceManager.h"
#include "IDaVinciGameShell.h"
#include "TXMLPropertyFormatter.h"














TDaVinciDirectoryScreen::TDaVinciDirectoryScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TGuiScreen(pGui, pParent), m_pScreenContainer(0), m_pSelectedFramePointer(0),
	  m_initialScreenOffset(0.0f)
{

}

// UNWRITTEN: void TDaVinciDirectoryScreen::Init()
// {











// }

void TDaVinciDirectoryScreen::AddScreenItemToFade(TIDString screenItem)
{
	TNewScreenItem* pScreenItem = GetParentGui()->FindItem(screenItem);

	if (pScreenItem)
		m_dScreenItemsToFade.Add(pScreenItem);
}

// UNWRITTEN: void TDaVinciDirectoryScreen::StartTransitionIn()
// {
//   int i;










// }

void TDaVinciDirectoryScreen::StartTransitionOut(TIDString nextScreen)
{
	TGuiScreen::StartTransitionOut(nextScreen);

	if (m_pSelectedFramePointer)
		m_pSelectedFramePointer->SetTextureIndex(0);
}

void TDaVinciDirectoryScreen::OnTransitionInCompleted()
{
	TGuiScreen::OnTransitionInCompleted();

	if (m_pSelectedFramePointer)
		m_pSelectedFramePointer->SetTextureIndex(1);

	if (m_pScreenContainer)
		m_pScreenContainer->m_horizontalOffset = 0.0f;

	for (int i = 0; i < m_dScreenItemsToFade.Length(); ++i)
		m_dScreenItemsToFade[i]->SetRunTimeAlpha(1.0f);
}




void TDaVinciDirectoryScreen::OnTransitionOutCompleted() { }

// UNWRITTEN: void TDaVinciDirectoryScreen::TransitionTick(float elapsed)
// {
//   float percentage;
//   float offset;
//   float alpha;
//   int i;





















// }

void TDaVinciDirectoryScreen::XML_Serialize(TXMLPropertyFormatter& f)
{
	TGuiScreen::XML_Serialize(f);

	f.XML_Attr("InitialOffset", m_initialScreenOffset);
}



TDaVinciInventoryScreen::TDaVinciInventoryScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDirectoryScreen(pGui, pParent)
{

}

void TDaVinciInventoryScreen::Init()
{
	TDaVinciDirectoryScreen::Init();

	TNewScreenItem* pScreenContainer = GetParentGui()->FindItem(TIDStringLiteral("InventoryContainer"));
	m_pScreenContainer = pScreenContainer;
}

// UNWRITTEN: void TDaVinciInventoryScreen::StartTransitionIn()
// {





// }

// UNWRITTEN: void TDaVinciInventoryScreen::StartTransitionOut(TIDString nextScreen)
// {





// }



TDaVinciDirectoryCell::TDaVinciDirectoryCell(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_skewMultiplier(0.0f), m_movementOffset(50.0f),
	  m_movementTime(0.25f)
{

}

// UNWRITTEN: void TDaVinciDirectoryCell::GetTextureCoordinates(TGuiTextureCoordinates& textureCoordinates) const
// {









// }

// UNWRITTEN: void TDaVinciDirectoryCell::GetColorCoordinates(TGuiColorCoordinates& colorCoordinates) const
// {








// }

// UNWRITTEN: float TDaVinciDirectoryCell::GetAlphaFromCoordinates() const
// {




// }















void TDaVinciDirectoryCell::XML_Serialize(TXMLPropertyFormatter& f)
{
	TTextureScreenItem::XML_Serialize(f);

	f.XML_Attr("Skew", m_skewMultiplier);
	f.XML_Attr("MovementOffset", m_movementOffset);
	f.XML_Attr("MovementTime", m_movementTime);
}





TDaVinciInventoryCell::TDaVinciInventoryCell(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDirectoryCell(pGui, pParent), m_pInventoryTexture(0),
	  m_bInventoryTextureRenderMode(false)
{

}

void TDaVinciInventoryCell::Init()
{
	TTextureScreenItem::Init();

	m_pSelectedFrameGlow = GetParentGui()->FindItem(TIDStringLiteral("SelectedFrameGlow"));
}

// UNWRITTEN: void TDaVinciInventoryCell::Render()
// {










// }

float TDaVinciInventoryCell::GetWidth() const // NONMATCHING: width scaling omits the original branch around the multiply
{
	float width = TTextureScreenItem::GetWidth();


	if (!m_bInventoryTextureRenderMode)
		return width;
	return 0.75f * width;
}

float TDaVinciInventoryCell::GetHeight() const // NONMATCHING: height scaling omits the original branch around the multiply
{
	float height = TTextureScreenItem::GetHeight();


	if (!m_bInventoryTextureRenderMode)
		return height;
	return 0.75f * height;
}

























// UNWRITTEN: void TDaVinciInventoryCell::GetTextureCoordinates(TGuiTextureCoordinates& textureCoordinates) const
// {
//   float horizontalOffset;
//   float verticalOffset;





















// }

// UNWRITTEN: void TDaVinciInventoryCell::GetColorCoordinates(TGuiColorCoordinates& colorCoordinates) const
// {
























// }




void TDaVinciInventoryCell::Reset() { m_pInventoryTexture = 0; }









TDaVinciDirectoryMenu::TDaVinciDirectoryMenu(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_currentIndex(0), m_cellOffset(0.0f), m_pulseElapsed(0.0f)
{


}

void TDaVinciDirectoryMenu::Init()
{

	InitializeCells();

	m_pSelectedFrame = GetParentGui()->FindItem(TIDStringLiteral("SelectedFrame"));
	m_pSelectedFrameGlow = GetParentGui()->FindItem(TIDStringLiteral("SelectedFrameGlow"));
}

// UNWRITTEN: void TDaVinciDirectoryMenu::InitializeCells()
// {
//   TArray dChildren;
//   int i;
//   TDaVinciDirectoryCell* pCell;









// }





void TDaVinciDirectoryMenu::OnScreenSetFocus() { PopulateCells(); }


void TDaVinciDirectoryMenu::OnSetFocus()
{


	if (m_pSelectedFrame)
		m_pSelectedFrame->SetVisible(true);
	if (m_pSelectedFrameGlow)
		m_pSelectedFrameGlow->SetVisible(true);
}

void TDaVinciDirectoryMenu::OnRemoveFocus()
{


	if (m_pSelectedFrame)
		m_pSelectedFrame->SetVisible(false);
	if (m_pSelectedFrameGlow)
		m_pSelectedFrameGlow->SetVisible(false);
}

// UNWRITTEN: void TDaVinciDirectoryMenu::ResetCells()
// {
//   int i;






// }

// UNWRITTEN: void TDaVinciDirectoryMenu::AdjustCells(float elapsed)
// {
//   int i;
















// }

// UNWRITTEN: void TDaVinciDirectoryMenu::Tick(float elapsed)
// {
//   float alpha;














// }

// UNWRITTEN: void TDaVinciDirectoryMenu::StartMovingDownward()
// {








// }

// UNWRITTEN: void TDaVinciDirectoryMenu::StartMovingUpward()
// {








// }

void TDaVinciDirectoryMenu::OnStoppedMoving()
{
	m_cellOffset = 0.0f;

	if (m_pSelectedFrame)
		m_pSelectedFrame->SetVisible(true);

	if (m_pSelectedFrameGlow)
		m_pSelectedFrameGlow->SetVisible(true);

	m_pulseElapsed = 0.0f;
}




int TDaVinciDirectoryMenu::GetIndexOfMiddleCell() const
{
	return m_dCellList.Length() / 2;
}

// UNWRITTEN: unsigned char TDaVinciDirectoryMenu::ProcessInput(COMMAND command, INPUT_STREAM)
// {














































// }







TDaVinciInventoryMenu::TDaVinciInventoryMenu(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDirectoryMenu(pGui, pParent), m_pActiveCombineItem(0), m_pResultOfCombine(0),
	  m_rightLight(0), m_leftLight(0), m_combineOffset(0.0f), m_activeExamineItem(0)
{

}

void TDaVinciInventoryMenu::Init() // NONMATCHING: base TDaVinciDirectoryMenu::Init (line 377, same TU) is inlined here; the original calls it out of line
{
	TDaVinciDirectoryMenu::Init();

	m_pCombineModeContainer = GetParentGui()->FindItem(TIDStringLiteral("CombineModeContainer"));

	m_pSelectedItemName = rtti_cast<TLineWrappedTextScreenItem>(GetParentGui()->FindItem(TIDStringLiteral("ItemName")));
	m_pCombineItemName = rtti_cast<TLineWrappedTextScreenItem>(GetParentGui()->FindItem(TIDStringLiteral("CombineItemName")));
	m_pItemNumber = rtti_cast<TAsciiTextScreenItem>(GetParentGui()->FindItem(TIDStringLiteral("ItemNumber")));

	m_pCombineCell = rtti_cast<TDaVinciInventoryCell>(GetParentGui()->FindItem(TIDStringLiteral("CombineCell")));

	TNewScreenItem* container = GetParentGui()->FindItem(TIDStringLiteral("ExamineContainer"));
	if (container)
		container->SetChildrenVisible(false);
}

























// UNWRITTEN: void TDaVinciInventoryMenu::PopulateInventory()
// {
//   ICharacterDaVinci* pCurrentCharacter;
//   TArray& dCharacterInventory;
//   int i;
//   IPickupDaVinci* pPickup;
//   unsigned char bAlreadyInserted;
//   int j;





























// }

// UNWRITTEN: void TDaVinciInventoryMenu::PopulateCells()
// {
//   int totalCells;
//   int indexOfMiddleCell;
//   int i;
//   int inventoryIndex;
















// }

void TDaVinciInventoryMenu::OnScreenSetFocus()
{
	PopulateInventory();

	PopulateCells();

	UpdateSelectedItemName();
	CloseSubMenu();

	GetManager()->PlaySound(2, false);

	if (m_pCombineCell)
		m_pCombineCell->SetVisible(false);
}

// UNWRITTEN: void TDaVinciInventoryMenu::OnScreenRemoveFocus()
// {




// }




























// UNWRITTEN: void TDaVinciInventoryMenu::Tick(float elapsed)
// {












// }

// UNWRITTEN: void TDaVinciInventoryMenu::UpdateSelectedItemName()
// {
//   IPickupDaVinci* pCurrentItem;
//   TIDString iconName;
//   TString itemNumber;




































// }












void TDaVinciInventoryMenu::SetSubMenuVisible(bool bVisible)
{
	TNewScreenItem* pSelectionsContainer = GetParentGui()->FindItem(TIDStringLiteral("SelectionsContainer"));

	if (pSelectionsContainer)
	{
		pSelectionsContainer->SetChildrenVisible(bVisible);

		TArray<TNewScreenItem*> dChildren;
		dChildren.Add(pSelectionsContainer->m_dChildList);

		for (int i = 0; i < dChildren.Length(); ++i)
		{
			TDaVinciInventorySelection* pSelection = rtti_cast<TDaVinciInventorySelection>(dChildren[i]);

			if (pSelection)
			{
				if (bVisible == true)
					pSelection->TurnOn();
				else
					pSelection->TurnOff();
			}

		}
	}
}













// UNWRITTEN: void TDaVinciInventoryMenu::StartMovingDownward()
// {


// }

// UNWRITTEN: void TDaVinciInventoryMenu::StartMovingUpward()
// {


// }

// UNWRITTEN: void TDaVinciInventoryMenu::ActivateCombineMode()
// {












// }






void TDaVinciInventoryMenu::OnFinishedCombining()
{
	m_combineOffset = 0.0f;

	PopulateInventory();


	for (int i = 0; i < m_dInventory.Length(); ++i)
	{
		if (m_dInventory[i] == m_pResultOfCombine)
			m_currentIndex = i;
	}

	PopulateCells();
	UpdateSelectedItemName();

	m_pResultOfCombine = 0;

	if (m_pCombineItemName)
		m_pCombineItemName->SetVisible(false);

	if (m_pCombineCell)
		m_pCombineCell->SetVisible(false);
}

// UNWRITTEN: void TDaVinciInventoryMenu::CombineItems()
// {
//   int packIndex;


























// }

// UNWRITTEN: unsigned char TDaVinciInventoryMenu::ProcessInput(COMMAND command, INPUT_STREAM)
// {
//   unsigned char rotated;
//   TVector rot;
//   TMeshScreenItem* closeupPickup;

































































































// }

// UNWRITTEN: void TDaVinciInventoryMenu::ActivateExamineModeMenu()
// {
//   TNewScreenItem* container;
//   TArray children;
//   int i;
//   TTextureScreenItem* item;
//   TNewScreenItem* item;



































// }

// UNWRITTEN: unsigned char L_UpdateLeftLight(TDynLightParams& params)
// {
//   TMatrix4 camMtx;





// }

// UNWRITTEN: unsigned char L_UpdateRightLight(TDynLightParams& params)
// {
//   TMatrix4 camMtx;





// }


// UNWRITTEN: void TDaVinciInventoryMenu::ActivateExamineMode()
// {
//   TMeshScreenItem* closeupPickup;
//   TGMMeshSpec* spec;
//   TGMMesh* mesh;
//   TGMAttachment* att;
//   TMatrix4 matrix;
//   TLineWrappedTextScreenItem* text;
//   TArray examineTriggers;
//   int i;





















































// }

























// UNWRITTEN: void TDaVinciInventoryMenu::ExamineModeOpeningTick()
// {
//   float scale;
//   float xOffset;
//   float alpha;
//   int i;





























// }

// UNWRITTEN: void TDaVinciInventoryMenu::ExamineModeTick()
// {
//   TMeshScreenItem* closeupPickup;
//   TGMAttachment* att;
//   TVector examineVec;
//   TMatrix3 pickupMtx;
//   TMatrix4 camMtx;
//   float dot;
//   TArray examineTriggers;
//   int i;






























// }



TDaVinciInventorySelection::TDaVinciInventorySelection(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextScreenItem(pGui, pParent), m_pulseElapsed(0.0f), m_turnOnAlpha(0.25f)
{


}

void TDaVinciInventorySelection::Init()
{


	m_pFrame = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("SelectionFrame")));
}

void TDaVinciInventorySelection::SetVisible(bool visible)
{
	TNewScreenItem::SetVisible(visible);

	if (m_pFrame)
		m_pFrame->SetVisible(visible);
}

void TDaVinciInventorySelection::OnSetFocus()
{


	m_pulseElapsed = 0.0f;

	if (m_pFrame)
		m_pFrame->SetTextureIndex(1);

	SetColorID(8);
}

void TDaVinciInventorySelection::OnRemoveFocus()
{


	if (m_pFrame)
	{
		m_pFrame->SetTextureIndex(0);
		m_pFrame->SetRunTimeAlpha(1.0f);
	}

	SetColorID(7);
}
























// UNWRITTEN: void TDaVinciInventorySelection::Tick(float elapsed)
// {
//   float alpha;
































// }



























void TDaVinciInventorySelection::OnSelectedCombine()
{
	TDaVinciInventoryMenu* pInventoryMenu = rtti_cast<TDaVinciInventoryMenu>(GetParentGui()->FindItem(TIDStringLiteral("InventoryMenu")));

	if (pInventoryMenu)
		pInventoryMenu->ActivateCombineMode();

	GetManager()->PlaySound(5, false); // "inventory_expand" in IDaVinciGameShell::InitSounds
}











// UNWRITTEN: unsigned char TDaVinciInventorySelection::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {

























// }

// UNWRITTEN: void TDaVinciInventorySelection::XML_Serialize(TXMLPropertyFormatter& f)
// {



// }



TDaVinciHealthChalice::TDaVinciHealthChalice(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent)
{

}

void TDaVinciHealthChalice::Init()
{
	TTextureScreenItem::Init();

	m_pHealthGlow = GetParentGui()->FindItem(TIDStringLiteral("HeaderSymbolGlow"));

	if (m_pHealthGlow)
	{
		TScreenItemPulser* pPulser = new TScreenItemPulser(m_pHealthGlow);
		m_pHealthGlow->AddScreenItemHelper(pPulser);
		pPulser->Start(4.0f, 0.5f);
	}
}

// UNWRITTEN: void TDaVinciHealthChalice::Tick(float elapsed)
// {
//   float maxHealth;
//   float currentHealth;
//   float percentage;




































// }



TDavinciDirectoryHeader::TDavinciDirectoryHeader(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_elapsedAnimatonTime(0.0f), m_maxAnimationTime(0.5f),
	  m_maxAnimationOffset(250.0f), m_bTriggered(false)
{

}

void TDavinciDirectoryHeader::Init()
{


	m_pLeftArrow = FindChild(TIDStringLiteral("HeaderLeftArrow"));
	m_pRightArrow = FindChild(TIDStringLiteral("HeaderRightArrow"));

	m_pRightLine = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("HeaderRightLine")));
	m_pLeftLine = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("HeaderLeftLine")));

}

void TDavinciDirectoryHeader::Tick(float elapsed)
{
	TNewScreenItem::Tick(elapsed);
	float percentage;
	if (!m_bTriggered)
		return;

	if (m_elapsedAnimatonTime < m_maxAnimationTime)
	{
		m_elapsedAnimatonTime += elapsed;

		percentage = 1.0f - MClamp(0.5f * (1.0f + Vu0Cosine(3.14159274f * (m_elapsedAnimatonTime / m_maxAnimationTime))), 0.0f, 1.0f);

		m_pLeftArrow->m_horizontalOffset = -percentage * m_maxAnimationOffset;
		m_pRightArrow->m_horizontalOffset = percentage * m_maxAnimationOffset;

		m_pLeftLine->m_horizontalOffset = -percentage * m_maxAnimationOffset;

		m_pRightLine->m_widthScale = percentage;
		m_pLeftLine->m_widthScale = percentage;
	}
}














GUI_IMPLEMENT_SCRIPT(ITriggerInventoryClose, ITrigger)

ITriggerInventoryClose::ITriggerInventoryClose()
{

}

void ITriggerInventoryClose::Trigger()
{
	ITrigger::Trigger();

	TNewGui* pGui = IDaVinciGameShell::GetInstance()->GetCurrentGui();


	if (pGui->GetName() == TIDStringLiteral("inventory_screen"))


		IDaVinciGameShell::GetInstance()->CloseGameHud(pGui);
}
