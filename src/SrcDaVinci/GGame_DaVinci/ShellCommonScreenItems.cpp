#include "ShellCommonScreenItems.h"
#include "TXMLPropertyFormatter.h"
#include "InstanceManager.h"
#include "EngineMain.h"
#include "StdSimple.h"
#include "StdGlobalIDStringTable.h"
#include "Main.h"
#include "IDaVinciGameShell.h"
// Trigger is inlined by OnScreenSetFocus before its definition.
// flags: -inline deferred,auto,level=8











TAdditiveBlendingTextureScreenItem::TAdditiveBlendingTextureScreenItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent)
{

}

unsigned int TAdditiveBlendingTextureScreenItem::GetRenderFlags() const
{
	unsigned int renderFlags = TNewScreenItem::GetRenderFlags();

	return renderFlags | GUI_BLEND_ADDITIVE;
}




TDarkeningVeil::TDarkeningVeil(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_upperLeftAlpha(1.0f), m_upperRightAlpha(1.0f),
	  m_lowerLeftAlpha(1.0f), m_lowerRightAlpha(1.0f)
{

}


// UNWRITTEN: void TDarkeningVeil::GetColorCoordinates(TGuiColorCoordinates& colorCoordinates) const
// {



// }

void TDarkeningVeil::XML_Serialize(TXMLPropertyFormatter& f)
{
	TTextureScreenItem::XML_Serialize(f);


	f.XML_Attr("UpperLeftAlpha", m_upperLeftAlpha);
	f.XML_Attr("UpperRightAlpha", m_upperRightAlpha);
	f.XML_Attr("LowerLeftAlpha", m_lowerLeftAlpha);
	f.XML_Attr("LowerRightAlpha", m_lowerRightAlpha);
}



TButtonIcon::TButtonIcon(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_width(32.0f), m_height(32.0f), m_allowAltTextures(false),
	  m_bUseShellRepresentation(false), m_bUsePCRepresentation(false)
{

}

// UNWRITTEN: void TButtonIcon::XML_Serialize(TXMLPropertyFormatter& f)
// {








// }

void TButtonIcon::Init()
{
	TTextureScreenItem::Init();

	m_buttonName.ToLower();
	AddButton(m_buttonName);
}

// UNWRITTEN: void TButtonIcon::AddButton(const TString& buttonName)
// {
//   TString fileName;
//   TString fileNameFrench;
//   TString fileNameItalian;
//   TString fileNameSpanish;
//   TString fileNameAlt;
//   void* buttonTexture;
//   void* buttonTextureFrench;
//   void* buttonTextureItalian;
//   void* buttonTextureSpanish;
//   void* buttonTextureAlt;




























































































































































































































// }



TDPadIcon::TDPadIcon(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent)
{

}

void TDPadIcon::Init()
{


	m_pUpArrow = FindChild(TIDStringLiteral("DPadUpArrow"));
	m_pDownArrow = FindChild(TIDStringLiteral("DPadDownArrow"));
	m_pLeftArrow = FindChild(TIDStringLiteral("DPadLeftArrow"));
	m_pRightArrow = FindChild(TIDStringLiteral("DPadRightArrow"));



	SetDPadInfo(m_dpadInfo);
}

void TDPadIcon::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);
	SetChildrenAlpha(alpha);
}

void TDPadIcon::SetVisible(bool visible)
{
	TNewScreenItem::SetVisible(visible);

	if (visible == false)
		SetChildrenVisible(visible);
	else
	{
		SetChildrenVisible(visible);
		SetDPadInfo(m_dpadInfo);
	}
}

void TDPadIcon::SetHierarchyVisible(bool visible)
{
	TNewScreenItem::SetHierarchyVisible(visible);

	if (visible == true)
		SetDPadInfo(m_dpadInfo);
}

// UNWRITTEN: void TDPadIcon::XML_Serialize(TXMLPropertyFormatter& f)
// {






// }



















// UNWRITTEN: void TScreenItemTextFader<TFadingButtonPrompt>::SetText(const TIDString& tag)
// {



























// }



