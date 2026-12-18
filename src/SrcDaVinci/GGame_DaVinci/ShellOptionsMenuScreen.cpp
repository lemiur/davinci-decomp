#include "ShellOptionsMenuScreen.h"
#include "KeyboardHUD.h"
bool TDaVinciOptionsMenuItem::m_sbSettingsHaveChanged;
#include "TDaVinciLoadSaveInterface.h"
#include "EngineMain.h"
#include "StdSimple.h"
#include "StdFileName.h"
#include "EGlobalInterfaceTexture.h"
#include <stdio.h>








TDaVinciOptionsMenuItem::TDaVinciOptionsMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent), m_bRestoreDefaultsVersion(false), m_bConfirmSave(false),
	  m_bConfirmRestore(false)
{



}

void TDaVinciOptionsMenuItem::Init()
{
	TDaVinciMenuItem::Init();

	if (m_name == TIDStringLiteral("Restore"))
		m_bRestoreDefaultsVersion = true;
}

void TDaVinciOptionsMenuItem::OnContinueWithoutSaving()
{
	OnNavigatePreviousPage();
	m_sbSettingsHaveChanged = false;
}

void TDaVinciOptionsMenuItem::OnFinishedSaving()
{
	OnNavigatePreviousPage();
	m_sbSettingsHaveChanged = false;
}






void TDaVinciOptionsMenuItem::OnNotContinueWithoutSaving() { }

void TDaVinciOptionsMenuItem::OnFinishedLoadingPreviews()
{
	TString sessionName;
	TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_header.GetSessionName(sessionName);
	TDaVinciMemoryUnitManager::GetInstance()->StartSessionSaving(this, sessionName, 0, false, false);
}

void TDaVinciOptionsMenuItem::OnFinishedFormatting()
{
	TString sessionName;
	TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_header.GetSessionName(sessionName);
	TDaVinciMemoryUnitManager::GetInstance()->StartSessionSaving(this, sessionName, 0, false, false);
}






void TDaVinciOptionsMenuItem::OnMemoryCardChanged() { }






void TDaVinciOptionsMenuItem::OnMemoryCardRemoved() { }

// UNWRITTEN: void TDaVinciOptionsMenuItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
// {
//   TString sessionName;

































// }

// UNWRITTEN: unsigned char TDaVinciOptionsMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   TGuiPopupMessage* pPopupMessage;























// }



TDaVinciDifficultyMenuItem::TDaVinciDifficultyMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent), m_bPuzzleDifficultyVersion(false)
{


}

void TDaVinciDifficultyMenuItem::Init()
{
	m_pDifficultyText = rtti_cast<TTextScreenItem>(FindChild(TIDStringLiteral("DifficultyText")));
	m_pLeftArrow = FindChild(TIDStringLiteral("LeftArrow"));
	m_pRightArrow = FindChild(TIDStringLiteral("RightArrow"));
	m_pLeftArrowDrop = FindChild(TIDStringLiteral("LeftArrowDrop"));
	m_pRightArrowDrop = FindChild(TIDStringLiteral("RightArrowDrop"));

	TDaVinciMenuItem::Init();

	if (m_name == TIDStringLiteral("Puzzles"))
		m_bPuzzleDifficultyVersion = true;
}

void TDaVinciDifficultyMenuItem::SetColorID(short colorID)
{
	TTextScreenItem::SetColorID(colorID);

	if (m_pDifficultyText)
		m_pDifficultyText->SetColorID(colorID);
}

void TDaVinciDifficultyMenuItem::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);

	if (m_pDifficultyText)
		m_pDifficultyText->SetRunTimeAlpha(alpha);
}

void TDaVinciDifficultyMenuItem::OnScreenSetFocus()
{


	if (m_bPuzzleDifficultyVersion == true)
		m_eDifficultyLevel = TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_puzzleDifficultyLevel;
	else
		m_eDifficultyLevel = TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_combatDifficultyLevel;

	UpdateDifficulty();
}













// UNWRITTEN: void TDaVinciDifficultyMenuItem::UpdateDifficulty()
// {
















// }

