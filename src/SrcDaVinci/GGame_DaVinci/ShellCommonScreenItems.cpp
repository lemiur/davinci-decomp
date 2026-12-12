#include "ShellCommonScreenItems.h"

#include "InstanceManager.h"


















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

// UNWRITTEN: void TDarkeningVeil::XML_Serialize(TXMLPropertyFormatter& f)
// {







// }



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

// UNWRITTEN: void TDPadIcon::Init()
// {










// }

void TDPadIcon::SetRunTimeAlpha(float alpha) // NONMATCHING: needs the PS2 float clamp in StdMath.h
{
	TNewScreenItem::SetRunTimeAlpha(alpha);
	SetChildrenAlpha(alpha);
}

// UNWRITTEN: void TDPadIcon::SetVisible(bool visible)
// {









// }

// UNWRITTEN: void TDPadIcon::SetHierarchyVisible(bool visible)
// {




// }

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

	m_eTextJustification = TEXT_LEFT;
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

// UNWRITTEN: TButtonPrompt::~TButtonPrompt()
// {





// }

// UNWRITTEN: void TButtonPrompt::Init()
// {
//   float scale;
//   TString filename;
//   TString filenameAlt;
//   void* texture;
//   TText localizedText;



















































































































































































































// }

// UNWRITTEN: void TButtonPrompt::SetTextureIndex(int index)
// {







// }

// UNWRITTEN: void TButtonPrompt::SetAlpha(float alpha)
// {














// }

// UNWRITTEN: void TButtonPrompt::Tick(float elapsed)
// {











// }

// UNWRITTEN: void TButtonPrompt::SetText(TIDString text)
// {
//   TText localizedText;


// }

// UNWRITTEN: void TButtonPrompt::SetText(localization::TText text)
// {


// }





void TButtonPrompt::SetText(const unsigned char* text)
{
	if (m_textItem)
		m_textItem->SetText(text);
}

// UNWRITTEN: void TButtonPrompt::SetTextureText(localization::TText text)
// {








// }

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
	m_eTextJustification = TEXT_LEFT;

	m_textItem = 0;
	m_texture = 0;
}

// UNWRITTEN: TAsciiTextureCombo::~TAsciiTextureCombo()
// {


// }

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

// UNWRITTEN: void TFadingButtonPrompt::Tick(float elapsed)
// {


// }

void TFadingButtonPrompt::Hide()
{
	SetText(TIDString());
}

void TFadingButtonPrompt::UpdateText(TIDString text)
{
	m_fader.SetText(text);
}




TDaVinciTitleItem::TDaVinciTitleItem(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs TTextModified in StdGlobal headers
	: TTextScreenItem(pGui, pParent), m_maxAnimationTime(0.02f), m_currentIndex(0),
	  m_bTriggerOnScreenFocus(true)
{

}

// UNWRITTEN: void TDaVinciTitleItem::Init()
// {








// }

// UNWRITTEN: void TDaVinciTitleItem::OnScreenSetFocus()
// {




// }

// UNWRITTEN: void TDaVinciTitleItem::Trigger()
// {






// }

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

// UNWRITTEN: void TDaVinciMenuItem::OnNavigateDown()
// {






// }

// UNWRITTEN: void TDaVinciMenuItem::OnNavigateUp()
// {






// }

// UNWRITTEN: unsigned char TDaVinciMenuItem::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {














// }

// UNWRITTEN: void TDaVinciMenuItem::Tick(float elapsed)
// {
//   float alpha;











// }

// UNWRITTEN: void TDaVinciMenuItem::XML_Serialize(TXMLPropertyFormatter& f)
// {




// }



TDaVinciMenuHighlight::TDaVinciMenuHighlight(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_fadeRate(8.0f), m_startOffset(0.0f), m_targetOffset(0.0f)
{


}

void TDaVinciMenuHighlight::Init()
{


	m_pGlowLeft = FindChild(TIDStringLiteral("MenuHighlightGlowLeft"));
	m_pGlowRight = FindChild(TIDStringLiteral("MenuHighlightGlowRight"));
}

// UNWRITTEN: void TDaVinciMenuHighlight::OnScreenSetFocus()
// {









// }

void TDaVinciMenuHighlight::SetVisible(bool visible)
{
	TNewScreenItem::SetVisible(visible);
	SetChildrenVisible(visible);
}

void TDaVinciMenuHighlight::SetRunTimeAlpha(float alpha) // NONMATCHING: needs the PS2 float clamp in StdMath.h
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

// UNWRITTEN: void TDaVinciQuestionMenuItem::Trigger(ITeabingCryptexPuzzleTrigger* pPuzzle, localization::TText text, unsigned short answerIndex)
// {




// }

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

void TDaVinciResizableWindow::SetRunTimeAlpha(float alpha) // NONMATCHING: needs the PS2 float clamp in StdMath.h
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

// UNWRITTEN: void TDaVinciResizableWindow::XML_Serialize(TXMLPropertyFormatter& f)
// {




// }



TDaVinciResizableBackgroundWindow::TDaVinciResizableBackgroundWindow(TNewGui* pGui, TNewScreenItem* pParent)
	: TDaVinciResizableWindow(pGui, pParent)
{

}

// UNWRITTEN: void TDaVinciResizableBackgroundWindow::Init()
// {


// }

// UNWRITTEN: void TDaVinciResizableBackgroundWindow::UpdateSize()
// {
//   float heightScale;








// }





// UNWRITTEN: char* ITriggerXMLFile::GetScriptName() const { }
// UNWRITTEN: ITriggerXMLFile::ITriggerXMLFile()
// {



// }

// UNWRITTEN: unsigned char ITriggerXMLFile::Init()
// {














// }

// UNWRITTEN: void ITriggerXMLFile::Trigger()
// {
//   TNewGui* pGui;






















// }

// UNWRITTEN: void ITriggerXMLFile::Prop_Serialize()
// {





// }




// UNWRITTEN: char* ITriggerPuzzleAnimation::GetScriptName() const { }
// UNWRITTEN: ITriggerPuzzleAnimation::ITriggerPuzzleAnimation()
// {



// }

// UNWRITTEN: unsigned char ITriggerPuzzleAnimation::Init()
// {




// }

// UNWRITTEN: void ITriggerPuzzleAnimation::Trigger()
// {








// }

// UNWRITTEN: void ITriggerPuzzleAnimation::Prop_Serialize()
// {



// }

// UNWRITTEN: void ITriggerPuzzleAnimation::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList)
// {


// }




GUI_IMPLEMENT_SCRIPT(IPuzzleHint, IEntity)
// UNWRITTEN: IPuzzleHint::IPuzzleHint()
// {



// }

bool IPuzzleHint::Init()
{

	return IEntity::Init() != 0;


}

// UNWRITTEN: void IPuzzleHint::Tick(const TGTickParams& params)
// {


























// }

// UNWRITTEN: unsigned char IPuzzleHint::IsHintValid()
// {
//   TString typeTag;
//   TString listenerTag;
//   TString speakerTag;
//   TString lineID;






// }

// UNWRITTEN: void IPuzzleHint::Trigger()
// {
//   TString typeTag;
//   TString listenerTag;
//   TString speakerTag;
//   TString lineID;

































// }

// UNWRITTEN: void IPuzzleHint::Prop_Serialize()
// {





// }