TButtonPrompt::TButtonPrompt(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_textPos(32.0f, 4.0f), m_textOffset(0.0f, 0.0f)
{
	m_width = 24.0f;
	m_height = 24.0f;
	m_buttonScale = 1.0f;
	m_bUseShellRepresentation = false;
	m_bUsePCRepresentation = false;
	m_allowAltTextures = false;

	m_glowWidth = 32.0f;
	m_glowHeight = 32.0f;
	m_glowXOffset = -8.5f;
	m_glowYOffset = -8.5f;
	m_glow = true;

	m_eTextJustification = Left;
	m_text = 0;
	m_colorID = 0;
	m_fontID = 0;
	m_textScale = 1.0f;
	m_dropShadow = true;
	m_scaleText = true;

	m_textItem = 0;
	m_buttonItem = 0;
	m_glowItem = 0;
	m_textureTextItem = 0;
	m_manualAlpha = false;
}

TButtonPrompt::~TButtonPrompt()
{
	m_text = 0;
	m_textItem = 0;
	m_buttonItem = 0;
	m_glowItem = 0;
	m_textureTextItem = 0;
}

// UNWRITTEN: void TButtonPrompt::Init()
// {
//   float scale;
//   TString filename;
//   TString filenameAlt;
//   void* texture;
//   TText localizedText;



















































































































































































































// }

void TButtonPrompt::SetTextureIndex(int index)
{
	if (m_buttonItem && m_glowItem)
	{
		if (m_buttonItem->m_dTextureList.Length() > 1)
			m_buttonItem->SetTextureIndex(index);
		if (m_glowItem->m_dTextureList.Length() > 1)
			m_glowItem->SetTextureIndex(index);
	}
}

void TButtonPrompt::SetAlpha(float alpha)
{
	if (alpha >= 0.0f)
		m_manualAlpha = true;
	else
	{
		m_manualAlpha = false;
		return;
	}
	SetRunTimeAlpha(alpha);
	m_textItem->SetRunTimeAlpha(alpha);
	if (m_glowItem)
		m_glowItem->SetRunTimeAlpha(alpha);
	m_buttonItem->SetRunTimeAlpha(alpha);
	if (m_textureTextItem)
		m_textureTextItem->SetRunTimeAlpha(alpha);
}

void TButtonPrompt::Tick(float elapsed)
{
	TNewScreenItem::Tick(elapsed);
	if (m_manualAlpha == false)
	{
		float alpha = m_runTimeAlpha;
		m_textItem->SetRunTimeAlpha(alpha);
		if (m_glowItem)
			m_glowItem->SetRunTimeAlpha(alpha);
		m_buttonItem->SetRunTimeAlpha(alpha);
		if (m_textureTextItem)
			m_textureTextItem->SetRunTimeAlpha(alpha);
	}
}

void TButtonPrompt::SetText(TIDString text)
{
	localization::TText localizedText = IStandard->base.pIF->pStringTable->GetLocalText(text, 0);
	if (m_textItem)
		m_textItem->SetText(localizedText);
}

void TButtonPrompt::SetText(localization::TText text)
{
	if (m_textItem)
		m_textItem->SetText(text);
}





void TButtonPrompt::SetText(const unsigned char* text)
{
	if (m_textItem)
		m_textItem->SetText(text);
}

void TButtonPrompt::SetTextureText(localization::TText text)
{
	m_textureTextItem = new TTextScreenItem(m_pParentGui, this);
	m_textureTextItem->SetText(text);
	m_textureTextItem->m_horizontalOffset = m_textPos.x - 24.0f;
	m_textureTextItem->m_verticalOffset = m_textPos.y - 5.0f;
	m_textureTextItem->SetScale(0.75f);
	m_textureTextItem->SetColorID(0);
	m_textureTextItem->m_fontID = 5;
	m_textureTextItem->SetDropShadow(true);
}

// UNWRITTEN: void TButtonPrompt::Render()
// {












// }

// UNWRITTEN: void TButtonPrompt::XML_Serialize(TXMLPropertyFormatter& f)
// {
//   TString fontName;
//   TText localizedText;










































// }

// UNWRITTEN: void TButtonPrompt::GetItemBounds(TVector2& min, TVector2& max)
// {
//   TVector2 tMin;
//   TVector2 tMax;
























// }
TAsciiTextureCombo::TAsciiTextureCombo(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent)
{
	m_fontID = 0;
	m_colorID = 0;
	m_text = "";
	m_eTextJustification = Left;

	m_textItem = 0;
	m_texture = 0;
}

TAsciiTextureCombo::~TAsciiTextureCombo()
{
	delete m_textItem;
	delete m_texture;
}

// UNWRITTEN: void TAsciiTextureCombo::Init()
// {
//   void* texture;











// }


void TAsciiTextureCombo::SetText(const TString& text)
{
	if (m_textItem)
		m_textItem->SetText(text);
}

void TAsciiTextureCombo::Tick(float elapsed)
{
	TNewScreenItem::Tick(elapsed);
}



void TAsciiTextureCombo::SetLetterAlpha(float alpha) { m_textItem->SetRunTimeAlpha(alpha); }


void TAsciiTextureCombo::GetTextureRenderPosition(TVector2& renderPosition) const
{
	m_texture->GetRenderPosition(renderPosition);
}

// UNWRITTEN: void TAsciiTextureCombo::Render()
// {











// }

// UNWRITTEN: void TAsciiTextureCombo::XML_Serialize(TXMLPropertyFormatter& f)
// {
//   TString fontName;

















// }


// UNWRITTEN: void TScreenItemTextFader<TFadingButtonPrompt>::Tick(float elapsed)
// {
//   float alpha;
//   float delta;

























// }


TFadingTextItem::TFadingTextItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextScreenItem(pGui, pParent), m_fader(this)
{
}

void TFadingTextItem::Tick(float elapsed)
{
	TTextScreenItem::Tick(elapsed);
	m_fader.Tick(elapsed);
}

void TFadingTextItem::Hide()
{
	SetText(TIDString());
}

void TFadingTextItem::UpdateText(TIDString text)
{
	m_fader.SetText(text);
}
TFadingButtonPrompt::TFadingButtonPrompt(TNewGui* pGui, TNewScreenItem* pParent)
	: TButtonPrompt(pGui, pParent), m_fader(this)
{
}

void TFadingButtonPrompt::Tick(float elapsed)
{
	TButtonPrompt::Tick(elapsed);
	m_fader.Tick(elapsed);
}

void TFadingButtonPrompt::Hide()
{
	SetText(TIDString());
}

void TFadingButtonPrompt::UpdateText(TIDString text)
{
	m_fader.SetText(text);
}




TDaVinciTitleItem::TDaVinciTitleItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextScreenItem(pGui, pParent), m_maxAnimationTime(0.02f), m_currentIndex(0),
	  m_bTriggerOnScreenFocus(true)
{

}

void TDaVinciTitleItem::Init() // NONMATCHING: retail copies m_textTag through two stack temporaries (a by-value TIDString step not yet found); ours assigns directly
{


	m_originalText = m_textTag;

	m_pLeftTitleBar = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("LeftTitleBar")));
	m_pRightTitleBar = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("RightTitleBar")));

	SetDropShadow(true);
}

