#include "IDaVinciShell.h"
#include "InstanceManager.h"
#include "GO.h"
TRGBA GUI_TEXT_COLORS[17];
#include "StdGlobalIDStringTable.h"
#include "KeyboardHUD.h"
#include "ShellBonusContentScreen.h"
#include "ShellCommonScreenItems.h"
#include "ShellMainMenuScreen.h"
#include "ShellMemoryScreen.h"
#include "ShellOptionsMenuScreen.h"
#include "ShellPopupMessages.h"
#include "ShellStartScreen.h"
#include "stdMemory.h"
#include "TDaVinciDeviceManager.h"
#include "Main.h"
#include "EngineMain.h"
#include "StdSimple.h"
#include "EGlobalSound.h"
#include "TGDaVinciInterface.h"
#include "NewAudio.h"
#include "TDaVinciLoadSaveInterface.h"
#include "StdMoviePS2.h"













































IMPLEMENT_SINGLETON(IDaVinciShell, INewGuiManager)

IDaVinciShell::IDaVinciShell()
{
	managerFlags |= 0x40000;
}

bool IDaVinciShell::Init()
{

	if (TManager_DaVinci::m_gameMode != GAMEMODE_Shell)
		return false;

	m_xmlListFile = "gameinfo\\shellXmlList.txt";
	m_popupMessageFile = "popup_messages";

	if (!INewGuiManager::Init())
		return false;

	TKeyboardHUDManager::Initialize();

	m_oldMousePos = TVector2(-10.0f, -10.0f);

	return true;
}

void IDaVinciShell::BeginShellSession()
{
	if (TGDaVinciInterface::GetOptions()->m_loadSessionFromIOP == true)
	{
		SwitchToGui("main_menu");
	}
	else
	{
		SwitchToGui("start_screen");
	}
}



void IDaVinciShell::EndShellSession() { StopAllMusic(); }


bool UpdateShellMovieMusic(int)
{
	if (IStandard->base.pIF->pSound)
		IStandard->base.pIF->pSound->UpdateStatus(0, 0.0f);

	return true;
}


















bool UpdateShellMovieInput()
{

	bool bStopMovie = false;

	IStandard->base.pIF->pInput->Update(1);

	TInputDevice* pDevice = IStandard->base.pIF->pInput->GetDevice(INPUT_DEVICE_CONTROLLER, 0);

	if (pDevice)
	{
		if (pDevice->GetObjectState(INPUT_OBJECT_BUTTON, 14)->m_lOn || pDevice->GetObjectState(INPUT_OBJECT_BUTTON, 3)->m_lOn)
		{

			bStopMovie = true;
		}
	}





















	if (bStopMovie == true)
	{
		IStandard->base.pIF->pRender->Movie_Stop();
		return true;
	}

	return true;
}


















void IDaVinciShell::OnSwitchedGui(TNewGui* pPreviousGui, TNewGui* pNextGui) // NONMATCHING: row 204 carries the whole movie sequence (name test, volume, callbacks, Movie_Play), as an inlined helper would (lines 183-201 are free); its name has no evidence, and retail compares a by-value GetName() copy
{
	if (pPreviousGui && pNextGui) {
	const char* pMovieName = 0; if (pPreviousGui->m_name == TIDStringLiteral("start_screen")) { pMovieName = "start"; } if (pMovieName) { TGO::SetMovieVolume(TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_musicVolume); TMovieCallbacks callbacks; callbacks.m_pMusic = UpdateShellMovieMusic; callbacks.m_pInput = UpdateShellMovieInput; TFileName file(pMovieName, LOWERCASE); callbacks.m_pSubtitles = 0; IStandard->base.pIF->pRender->Movie_Play(file, 0, &callbacks, 0, 0, 0); } }
}

void IDaVinciShell::InitMusic()
{
	ADD_GUI_MUSIC("mainmenu_lp");
}

void IDaVinciShell::InitSounds()
{
	ADD_GUI_SOUND("menu_move");
	ADD_GUI_SOUND("keypad_move");
	ADD_GUI_SOUND("keypad_enter");
}
bool IDaVinciShell::InputAllowed(COMMAND command, INPUT_STREAM inputStream) // NONMATCHING: bytes match, primary stream load returns to line 220 at +0x8
{
	INPUT_STREAM primaryStream = TDaVinciControllerManager::GetInstance()->GetPrimaryStream();


	if (primaryStream != INPUT_STREAM_INVALID)
	{


		if (primaryStream == inputStream)
			return true;
	}
	else if (command == GUI_START || command == GUI_ACCEPT)
		return true;

	return false;
}

void IDaVinciShell::Tick(const TGTickParams& params)
{
	if (static_cast<IAudioManager*>(IAudioManager::GetSingleton())->IsTypePlaying(TAudioItemManaged::ALT_MUSIC) == false)
	{
		PlayMusic(0);
	}

	INPUT_STREAM primaryStream;

	if (TGO::GetTotalElapsedGameTime() > 1.0f && ((primaryStream = TDaVinciControllerManager::GetInstance()->GetPrimaryStream()) != INPUT_STREAM_INVALID) == true)
	{


		if (TDaVinciControllerManager::GetInstance()->IsControllerAvailable(primaryStream) == false)
		{
			if (IsPopupMessageActive<TDaVinciControllerPopupMessage>() == false)
			{

				if (IsPopupMessageActive<TDaVinciMemoryCardPopup>() == false)
				{
					TDaVinciControllerPopupMessage* pPopupMessage = rtti_cast<TDaVinciControllerPopupMessage>(GetPopupMessage(TIDStringLiteral("Controller")));

					if (pPopupMessage)
					{
						m_controllerRemovedText.Clear();
						m_controllerRemovedText.AppendText(IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral("IDS_SHELL_CONTROLLER_REMOVED"), 0));
						m_controllerRemovedText.ReplaceCharacterWithString('%', TString("%d", primaryStream + 1));
						pPopupMessage->Activate(0, m_controllerRemovedText.UnicodeString(), m_controllerRemovedText.Length());
					}
				}
			}
		}
	}



	INewGuiManager::Tick(params);
}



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
