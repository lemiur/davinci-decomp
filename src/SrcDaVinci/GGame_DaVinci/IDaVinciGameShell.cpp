#include "IDaVinciGameShell.h"
#include "InstanceManager.h"
TFadingButtonPrompt* IDaVinciGameShell::m_actionPrompt;
int g_reqId;
IDaVinciGameShell* IDaVinciGameShell::m_instance;
#include "DaVinciCommonHUD.h"
#include "KeyboardHUD.h"
#include "PuzzleHUD.h"
#include "ShellBonusContentScreen.h"
#include "ShellCommonScreenItems.h"
#include "ShellCryptoPuzzle.h"
#include "ShellDatabaseScreen.h"
#include "ShellGameScreen.h"
#include "ShellInventoryScreen.h"
#include "ShellMemoryPuzzle.h"
#include "ShellMemoryScreen.h"
#include "ShellOptionsMenuScreen.h"
#include "ShellPauseScreen.h"
#include "ShellPopupMessages.h"
#include "ShellStartScreen.h"
#include "StruggleHUD.h"
#include "TDaVinciPISControlDisplay.h"
#include "stdMemory.h"
#include "TXMLPropertyTextStream.h"

// The combination table serializer normally instantiates this reader.
template void TXMLPropertyTextStreamReader::XML_ElementList<TCombineItems>(TXMLPropertyFormatter& f, const char* name, TArray<TCombineItems>& list, int max);

// IsGameHudActive expands IsGameHudTransitioning, defined later in the unit.
// flags: -inline deferred,auto,level=8
#include "GO.h"
#include "TDaVinciDeviceManager.h"
#include "NewAudio.h"



















IMPLEMENT_SINGLETON(IDaVinciGameShell, INewGuiManager)




// UNWRITTEN: IDaVinciGameShell::IDaVinciGameShell()
// {






// }

// UNWRITTEN: unsigned char IDaVinciGameShell::Init()
// {














































// }

// UNWRITTEN: void IDaVinciGameShell::OnInGameReload()
// {





// }

// UNWRITTEN: void IDaVinciGameShell::InitInLevel()
// {































// }

void IDaVinciGameShell::InitSounds()
{
	ADD_GUI_SOUND("button_win");
	ADD_GUI_SOUND("button_fail");
	ADD_GUI_SOUND("inventory_open");
	ADD_GUI_SOUND("inventory_close");
	ADD_GUI_SOUND("inventory_move");
	ADD_GUI_SOUND("inventory_expand");
	ADD_GUI_SOUND("menu_move");
	ADD_GUI_SOUND("keypad_move");
	ADD_GUI_SOUND("keypad_enter");
}

void IDaVinciGameShell::InitMusic()
{
	ADD_GUI_MUSIC("puzzle_solve_1");
	ADD_GUI_MUSIC("puzzle_solve_2");
	ADD_GUI_MUSIC("puzzle_solve_3");
	ADD_GUI_MUSIC("puzzle_solve_4");
	ADD_GUI_MUSIC("puzzle_success");
}

const TRGBA& IDaVinciGameShell::GetColor(int index) const
{
	return GUI_TEXT_COLORS[index];
}

void IDaVinciGameShell::QuitLevel()
{


	m_mapToLaunch = "m_davinci_shell";
	m_bLaunchingMap = true;
	m_bMapWasQuit = true;
	m_launchMapCountdown = 0.5f;
}

void IDaVinciGameShell::RestartLevel()
{


	TGO::Map_QueryName(m_mapToLaunch);
	m_bLaunchingMap = true;
	m_bMapWasRestarted = true;
	m_launchMapCountdown = 0.5f;
}

void IDaVinciGameShell::OnPopupMessageTerminated(TGuiPopupMessage* pPopupMessage)
{
	INewGuiManager::OnPopupMessageTerminated(pPopupMessage);


	TDaVinciControllerPopupMessage* pControllerPopup = rtti_cast<TDaVinciControllerPopupMessage>(pPopupMessage);
	if (pControllerPopup && (m_currentState.m_flags & 1) == 0 && TGO::IsGameFrozen() == true)
	{
		TGO::FreezeGame(false, true, true);
	}
}



























