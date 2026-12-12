#include "IDaVinciShell.h"
#include "InstanceManager.h"

TRGBA GUI_TEXT_COLORS[17];

#include "KeyboardHUD.h"
#include "ShellBonusContentScreen.h"
#include "ShellCommonScreenItems.h"
#include "ShellMainMenuScreen.h"
#include "ShellMemoryScreen.h"
#include "ShellOptionsMenuScreen.h"
#include "ShellPopupMessages.h"
#include "ShellStartScreen.h"
#include "stdMemory.h"






















































IMPLEMENT_SINGLETON(IDaVinciShell, INewGuiManager)

// UNWRITTEN: IDaVinciShell::IDaVinciShell()
// {

// }

// UNWRITTEN: unsigned char IDaVinciShell::Init()
// {















// }

// UNWRITTEN: void IDaVinciShell::BeginShellSession()
// {








// }



void IDaVinciShell::EndShellSession() { StopAllMusic(); }


// UNWRITTEN: unsigned char UpdateShellMovieMusic(int)
// {




// }


















// UNWRITTEN: unsigned char UpdateShellMovieInput()
// {
//   unsigned char bStopMovie;










































// }


















// UNWRITTEN: void IDaVinciShell::OnSwitchedGui(TNewGui* pPreviousGui, TNewGui* pNextGui)
// {


// }

// UNWRITTEN: void IDaVinciShell::InitMusic()
// {
//   TAudioItemManaged* music;
// }

// UNWRITTEN: void IDaVinciShell::InitSounds()
// {
//   TAudioItemManaged* sound;
//   TAudioItemManaged* sound;
//   TAudioItemManaged* sound;
// }
// UNWRITTEN: unsigned char IDaVinciShell::InputAllowed(COMMAND command, INPUT_STREAM inputStream)
// {
//   INPUT_STREAM primaryStream;













// }

// UNWRITTEN: void IDaVinciShell::Tick(const TGTickParams& params)
// {
//   INPUT_STREAM primaryStream;


































// }



void IDaVinciShell::ScanInput()
{
	INewGuiManager::ScanInput();
}





























































































































































































const TRGBA& IDaVinciShell::GetColor(int index) const
{
	return GUI_TEXT_COLORS[index];
}




























TNewScreenItem* IDaVinciShell::ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, TNewGui* pGui, TNewScreenItem* pParent)
{


	CREATE_SCREEN_ITEM(TDaVinciPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciChoicePopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciLoadingPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciSavingPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciFormattingPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciDeletingPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciLoadingPreviewsPopupMessage)
	CREATE_SCREEN_ITEM(TDaVinciControllerPopupMessage)


	CREATE_SCREEN_ITEM(TDaVinciStartScreen)
	CREATE_SCREEN_ITEM(TDaVinciMemoryScreen)


	CREATE_SCREEN_ITEM(TButtonIcon)
	CREATE_SCREEN_ITEM(TButtonPrompt)
	CREATE_SCREEN_ITEM(TAsciiTextureCombo)
	CREATE_SCREEN_ITEM(TDPadIcon)
	CREATE_SCREEN_ITEM(TDarkeningVeil)
	CREATE_SCREEN_ITEM(TDaVinciTitleItem)
	CREATE_SCREEN_ITEM(TDaVinciMenuHighlight)
	CREATE_SCREEN_ITEM(TDaVinciResizableWindow)
	CREATE_SCREEN_ITEM(TDaVinciResizableBackgroundWindow)
	CREATE_SCREEN_ITEM(TAdditiveBlendingTextureScreenItem)


	CREATE_SCREEN_ITEM(TDaVinciScrollingTexture)
	CREATE_SCREEN_ITEM(TDaVinciRotatingTexture)
	CREATE_SCREEN_ITEM(TDaVinciFlashingTexture)
	CREATE_SCREEN_ITEM(TDaVinciPressStartText)
	CREATE_SCREEN_ITEM(TDaVinciPlanet)
	CREATE_SCREEN_ITEM(TDaVinciLocalizedTexture)


	CREATE_SCREEN_ITEM(TDaVinciMemoryScreenMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciNewGameMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciLoadGameMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciMemoryScreenHeader)


	CREATE_SCREEN_ITEM(TDaVinciMainMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciMissionSelectItem)
	CREATE_SCREEN_ITEM(TDaVinciConceptArtSelectItem)
	CREATE_SCREEN_ITEM(TDaVinciConceptArtGallery)
	CREATE_SCREEN_ITEM(TDaVinciCreditsItem)
	CREATE_SCREEN_ITEM(TDaVinciMenuItem)


	CREATE_SCREEN_ITEM(TDaVinciOptionsMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciDifficultyMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciOptionToggleMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciResolutionMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciVolumeBar)
	CREATE_SCREEN_ITEM(TDaVinciAudioMenuItem)
	CREATE_SCREEN_ITEM(TDaVinciPlatformSpecificText)
	CREATE_SCREEN_ITEM(TDaVinciKeyboardConfigList)
	CREATE_SCREEN_ITEM(TDaVinciCodesItem)


	CREATE_SCREEN_ITEM(TKeyboardHUD)


	CREATE_SCREEN_ITEM(TDaVinciEnlightenmentItem)

	return 0;
}