// UNWRITTEN: unsigned char TDaVinciDifficultyMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {








































// }



TDaVinciResolutionMenuItem::TDaVinciResolutionMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent)
{

}

void TDaVinciResolutionMenuItem::Init()
{
	m_pResolutionText = rtti_cast<TTextScreenItem>(FindChild(TIDStringLiteral("ResolutionText")));

	TDaVinciMenuItem::Init();






	SetVisible(false);
	SetChildrenVisible(false);

	if (m_pResolutionText)
		m_pResolutionText->SetVisible(false);

}



































void TDaVinciResolutionMenuItem::SetColorID(short colorID)
{
	TTextScreenItem::SetColorID(colorID);

	if (m_pResolutionText)
		m_pResolutionText->SetColorID(colorID);
}

void TDaVinciResolutionMenuItem::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);

	if (m_pResolutionText)
		m_pResolutionText->SetRunTimeAlpha(alpha);
}

// UNWRITTEN: void TDaVinciResolutionMenuItem::OnScreenSetFocus()
// {




// }

// UNWRITTEN: void TDaVinciResolutionMenuItem::OnReturnedFromPopup(TGuiPopupMessage* pPopupMessage)
// {










// }























































// UNWRITTEN: unsigned char TDaVinciResolutionMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {










































// }



TDaVinciOptionToggleMenuItem::TDaVinciOptionToggleMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent)
{

}

void TDaVinciOptionToggleMenuItem::Init()
{
	m_pToggleText = rtti_cast<TTextScreenItem>(FindChild(TIDStringLiteral("ToggleText")));

	TDaVinciMenuItem::Init();

	if (m_name == TIDStringLiteral("Subtitles"))
		m_eToggleType = ToggleType_Subtitles;
	else if (m_name == TIDStringLiteral("Vibration"))
		m_eToggleType = ToggleType_Vibration;








}

void TDaVinciOptionToggleMenuItem::SetColorID(short colorID)
{
	TTextScreenItem::SetColorID(colorID);

	if (m_pToggleText)
		m_pToggleText->SetColorID(colorID);
}

void TDaVinciOptionToggleMenuItem::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);

	if (m_pToggleText)
		m_pToggleText->SetRunTimeAlpha(alpha);
}

// UNWRITTEN: void TDaVinciOptionToggleMenuItem::OnScreenSetFocus()
// {









// }




















// UNWRITTEN: unsigned char TDaVinciOptionToggleMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {



















// }





TDaVinciVolumeBar::TDaVinciVolumeBar(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent)
{

}

void TDaVinciVolumeBar::Init()
{
	int width;
	int height;



	m_pOnBarTexture = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\shell_menus\\dvc_shellmenu_audiobar_full"), &width, &height, true, false, true);
	m_pOffBarTexture = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\shell_menus\\dvc_shellmenu_audiobar_empty"), &width, &height, true, false, true);
	m_pActiveBarTexture = StdGetInterface()->base.pIF->pTexture->Cache(TFileName("interfc\\front_end\\shell_menus\\dvc_shellmenu_audiobar_selected"), &width, &height, true, false, true);
}

void TDaVinciVolumeBar::Render()
{

	int totalOnBars = m_barLevel;
	int totalOffBars = 22 - totalOnBars;

	TVector2 leftPosition;
	TVector2 rightPosition;

	GetRenderPosition(leftPosition);
	rightPosition = TVector2(leftPosition.x + 32.0f, leftPosition.y + 32.0f);
	unsigned int renderFlags = GetRenderFlags();
	TRGBA color = GetBasicTRGBA();

	if (totalOnBars > 0)
	{
		if (m_bActive == true)
			TGuiTextureRenderer::GroupRenderBegin(m_pActiveBarTexture, renderFlags, totalOnBars * 4);
		else
			TGuiTextureRenderer::GroupRenderBegin(m_pOnBarTexture, renderFlags, totalOnBars * 4);

		for (int i = 0; i < totalOnBars; i++)
		{
			TGuiTextureRenderer::GroupRender(leftPosition, rightPosition, color);
			leftPosition.x += 6.0f;
			rightPosition.x += 6.0f;
		}
		TGuiTextureRenderer::GroupRenderEnd();
	}

	if (totalOffBars > 0)
	{
		TGuiTextureRenderer::GroupRenderBegin(m_pOffBarTexture, renderFlags, totalOffBars * 4);
		for (int i = 0; i < totalOffBars; i++)
		{
			TGuiTextureRenderer::GroupRender(leftPosition, rightPosition, color);
			leftPosition.x += 6.0f;
			rightPosition.x += 6.0f;
		}
		TGuiTextureRenderer::GroupRenderEnd();
	}

}












