// UNWRITTEN: void IDaVinciGameShell::ScanForController()
// {
//   INPUT_STREAM primaryStream;











































// }



// UNWRITTEN: void IDaVinciGameShell::Tick(const TGTickParams& params)
// {



























































// }

// UNWRITTEN: void IDaVinciGameShell::PostRender(const TGRenderParams& params)
// {
//   TRGBA color;








// }

bool IDaVinciGameShell::InputAllowed(COMMAND, INPUT_STREAM inputStream) // NONMATCHING: bytes match, primary stream load returns to line 375 at +0x8
{
	INPUT_STREAM primaryStream = TDaVinciControllerManager::GetInstance()->GetPrimaryStream();



	if (primaryStream != INPUT_STREAM_INVALID && inputStream == primaryStream)
		return true;

	return false;
}

void IDaVinciGameShell::ScanInput() // NONMATCHING: retail keeps the line-406 compare with no branch (its body is not compiled); our CW drops the empty if
{
	if (IsPopupMessageActive<TDaVinciControllerPopupMessage>() == true)
	{
		INewGuiManager::ScanInput();
		return;
	}

	if (TGO::IsGameFrozen() == false)
	{
		if (m_bForceInputScan == true)
			INewGuiManager::ScanInput();

	}
	else
	{
		if (m_bInputScanDisabled != true || !TGO::IsGameFrozen() || m_pauseScreenActive)
		{

			INewGuiManager::ScanInput();

			// Retail compares m_timeSinceLastInput with m_timeBetweenInputScans here (line 406) and discards the result.



		}
	}





















































































































































































}



TRequestId IDaVinciGameShell::OpenGameHud(TNewGui* gui, unsigned int flags) // NONMATCHING: request construction line starts at +0x14 instead of +0xc
{
	TGameHud req;
	req.m_gui = gui;
	req.m_flags = flags;
	req.m_requestId = g_reqId;
	req.m_request = STATE_Pushing;
	m_requestQueue.Add(req);
	return g_reqId++;
}

TRequestId IDaVinciGameShell::OpenGameHud(const TIDString& guiName, unsigned int flags)
{
	return OpenGameHud(GetGui(guiName), flags);
}

TRequestId IDaVinciGameShell::CloseGameHud(TNewGui* gui) // NONMATCHING: request construction line starts at +0x14 instead of +0xc
{
	TGameHud req;
	req.m_gui = gui;
	req.m_requestId = g_reqId;
	req.m_request = STATE_Popping;
	m_requestQueue.Add(req);
	return g_reqId++;
}

TRequestId IDaVinciGameShell::CloseGameHud(const TIDString& guiName)
{
	return CloseGameHud(GetGui(guiName));
}













// UNWRITTEN: void IDaVinciGameShell::SetGameHudState(unsigned int flags, bool close)
// {







































// }

// UNWRITTEN: void IDaVinciGameShell::TickGameHuds(float)
// {
//   unsigned char transitioning;
//   TNewGui* gui;
//   TGameHud req;
//   unsigned char cutscene;
//   unsigned char guiExists;
//   int i;
//   int i;

























































































// }

// UNWRITTEN: void IDaVinciGameShell::PushGameHud(TNewGui* gui, unsigned int flags)
// {
//   TGameHud hud;












// }

// UNWRITTEN: void IDaVinciGameShell::PopGameHud()
// {
//   unsigned char transitionNextIn;


















// }






























bool IDaVinciGameShell::IsGameHudActive(const TIDString& guiName) const // NONMATCHING: transition state tests compile to two branches instead of one range check
{
	if (IsGameHudTransitioning())
		return false;

	if (m_hudStack.Length() > 0)
		if (TGuiScreen* screen = m_hudStack[m_hudStack.Length() - 1].m_gui->GetScreen())
			if (screen->m_name == guiName)
				if (screen->m_transitionState != Screen_Transition_In && screen->m_transitionState != Screen_Transition_Out)
					return true;

	return false;
}