void TDaVinciTitleItem::OnScreenSetFocus()
{


	if (m_bTriggerOnScreenFocus == true)
		Trigger();
}

void TDaVinciTitleItem::Trigger()
{
	m_currentIndex = 0;
	m_animationTime = 0.0f;
	m_totalAnimationTime = 0.0f;

	m_modifiedText.Clear();
	SetText(m_modifiedText.UnicodeString());
}

// UNWRITTEN: void TDaVinciTitleItem::Tick(float elapsed)
// {
//   TText localizedText;
//   float totalAnimationPercentage;


































// }



TDaVinciMenuItem::TDaVinciMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TLineWrappedTextScreenItem(pGui, pParent), m_pulseElapsed(0.0f), m_offColor(7), m_onColor(8)
{

	m_maxWidth = 400;
}




void TDaVinciMenuItem::Init() { SetColorID(m_offColor); }


// UNWRITTEN: void TDaVinciMenuItem::OnSetFocus()
// {






























// }

void TDaVinciMenuItem::OnRemoveFocus()
{

	if (m_bIsVisible)



		SetColorID(m_offColor);








}

void TDaVinciMenuItem::OnNavigateDown()
{
	TNewScreenItem::OnNavigateDown();

	if (TManager_DaVinci::m_gameMode == GAMEMODE_Game)
		GetManager()->PlaySound(6, false); // "menu_move" in IDaVinciGameShell::InitSounds
	else
		GetManager()->PlaySound(0, false); // "menu_move" in IDaVinciShell::InitSounds
}

void TDaVinciMenuItem::OnNavigateUp()
{
	TNewScreenItem::OnNavigateUp();

	if (TManager_DaVinci::m_gameMode == GAMEMODE_Game)
		GetManager()->PlaySound(6, false); // "menu_move" in IDaVinciGameShell::InitSounds
	else
		GetManager()->PlaySound(0, false); // "menu_move" in IDaVinciShell::InitSounds
}