TDaVinciAudioMenuItem::TDaVinciAudioMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent)
{

}

void TDaVinciAudioMenuItem::Init()
{
	m_pVolumeBar = rtti_cast<TDaVinciVolumeBar>(FindChild(TIDStringLiteral("VolumeBar")));

	TDaVinciMenuItem::Init();

	if (m_name == TIDStringLiteral("Music"))
		m_eAudioType = AudioType_Music;
	else if (m_name == TIDStringLiteral("Dialogue"))
		m_eAudioType = AudioType_Dialogue;
	else if (m_name == TIDStringLiteral("Effects"))
		m_eAudioType = AudioType_Effects;
}

void TDaVinciAudioMenuItem::OnScreenSetFocus() // NONMATCHING: the volume and 22.0f land in swapped float registers
{


	switch (m_eAudioType)
	{
	case AudioType_Dialogue: m_volumeLevel = (int)(TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_dialogueVolume * 22.0f); break;
	case AudioType_Music: m_volumeLevel = (int)(TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_musicVolume * 22.0f); break;
	case AudioType_Effects: m_volumeLevel = (int)(TDaVinciLoadSaveInterface::GetInstance()->GetCurrentSession()->m_effectsVolume * 22.0f); break;
	}

	m_pVolumeBar->m_barLevel = m_volumeLevel;
	m_pVolumeBar->m_bActive = false;
}

void TDaVinciAudioMenuItem::OnSetFocus()
{
	TDaVinciMenuItem::OnSetFocus();
	m_pVolumeBar->m_bActive = true;
}

void TDaVinciAudioMenuItem::OnRemoveFocus()
{
	TDaVinciMenuItem::OnRemoveFocus();
	m_pVolumeBar->m_bActive = false;
}








































void TDaVinciAudioMenuItem::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);

	if (m_pVolumeBar)
		m_pVolumeBar->SetRunTimeAlpha(alpha);
}

// UNWRITTEN: unsigned char TDaVinciAudioMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {






































// }



TDaVinciPlatformSpecificText::TDaVinciPlatformSpecificText(TNewGui* pGui, TNewScreenItem* pParent)
	: TLineWrappedTextScreenItem(pGui, pParent), m_bXBoxOnly(false), m_bPS2Only(false),
	  m_bPCOnly(false)
{

}

void TDaVinciPlatformSpecificText::Init()
{

















	if (m_bPCOnly || m_bXBoxOnly)

		SetVisible(false);



}

void TDaVinciPlatformSpecificText::SetVisible(bool visible)
{
	if (visible == true)
	{















		if (m_bPCOnly || m_bXBoxOnly)

			return;
	}



	TNewScreenItem::SetVisible(visible);
}

// UNWRITTEN: void TDaVinciPlatformSpecificText::XML_Serialize(TXMLPropertyFormatter& f)
// {





// }