bool IDaVinciGameShell::IsGameHudTransitioning() const
{
	for (int i = m_hudStack.Length() - 1; i >= 0; --i)
	{
		if (TGuiScreen* screen = m_hudStack[i].m_gui->GetScreen())
			if (screen->m_transitionState == Screen_Transition_In || screen->m_transitionState == Screen_Transition_Out)
				return true;
	}

	return !(m_requestQueue.Length() <= 0);
}

// UNWRITTEN: void IDaVinciGameShell::ScanInputForPause()
// {
//   int i;






































// }

// UNWRITTEN: void IDaVinciGameShell::ScanInputForDatabase()
// {
//   ICharacterDaVinci* pCurrentPlayer;
//   int i;






































// }

// UNWRITTEN: void IDaVinciGameShell::ScanInputForInventory()
// {
//   ICharacterDaVinci* pCurrentPlayer;
//   int i;
//   TArray dCharacterInventory;
//   int validItems;
//   int j;





































































// }









































TNewScreenItem* IDaVinciGameShell::ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, TNewGui* pGui, TNewScreenItem* pParent)
{

	CREATE_SCREEN_ITEM(TDaVinciPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciChoicePopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciLoadingPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciSavingPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciFormattingPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciDeletingPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciLoadingPreviewsPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciControllerPopupMessage)


	CREATE_SCREEN_ITEM(TDaVinciPauseScreen)
	CREATE_SCREEN_ITEM(TDaVinciInventoryScreen)
	CREATE_SCREEN_ITEM(TDaVinciDatabaseScreen)


	CREATE_SCREEN_ITEM(TDarkeningVeil)
	CREATE_SCREEN_ITEM(TButtonIcon)
	CREATE_SCREEN_ITEM(TButtonPrompt)
	CREATE_SCREEN_ITEM(TAsciiTextureCombo)
	CREATE_SCREEN_ITEM(TFadingButtonPrompt)
	CREATE_SCREEN_ITEM(TFadingTextItem)
	CREATE_SCREEN_ITEM(TDPadIcon)
	CREATE_SCREEN_ITEM(TDaVinciTitleItem)
	CREATE_SCREEN_ITEM(TAdditiveBlendingTextureScreenItem)
	CREATE_SCREEN_ITEM(TDaVinciScrollingTexture)
	CREATE_SCREEN_ITEM(TDaVinciMenuHighlight)
	CREATE_SCREEN_ITEM(TDaVinciResizableWindow)
	CREATE_SCREEN_ITEM(TDaVinciResizableBackgroundWindow)
	CREATE_SCREEN_ITEM(TDaVinciQuestionMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciInfoIcon)
	CREATE_SCREEN_ITEM(TDaVinciPuzzleSolvedAnimation)
	CREATE_SCREEN_ITEM(TDaVinciHealthBar)


	CREATE_SCREEN_ITEM(TNotePageThroughItem)
	CREATE_SCREEN_ITEM(TDaVinciLDScreen)


	CREATE_SCREEN_ITEM(TDaVinciTip)
	CREATE_SCREEN_ITEM(TDaVinciPickupWindow)
	CREATE_SCREEN_ITEM(TDaVinciSubtitleItem)
	CREATE_SCREEN_ITEM(TDaVinciObjectiveItem)


	CREATE_SCREEN_ITEM(TShellCryptoPuzzle)
	CREATE_SCREEN_ITEM(TShellCryptoAlphabet)
	CREATE_SCREEN_ITEM(TShellMemoryPuzzleScrambledText)
	CREATE_SCREEN_ITEM(TShellMemoryPuzzleUnscrambledText)


	CREATE_SCREEN_ITEM(TDaVinciPauseMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciPauseObjectivesList)


	CREATE_SCREEN_ITEM(TDaVinciOptionsMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciDifficultyMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciOptionToggleMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciVolumeBar)
	CREATE_SCREEN_ITEM(TDaVinciAudioMenuItem)


	CREATE_SCREEN_ITEM(TDaVinciNewGameMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciMemoryScreenHeader)


	CREATE_SCREEN_ITEM(TDaVinciInventoryMenu)
	CREATE_SCREEN_ITEM(TDaVinciInventoryCell)
	CREATE_SCREEN_ITEM(TDaVinciInventorySelection)
	CREATE_SCREEN_ITEM(TDaVinciHealthChalice)
	CREATE_SCREEN_ITEM(TDavinciDirectoryHeader)


	CREATE_SCREEN_ITEM(TDaVinciDatabaseCell)
	CREATE_SCREEN_ITEM(TDaVinciDatabaseMainMenu)
	CREATE_SCREEN_ITEM(TDaVinciDatabaseSubMenu)
	CREATE_SCREEN_ITEM(TDaVinciDatabaseTextWindow)
	CREATE_SCREEN_ITEM(TDaVinciDatabaseLinkMenu)
	CREATE_SCREEN_ITEM(TDaVinciDatabaseLineWrappedText)


	CREATE_SCREEN_ITEM(TStruggleHUD)
	CREATE_SCREEN_ITEM(TAttackButtonIcon)
	CREATE_SCREEN_ITEM(TDefendButtonIcon)


	CREATE_SCREEN_ITEM(TPuzzleHUD)


	CREATE_SCREEN_ITEM(TKeyboardHUD)


	CREATE_SCREEN_ITEM(TDaVinciCommonHUD)
	CREATE_SCREEN_ITEM(TPisHUD)


	CREATE_SCREEN_ITEM(TDaVinciEnlightenmentItem)
	CREATE_SCREEN_ITEM(TDaVinciMissionEndItem)

	return 0;
}