// UNWRITTEN: unsigned char TDaVinciMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {














// }

void TDaVinciMenuItem::Tick(float elapsed)
{
	TNewScreenItem::Tick(elapsed);
	float alpha;
	alpha = 0.5f;

	if (IsFocus() == true)
	{
		alpha = 0.5f + 0.5f * (1.0f + Vu0Cosine(4.0f * m_pulseElapsed)) * 0.5f;
	}

	SetRunTimeAlpha(alpha);

	m_pulseElapsed += elapsed;
}

void TDaVinciMenuItem::XML_Serialize(TXMLPropertyFormatter& f)
{
	TLineWrappedTextScreenItem::XML_Serialize(f);

	f.XML_Attr("OnColor", m_onColor);
	f.XML_Attr("OffColor", m_offColor);
}



TDaVinciMenuHighlight::TDaVinciMenuHighlight(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_fadeRate(8.0f), m_startOffset(0.0f), m_targetOffset(0.0f)
{


}

void TDaVinciMenuHighlight::Init()
{


	m_pGlowLeft = FindChild(TIDStringLiteral("MenuHighlightGlowLeft"));
	m_pGlowRight = FindChild(TIDStringLiteral("MenuHighlightGlowRight"));
}

void TDaVinciMenuHighlight::OnScreenSetFocus()
{


	m_bTriggered = false;

	if (m_pGlowRight && m_pGlowLeft)
	{
		m_pGlowLeft->SetRunTimeAlpha(0.0f);
		m_pGlowRight->SetRunTimeAlpha(0.0f);
	}
}

void TDaVinciMenuHighlight::SetVisible(bool visible)
{
	TNewScreenItem::SetVisible(visible);
	SetChildrenVisible(visible);
}

void TDaVinciMenuHighlight::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);
	SetChildrenAlpha(alpha);
}

// UNWRITTEN: void TDaVinciMenuHighlight::Tick(float elapsed)
// {
//   float t;
//   float lastT;
//   TVector2 originalPosition;


























// }
























TDaVinciQuestionMenuItem::TDaVinciQuestionMenuItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciMenuItem(pGui, pParent)
{

}

// UNWRITTEN: void TDaVinciQuestionMenuItem::Tick(float elapsed)
// {









// }

void TDaVinciQuestionMenuItem::Trigger(ITeabingCryptexPuzzleTrigger* pPuzzle, localization::TText text, unsigned short answerIndex)
{
	m_pPuzzle = pPuzzle;
	m_inputCountdown = 1.0f;
	m_answerIndex = answerIndex;
	SetText(text);
}

void TDaVinciQuestionMenuItem::OnSetFocus()
{
	TDaVinciMenuItem::OnSetFocus();
	m_inputCountdown = 0.1f;
}





































