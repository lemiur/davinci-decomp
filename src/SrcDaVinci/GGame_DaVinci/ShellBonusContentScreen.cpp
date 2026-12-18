#include "ShellBonusContentScreen.h"
#include "InstanceManager.h"
#include "TDaVinciDeviceManager.h"
#include "ShellMemoryScreen.h"
bool TDaVinciMissionEndItem::m_sbCloseGameHud;
#include "TDaVinciLoadSaveInterface.h"
#include "IDaVinciGameShell.h"
#include "IMapTrigger.h"
#include "Main.h"






GUI_IMPLEMENT_SCRIPT(ITriggerSecretUnlock, ITrigger)








ITriggerSecretUnlock::ITriggerSecretUnlock()
	: m_eSecretUnlockType(SecretUnlock_Artifact), m_pTriggerWhenNotYetFound(0), m_pLinkedPickup(0)
{



	managerFlags |= 8;
}













bool ITriggerSecretUnlock::Init()
{

	return ITrigger::Init() != false;


}

// UNWRITTEN: void ITriggerSecretUnlock::Tick(const TGTickParams& params)
// {
















// }

// UNWRITTEN: void ITriggerSecretUnlock::Trigger()
// {


















// }

// UNWRITTEN: void ITriggerSecretUnlock::Prop_Serialize()
// {




// }




GUI_IMPLEMENT_SCRIPT(ISecretRevealer, IEntity)
ISecretRevealer::ISecretRevealer()
	: m_eSecretUnlockType(SecretUnlock_Artifact), m_pTriggerIfFound(0), m_bIgnoreSecretUnlockType(false), m_missionIndex(0)
{





}

// UNWRITTEN: unsigned char ISecretRevealer::Init()
// {
//   unsigned char bAlreadyFound;








































// }
char* SECRET_TYPES[] = { "SecretUnlock_Artifact", "SecretUnlock_Coin", "SecretUnlock_Planet", 0 };
void ISecretRevealer::Prop_Serialize()
{
	IEntity::Prop_Serialize();

	__s_ISecretRevealerScriptDef.Prop_AddBool("Use Mission Index Only", m_bIgnoreSecretUnlockType, 0);
	__s_ISecretRevealerScriptDef.Prop_AddDrp("Secret Type", (unsigned int&)m_eSecretUnlockType, 0, SECRET_TYPES);
	__s_ISecretRevealerScriptDef.Prop_AddInt("Mission Index", m_missionIndex, 0, 1, 9);
	__s_ISecretRevealerScriptDef.Prop_AddInst("Trigger If Found", m_pTriggerIfFound, 0);
}




GUI_IMPLEMENT_SCRIPT(ITriggerEnlightenmentScreen, ITrigger)

ITriggerEnlightenmentScreen::ITriggerEnlightenmentScreen()
{

}

bool ITriggerEnlightenmentScreen::Init()
{
	if (ITrigger::Init() == false)
		return false;



	if (IDaVinciGameShell::GetInstance()->LoadXMLFile("interfc\\front_end\\xml\\pause\\enlightenment_screen.xml", true) == false)
		return false;


	return true;
}

void ITriggerEnlightenmentScreen::Trigger()
{
	ITrigger::Trigger();

	IDaVinciGameShell::GetInstance()->OpenGameHud(TIDStringLiteral("enlightenment_screen"), 257);
}




GUI_IMPLEMENT_SCRIPT(ITriggerArtifactScreen, ITrigger)

ITriggerArtifactScreen::ITriggerArtifactScreen()
{

}

bool ITriggerArtifactScreen::Init()
{
	if (ITrigger::Init() == false)
		return false;



	if (IDaVinciGameShell::GetInstance()->LoadXMLFile("interfc\\front_end\\xml\\pause\\artifact_screen.xml", true) == false)
		return false;


	return true;
}

void ITriggerArtifactScreen::Trigger()
{
	ITrigger::Trigger();

	IDaVinciGameShell::GetInstance()->OpenGameHud(TIDStringLiteral("artifact_screen"), 257);
}



TDaVinciEnlightenmentItem::TDaVinciEnlightenmentItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_eSecretUnlockType(SecretUnlock_Planet), m_pulseElapsed(0.0f),
	  m_missionIndex(0)
{

}

void TDaVinciEnlightenmentItem::Init()
{
	TTextureScreenItem::Init();

	m_pItemName = rtti_cast<TDaVinciTitleItem>(GetParentGui()->FindItem(TIDStringLiteral("ItemName")));
	m_pSelectionBox = FindChild(TIDStringLiteral("SelectionBox"));

	if (m_pSelectionBox)
		m_pSelectionBox->SetVisible(false);
}













// UNWRITTEN: void TDaVinciEnlightenmentItem::OnScreenSetFocus()
// {






// }

