#include "ShellBonusContentScreen.h"
#include "InstanceManager.h"
#include "TDaVinciDeviceManager.h"
#include "ShellMemoryScreen.h"
bool TDaVinciMissionEndItem::m_sbCloseGameHud;
#include "TDaVinciLoadSaveInterface.h"









// UNWRITTEN: char* ITriggerSecretUnlock::GetScriptName() const { }








// UNWRITTEN: ITriggerSecretUnlock::ITriggerSecretUnlock()
// {





// }













// UNWRITTEN: unsigned char ITriggerSecretUnlock::Init()
// {




// }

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
ISecretRevealer::ISecretRevealer() // NONMATCHING: needs out-of-line IEntity constructor in IEntity.h
	: m_eSecretUnlockType(0), m_pTriggerIfFound(0), m_bIgnoreSecretUnlockType(false), m_missionIndex(0)
{





}

// UNWRITTEN: unsigned char ISecretRevealer::Init()
// {
//   unsigned char bAlreadyFound;








































// }

// UNWRITTEN: void ISecretRevealer::Prop_Serialize()
// {






// }




// UNWRITTEN: char* ITriggerEnlightenmentScreen::GetScriptName() const { }

// UNWRITTEN: ITriggerEnlightenmentScreen::ITriggerEnlightenmentScreen()
// {

// }

// UNWRITTEN: unsigned char ITriggerEnlightenmentScreen::Init()
// {










// }

// UNWRITTEN: void ITriggerEnlightenmentScreen::Trigger()
// {



// }




// UNWRITTEN: char* ITriggerArtifactScreen::GetScriptName() const { }

// UNWRITTEN: ITriggerArtifactScreen::ITriggerArtifactScreen()
// {

// }

// UNWRITTEN: unsigned char ITriggerArtifactScreen::Init()
// {










// }

// UNWRITTEN: void ITriggerArtifactScreen::Trigger()
// {



// }



TDaVinciEnlightenmentItem::TDaVinciEnlightenmentItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_eSecretUnlockType(2), m_pulseElapsed(0.0f),
	  m_missionIndex(0)
{

}

// UNWRITTEN: void TDaVinciEnlightenmentItem::Init()
// {







// }













// UNWRITTEN: void TDaVinciEnlightenmentItem::OnScreenSetFocus()
// {






// }

// UNWRITTEN: void TDaVinciEnlightenmentItem::OnSetFocus()
// {












// }

void TDaVinciEnlightenmentItem::OnRemoveFocus()
{


	if (m_pSelectionBox)
		m_pSelectionBox->SetVisible(false);
}

// UNWRITTEN: void TDaVinciEnlightenmentItem::Tick(float elapsed)
// {












// }

// UNWRITTEN: unsigned char TDaVinciEnlightenmentItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {














// }

// UNWRITTEN: void TDaVinciEnlightenmentItem::XML_Serialize(TXMLPropertyFormatter& f)
// {





// }





TDaVinciMissionEndItem::TDaVinciMissionEndItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_bLock(false)
{


}

// UNWRITTEN: void TDaVinciMissionEndItem::Init()
// {











// }







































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

// UNWRITTEN: void TDaVinciMissionEndItem::OnScreenTransitionInCompleted()
// {













// }


void TDaVinciMissionEndItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
{
	TDaVinciMemoryUnitManager::GetInstance()->HandlePopupReturnCode(this, pPopupMessage->m_popupReturnCode);
}



void TDaVinciMissionEndItem::OnFinishedLoadingPreviews()
{
	TDaVinciNewGameMenuItem::m_sbMissionEndSave = true;
	OnNavigateNextPage();
}

// UNWRITTEN: void TDaVinciMissionEndItem::OnContinueWithoutSaving()
// {


// }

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