TDaVinciResizableWindow::TDaVinciResizableWindow(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_resizedHeight(0), m_resizedWidth(0)
{


}

// UNWRITTEN: void TDaVinciResizableWindow::Init()
// {













// }

void TDaVinciResizableWindow::SetRunTimeAlpha(float alpha)
{
	TNewScreenItem::SetRunTimeAlpha(alpha);
	SetChildrenAlpha(alpha);
}

void TDaVinciResizableWindow::SetVisible(bool visible)
{
	TNewScreenItem::SetVisible(visible);
	SetChildrenVisible(visible);
}

void TDaVinciResizableWindow::ResizeHeight(int newHeight)
{
	m_resizedHeight = newHeight;
	UpdateSize();
}







// UNWRITTEN: void TDaVinciResizableWindow::UpdateSize()
// {
//   float defaultWidth;
//   float defaultHeight;
//   float widthScale;
//   float heightScale;















// }

void TDaVinciResizableWindow::XML_Serialize(TXMLPropertyFormatter& f)
{
	TNewScreenItem::XML_Serialize(f);

	f.XML_Attr("DefaultHeight", m_resizedHeight);
	f.XML_Attr("DefaultWidth", m_resizedWidth);
}



TDaVinciResizableBackgroundWindow::TDaVinciResizableBackgroundWindow(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciResizableWindow(pGui, pParent)
{

}

void TDaVinciResizableBackgroundWindow::Init()
{
	m_pInside = rtti_cast<TTextureScreenItem>(FindChild(TIDStringLiteral("WindowInside")));
	TDaVinciResizableWindow::Init();
}

// UNWRITTEN: void TDaVinciResizableBackgroundWindow::UpdateSize()
// {
//   float heightScale;








// }





GUI_IMPLEMENT_SCRIPT(ITriggerXMLFile, ITrigger)
ITriggerXMLFile::ITriggerXMLFile()
	: m_pTriggerWhenFinished(0), m_pTriggerWhenPageNext(0)
{


}

bool ITriggerXMLFile::Init()
{
	if (ITrigger::Init() == false)
		return false;

	if (IDaVinciGameShell::GetInstance()->LoadXMLFile(m_xmlFileName.GetBufPtr(), true) == false)
	{

		return false;
	}

	m_xmlName = m_xmlFileName;
	m_xmlName.Path_StripPath();
	m_xmlName.Path_StripExt();

	return true;
}

// UNWRITTEN: void ITriggerXMLFile::Trigger()
// {
//   TNewGui* pGui;






















// }

void ITriggerXMLFile::Prop_Serialize()
{
	ITrigger::Prop_Serialize();
	__s_ITriggerXMLFileScriptDef.Prop_AddStr("XML File", m_xmlFileName, 0);
	__s_ITriggerXMLFileScriptDef.Prop_AddIDStr("Text Tag", m_onscreenTextTag, 0);
	__s_ITriggerXMLFileScriptDef.Prop_AddInst("Trigger When Finished", m_pTriggerWhenFinished, 0);
	__s_ITriggerXMLFileScriptDef.Prop_AddInst("Trigger When Page Turned", m_pTriggerWhenPageNext, 0);
}




GUI_IMPLEMENT_SCRIPT(ITriggerPuzzleAnimation, ITrigger)
ITriggerPuzzleAnimation::ITriggerPuzzleAnimation()
	: m_pTriggerWhenFinished(0)
{


}

bool ITriggerPuzzleAnimation::Init()
{

	return ITrigger::Init() != false;


}

// UNWRITTEN: void ITriggerPuzzleAnimation::Trigger()
// {








// }

void ITriggerPuzzleAnimation::Prop_Serialize()
{
	ITrigger::Prop_Serialize();
	__s_ITriggerPuzzleAnimationScriptDef.Prop_AddIDStr("Text Tag", m_textTag, 0);
	__s_ITriggerPuzzleAnimationScriptDef.Prop_AddInst("Trigger When Finished", m_pTriggerWhenFinished, 0);
}

// UNWRITTEN: void ITriggerPuzzleAnimation::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList)
// {


// }




GUI_IMPLEMENT_SCRIPT(IPuzzleHint, IEntity)
IPuzzleHint::IPuzzleHint()
	: m_currentHintIndex(1), m_maxHints(3), m_playingThread(0)
{

	managerFlags |= 0x408;
}

bool IPuzzleHint::Init()
{

	return IEntity::Init() != 0;


}

// UNWRITTEN: void IPuzzleHint::Tick(const TGTickParams& params)
// {


























// }

// bool IPuzzleHint::IsHintValid() // NONMATCHING: needs TDialogueEngine::IsDialogueLineValid in DialogueEngine.h
// {
// 	TString typeTag("HNT");
// 	TString listenerTag("");
// 	TString speakerTag("");
// 	TString lineID("");

// 	lineID.Set("%d", m_currentHintIndex);
// 	lineID.Append(m_hintIdentifier);
// 	lineID.Append("1");

// 	return TGO::Interface_DialogueEngine()->IsDialogueLineValid(0, typeTag, m_lineTag, listenerTag, speakerTag, lineID);
// }

// UNWRITTEN: void IPuzzleHint::Trigger()
// {
//   TString typeTag;
//   TString listenerTag;
//   TString speakerTag;
//   TString lineID;

































// }

void IPuzzleHint::Prop_Serialize()
{
	IEntity::Prop_Serialize();

	__s_IPuzzleHintScriptDef.Prop_AddStr("Hint Identifier", m_hintIdentifier, 0);
	__s_IPuzzleHintScriptDef.Prop_AddStr("Line Tag", m_lineTag, 0);
	__s_IPuzzleHintScriptDef.Prop_AddInt("Max Hints", m_maxHints, 0, 1, 10);
}
