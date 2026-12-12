#include "ShellPauseScreen.h"














TDaVinciPauseScreen::TDaVinciPauseScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDirectoryScreen(pGui, pParent)
{

}

// UNWRITTEN: void TDaVinciPauseScreen::Init()
// {










// }




TDaVinciLDScreen::TDaVinciLDScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciDirectoryScreen(pGui, pParent), m_pTriggerWhenFinished(0)
{


}

// UNWRITTEN: void TDaVinciLDScreen::Init()
// {
//   TArray dChildren;
//   int i;







// }

// UNWRITTEN: unsigned char TDaVinciLDScreen::ProcessInput(COMMAND command, INPUT_STREAM)
// {














// }







// UNWRITTEN: void TDaVinciLDScreen::OnScreenRemoveFocus()
// {




// }



TDaVinciPauseMenuItem::TDaVinciPauseMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent), m_eMenuType(0)
{


}

// UNWRITTEN: void TDaVinciPauseMenuItem::Init()
// {












// }

// UNWRITTEN: void TDaVinciPauseMenuItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
// {

















// }




void TDaVinciPauseMenuItem::OnFinishedLoadingPreviews() { OnNavigateNextPage(); }


void TDaVinciPauseMenuItem::OnSetFocus()
{
	TDaVinciMenuItem::OnSetFocus();
}

void TDaVinciPauseMenuItem::OnRemoveFocus()
{
	TDaVinciMenuItem::OnRemoveFocus();
}

// UNWRITTEN: unsigned char TDaVinciPauseMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TGuiPopupMessage* pPopupMessage;
//   TGuiPopupMessage* pPopupMessage;




















































// }







TDaVinciPauseObjectivesList::TDaVinciPauseObjectivesList(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs TLineWrappedText and CFontInterfaceAbstractor in StdGlobal headers
	: TNewScreenItem(pGui, pParent)
{

}

// UNWRITTEN: void TDaVinciPauseObjectivesList::Init()
// {
//   int dummyHeight;
//   int dummyWidth;









// }

// UNWRITTEN: void SortObjectives(TArray<TObjective>& dObjectives)
// {
//   int length;
//   int i;
//   int j;
//   TObjective temp;











// }

// UNWRITTEN: void TDaVinciPauseObjectivesList::OnScreenSetFocus()
// {
//   int i;
//   TText localizedText;
//   int maxWidth;
//   TLineWrappedText lineWrappedText;




















// }

// UNWRITTEN: void TDaVinciPauseObjectivesList::RenderHeading(int yCordinate, bool bCompleted)
// {
//   unsigned int renderFlags;
//   TVector2 shieldUpperLeftCorner;
//   TVector2 shieldLowerRightCorner;
//   TRGBA shieldColor;
//   TRGBA lineColor;
//   TVector2 rightBarUpperLeftCorner;
//   TVector2 rightBarLowerRightCorner;
//   TVector2 leftBarUpperLeftCorner;
//   TVector2 leftBarLowerRightCorner;













// }

// UNWRITTEN: void TDaVinciPauseObjectivesList::Render()
// {
//   TVector2 location;
//   int totalRenderedLines;
//   int objectiveIndex;
//   TLineWrappedText currentObjective;
//   int lineIndex;
//   int leftMargin;
//   int topMargin;





































// }

// UNWRITTEN: unsigned char TDaVinciPauseObjectivesList::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {




















// }




TNotePageThroughItem::TNotePageThroughItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TLineWrappedTextScreenItem(pGui, pParent)
{

}

// UNWRITTEN: void TNotePageThroughItem::Init()
// {




// }

// UNWRITTEN: void TNotePageThroughItem::OnScreenSetFocus()
// {









// }

// UNWRITTEN: void TNotePageThroughItem::OnSetFocus()
// {



































// }





void TNotePageThroughItem::OnRemoveFocus() { SetVisible(false); }


// UNWRITTEN: unsigned char TNotePageThroughItem::ProcessInput(COMMAND command, INPUT_STREAM)
// {



































// }

// UNWRITTEN: void TNotePageThroughItem::XML_Serialize(TXMLPropertyFormatter& f)
// {




// }