// UNWRITTEN: void IDaVinciGameShell::DisplaySubtitle(localization::TText speaker, localization::TText text, float timeToDisplay)
// {




// }

// UNWRITTEN: void IDaVinciGameShell::DisplayObjective(const TObjective& objective)
// {
//   TNewGui* infoScreen;









// }

// UNWRITTEN: unsigned char IDaVinciGameShell::LoadItemCombinations()
// {

// }

// UNWRITTEN: unsigned char ItemExistsInWorld(const TIDString& name)
// {
//   TArray pickups;
//   int i;
//   char* rawName;
//   TIDString check;








// }
















bool IDaVinciGameShell::GetCombinationResult(TIDString& result, const TIDString& item1, bool& destroy1, const TIDString& item2, bool& destroy2)
{
	for (int i = 0; i < m_combinationTable.m_combineItemList.Length(); ++i)
	{
		const TCombineItems& combination = m_combinationTable.m_combineItemList[i];
		if (combination.m_item1 == item1 && combination.m_item2 == item2)
		{
			destroy1 = combination.m_destroyItem1OnCombine;
			destroy2 = combination.m_destroyItem2OnCombine;
			result = combination.m_resultItem;
			return true;
		}
		if (combination.m_item1 == item2 && combination.m_item2 == item1)
		{
			destroy1 = combination.m_destroyItem2OnCombine;
			destroy2 = combination.m_destroyItem1OnCombine;
			result = combination.m_resultItem;
			return true;
		}
	}
	return false;
}

// void TItemCombinations::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter in TXMLPropertyFormatter.h
// {

// 	f.XML_ElementList("CombineItems", m_combineItemList);
// }







// void TCombineItems::XML_Serialize(TXMLPropertyFormatter& f) // NONMATCHING: needs TXMLPropertyFormatter in TXMLPropertyFormatter.h
// {

// 	f.XML_Attr("Item1", m_item1);
// 	f.XML_Attr("Item2", m_item2);
// 	f.XML_Attr("Destroy1", m_destroyItem1OnCombine);
// 	f.XML_Attr("Destroy2", m_destroyItem2OnCombine);
// 	f.XML_Attr("ResultItem", m_resultItem);
// }
































// UNWRITTEN: void THealthScreenFX::Tick(float elapsed)
// {
//   float healthRatio;
//   unsigned char criticalHealth;
//   unsigned char lowHealth;
//   int currentHealth;
//   float steadyAmount;
//   float burstAmount;
//   float period;
//   TRGBA black;
//   TRGBA white;
//   TRGBA redH;
//   TRGBA redL;
//   TRGBA greyH;
//   TRGBA greyL;





















































































































// }