void TDaVinciEnlightenmentItem::OnSetFocus() // NONMATCHING: row 285 copies m_itemName through a by-value stack temporary before storing it, as an inlined by-value TIDString accessor or setter would (TDaVinciTitleItem::Init shows the same step); its name has no evidence
{


	m_pulseElapsed = 0.0f;

	if (m_pItemName)
	{
		m_pItemName->m_originalText = m_itemName;
		m_pItemName->Trigger();
	}

	if (m_pSelectionBox)
		m_pSelectionBox->SetVisible(true);
}

void TDaVinciEnlightenmentItem::OnRemoveFocus()
{


	if (m_pSelectionBox)
		m_pSelectionBox->SetVisible(false);
}

void TDaVinciEnlightenmentItem::Tick(float elapsed)
{
	TTextureScreenItem::Tick(elapsed);

	if (IsFocus() != false)
	{

		m_pulseElapsed += elapsed;

		if (m_pSelectionBox)
		{
			float pulse = MCos(8.0f * m_pulseElapsed);
			m_pSelectionBox->SetRunTimeAlpha(0.5f + 0.5f * (0.5f * (1.0f + pulse)));
		}	} // RULE-EXCEPTION: R23, both closing braces share line 314: the rows put the call on 313 and the epilogue on 315
}

bool TDaVinciEnlightenmentItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
{
	if (command == COMMAND_UI_BACK)
	{
		if (TManager_DaVinci::m_gameMode == GAMEMODE_Shell)
		{
			return TTextureScreenItem::ProcessInput(command, inputStream);
		}
		else
		{
			IDaVinciGameShell::GetInstance()->CloseGameHud(GetParentGui());
			return true;
		}
	}

	return TTextureScreenItem::ProcessInput(command, inputStream);
}

// UNWRITTEN: void TDaVinciEnlightenmentItem::XML_Serialize(TXMLPropertyFormatter& f)
// {





// }





TDaVinciMissionEndItem::TDaVinciMissionEndItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_bLock(false)
{


}

void TDaVinciMissionEndItem::Init()
{


	m_pSecretsText = rtti_cast<TTextScreenItem>(FindChild(TIDStringLiteral("SecretsText")));

	m_dUnlockedTextLines.Add(rtti_cast<TTextScreenItem>(FindChild(TIDStringLiteral("FirstLine"))));
	m_dUnlockedTextLines.Add(rtti_cast<TTextScreenItem>(FindChild(TIDStringLiteral("SecondLine"))));
	m_dUnlockedTextLines.Add(rtti_cast<TTextScreenItem>(FindChild(TIDStringLiteral("ThirdLine"))));

	m_dSecretIcons.Add(rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("FirstSecretIcon"))));
	m_dSecretIcons.Add(rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("SecondSecretIcon"))));
	m_dSecretIcons.Add(rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("ThirdSecretIcon"))));
}







































// UNWRITTEN: /* static */ unsigned char TDaVinciMissionEndItem::DidConceptArtUnlock()
// {
//   TArray dSecrets;
//   int foundSecrets;









// }












// UNWRITTEN: void TDaVinciMissionEndItem::SetSecretsText()
// {
//   TArray dSecrets;
//   int totalSecrets;
//   int foundSecrets;
//   TString secretsString;












// }

// UNWRITTEN: void TDaVinciMissionEndItem::SetSecretsIcons()
// {
//   TArray dSecrets;
//   int totalSecrets;
//   int i;
//   int i;














































// }

// UNWRITTEN: void TDaVinciMissionEndItem::OnScreenSetFocus()
// {
//   int lineIndex;



























// }

void TDaVinciMissionEndItem::OnScreenTransitionInCompleted()
{


	if (m_sbCloseGameHud == true)
	{
		if (IDaVinciGameShell::m_actionPrompt)
		{
			IDaVinciGameShell::m_actionPrompt->SetVisible(false);
			IDaVinciGameShell::m_actionPrompt->SetHierarchyVisible(false);
		}

		IMapIndexer::s_bPauseMapChange = false;
		IDaVinciGameShell::GetInstance()->CloseGameHud(TIDStringLiteral("mission_end_screen"));
	}
}


void TDaVinciMissionEndItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
{
	TDaVinciMemoryUnitManager::GetInstance()->HandlePopupReturnCode(this, pPopupMessage->m_popupReturnCode);
}



void TDaVinciMissionEndItem::OnFinishedLoadingPreviews()
{
	TDaVinciNewGameMenuItem::m_sbMissionEndSave = true;
	OnNavigateNextPage();
}

void TDaVinciMissionEndItem::OnContinueWithoutSaving()
{
	IMapIndexer::s_bPauseMapChange = false;
	IDaVinciGameShell::GetInstance()->CloseGameHud(GetParentGui());
}

bool TDaVinciMissionEndItem::ProcessInput(COMMAND command, INPUT_STREAM)
{
	if (command == GUI_ACCEPT)
	{
		if (!m_bLock)
			TDaVinciLoadSaveInterface::GetInstance()->EndLevel();

		m_bLock = true;
		TDaVinciMemoryUnitManager::GetInstance()->StartSessionPreviewsLoading(this, 0, true);
		return true;
	}





	return false;
}