TDaVinciKeyboardConfigList::TDaVinciKeyboardConfigList(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_currentIndex(0)
{


}


void TDaVinciKeyboardConfigList::Init()
{
	m_dCommandsList.Add(m_dChildList);
}

void TDaVinciKeyboardConfigList::OnScreenSetFocus()
{


	TNewScreenItem* pDPadIcon = GetParentGui()->FindItem(TIDStringLiteral("DPadIcon"));

	if (pDPadIcon)
		pDPadIcon->SetVisible(false);































}

void TDaVinciKeyboardConfigList::UpdateLists()
{
	m_verticalOffset = -(m_currentIndex * 20);

	for (int i = 0; i < m_dCommandsList.Length(); i++)
	{
		if (i < m_currentIndex)
		{
			m_dCommandsList[i]->SetVisible(false);
			m_dCommandsList[i]->SetChildrenVisible(false);
		}
		else if (m_currentIndex + 10 < i)
		{
			m_dCommandsList[i]->SetVisible(false);
			m_dCommandsList[i]->SetChildrenVisible(false);
		}
		else
		{
			m_dCommandsList[i]->SetVisible(true);
			m_dCommandsList[i]->SetChildrenVisible(true);
		}
	}
}

bool TDaVinciKeyboardConfigList::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
{
	if (TNewScreenItem::ProcessInput(command, inputStream) == true)
		return true;

	if (command == COMMAND_UI_UP && m_currentIndex > 0)
	{
		m_currentIndex--;
		UpdateLists();

		return true;
	}

	else if (command == COMMAND_UI_DOWN && m_currentIndex + 10 < m_dCommandsList.Length() - 1)
	{
		m_currentIndex++;
		UpdateLists();

		return true;
	}

	return false;
}



TDaVinciCodesItem::TDaVinciCodesItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent)
{
}



void TDaVinciCodesItem::OnScreenSetFocus()
{
	TKeyboardHUDManager::GetHUD()->Show(KEYBOARD_ALPHANUM);
}



void TDaVinciCodesItem::OnScreenRemoveFocus()
{
	TKeyboardHUDManager::GetHUD()->Hide();
}













































// UNWRITTEN: unsigned char TDaVinciCodesItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {
//   char character;
//   TPlayerSession* pCurrentSession;
//   TIDString message;
//   TString* pCurrText;
//   TString enteredText;
//   TCheatProtector context;
//   TString value;
//   TGuiPopupMessage* pPopupMessage;






































































































































// }
TCheatProtector::TCheatProtector(unsigned char* input, unsigned int len)
	: m_finalized(false)
{
	m_count[0] = 0;
	m_count[1] = 0;
	m_state[0] = 0x67452301;
	m_state[1] = 0xefcdab89;
	m_state[2] = 0x98badcfe;
	m_state[3] = 0x10325476;
	Update(input, len);
	Finalize();
}

void TCheatProtector::Update(unsigned char* input, unsigned int len)
{
	unsigned int bufIndex;
	unsigned int space;
	unsigned int inputIndex;
	bufIndex = (m_count[0] >> 3) & 0x3F;

	if ((m_count[0] += len << 3) < (len << 3))
		m_count[1]++;

	m_count[1] += len >> 29;

	space = 64 - bufIndex;

	inputIndex = 0;


	if (len >= space)
	{
		MemCpy(&m_buffer[bufIndex], input, space);
		Transform(m_buffer);

		for (inputIndex = space; inputIndex + 63 < len; inputIndex += 64)
			Transform(&input[inputIndex]);
		bufIndex = 0;
	}


	MemCpy(&m_buffer[bufIndex], &input[inputIndex], len - inputIndex);
}

void TCheatProtector::Finalize()
{
	unsigned char bits[8];
	unsigned int index;
	static unsigned char padding[64] = {
		0x80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
	};




	Encode(bits, m_count, 8);


	index = (m_count[0] >> 3) & 0x3f;

	Update(padding, (index < 56) ? (56 - index) : (120 - index));

	Update(bits, 8);

	Encode(m_digest, m_state, 16);
	// QUIRK: clears one byte (retail passes 1 at 001fe890); MD5Final clears the whole 64-byte buffer
	MemSet(m_buffer, 0, sizeof(*m_buffer));

	m_finalized = true;
}


















TString TCheatProtector::ToString() const
{
	char buf[33];


	for (int i = 0; i < 16; i++)
		sprintf(buf + i * 2, "%02x", m_digest[i]);

	return TString((const char*)buf); // the plain copy, not the printf-style TString(char*, ...)
}



























// UNWRITTEN: void TCheatProtector::Transform(unsigned char* block)
// {
//   unsigned int a;
//   unsigned int b;
//   unsigned int c;
//   unsigned int d;
//   unsigned int tmp[16];
























































































// }
