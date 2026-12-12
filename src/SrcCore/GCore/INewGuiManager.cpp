#include "INewGuiManager.h"
#include "StdMathTrig.h"
#include "InstanceManager.h"
#include "GOTypes.h"
enum { GUI_RENDER_FLAGS = 0x2360, GUI_MANAGER_FLAGS = 0x100408 };
float TNewScreenItem::m_globalAlphaScale = 1.0f;
static TRGBA s_defaultColor;







// Deferred inlining expands later navigation helpers. Bottom-up inlining reproduces GetAllChildren.
// flags: -inline deferred,auto,level=8,bottomup

enum { GUI_LEFT = 38, GUI_RIGHT, GUI_UP, GUI_DOWN, GUI_ACCEPT, GUI_BACK = 45 };














// UNWRITTEN: TNewScreenItem* TNewScreenItemController::operator()(TXMLPropertyFormatter& f, const char* name) const
// {

















// }



















void TScreenItemHelper::Stop() // NONMATCHING: helper removal passes this through a different stack slot
{
	m_pScreenItem->OnHelperFinished(this);
	m_pScreenItem->m_dHelperList.Remove(m_pScreenItem->m_dHelperList.Idx(this));
	delete this;
}


TScreenItemPulser::TScreenItemPulser(TNewScreenItem* pScreenItem)

	: TScreenItemHelper(pScreenItem)
{

}

void TScreenItemPulser::Start(float pulseSpeed, float minPulseAlpha)
{
	m_pulseSpeed = pulseSpeed;
	m_minPulseAlpha = minPulseAlpha;
	m_totalElapsed = 0.0f;
}

void TScreenItemPulser::Tick(float elapsed)
{


	m_totalElapsed += elapsed;

	float maxPulse = 1.0f - m_minPulseAlpha;

	float pulse = 0.5f * (1.0f + MCos(m_totalElapsed * m_pulseSpeed));

	m_pScreenItem->SetRunTimeAlpha(m_minPulseAlpha + maxPulse * pulse);
}



TScreenItemFader::TScreenItemFader(TNewScreenItem* pScreenItem)
	: TScreenItemHelper(pScreenItem), m_fadeTime(0.0f), m_totalElapsed(0.0f),
	  m_startAlpha(0.0f), m_targetAlpha(0.0f)
{
}
void TScreenItemFader::Start(float fadeTime, float targetAlpha)
{
	m_fadeTime = fadeTime;
	m_totalElapsed = 0.0f;

	m_startAlpha = m_pScreenItem->GetAlpha();
	m_targetAlpha = targetAlpha;
}

void TScreenItemFader::Tick(float elapsed)
{


	m_totalElapsed += elapsed;

	if (m_totalElapsed < m_fadeTime)
	{

		m_pScreenItem->SetRunTimeAlpha(m_startAlpha + (m_totalElapsed / m_fadeTime) * (m_targetAlpha - m_startAlpha));
	}
	else
	{
		m_pScreenItem->SetRunTimeAlpha(m_targetAlpha);
		Stop();
	}
}











































































































// UNWRITTEN: void TPlatformScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {














// }



TNewScreenItem::TNewScreenItem(TNewGui* pGui, TNewScreenItem* pParent)
	: m_excludeFromHierarchyVisibleFalse(false), m_excludeFromHierarchyVisibleTrue(false),
	  m_startAlpha(1.0f), m_runTimeAlpha(1.0f), m_horizontalOffset(0.0f), m_verticalOffset(0.0f),
	  m_bIsVisible(true)
{

	m_pParentGui = pGui;
	m_pParentScreenItem = pParent;

	m_renderPosition.x = 0.0f;
	m_renderPosition.y = 0.0f;

}

TNewScreenItem::~TNewScreenItem()
{
	m_pParentGui = 0;
	m_pParentScreenItem = 0;

	m_dChildList.Clear();

	ClearAndDelete(m_dHelperList);
}

// UNWRITTEN: void TNewScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {


















// }
bool TNewScreenItem::IsFocus() const

{
	if (m_pParentGui == 0)
		return false;

	if (m_pParentGui->m_pFocusScreenItem == this)
		return true;

	return false;
}

void TNewScreenItem::GetBaseRenderPosition(TVector2& renderPosition) const
{
	renderPosition = m_renderPosition;


	if (m_pParentScreenItem)
	{

		TVector2 parentPosition;
	m_pParentScreenItem->GetRenderPosition(parentPosition);

		renderPosition.x += parentPosition.x;
		renderPosition.y += parentPosition.y;
	}
}

void TNewScreenItem::GetParentRenderPosition(TVector2& renderPosition) const
{

	if (m_pParentScreenItem)
	{

		TVector2 parentPosition;
		m_pParentScreenItem->GetRenderPosition(parentPosition);

		renderPosition = parentPosition;
	}
}

void TNewScreenItem::GetRenderPosition(TVector2& renderPosition) const
{
	GetBaseRenderPosition(renderPosition);
	renderPosition.x += m_horizontalOffset;
	renderPosition.y += m_verticalOffset;
}

void TNewScreenItem::GetDefaultRenderPosition(TVector2& renderPosition) const
{
	renderPosition = m_renderPosition;
}

void TNewScreenItem::SetHierarchyVisible(bool visible)
{
	SetVisible(visible);
	for (int i = 0; i < m_dChildList.Length(); ++i)
	{
		TNewScreenItem* child = m_dChildList[i];
		if (visible == true && child->m_excludeFromHierarchyVisibleTrue)
			continue;
		if (visible == false && child->m_excludeFromHierarchyVisibleFalse)
			continue;

		child->SetHierarchyVisible(visible);
	}
}

void TNewScreenItem::SetRenderPosition(int x, int y)
{
	m_renderPosition.x = x;
	m_renderPosition.y = y;
}



INewGuiManager* TNewScreenItem::GetManager() const
{
	return m_pParentGui->m_pGuiMan;
}

void TNewScreenItem::OnNavigateDown()
{
	m_pParentGui->SetFocus(m_navigateDownScreenItem);
}

void TNewScreenItem::OnNavigateUp()
{
	m_pParentGui->SetFocus(m_navigateUpScreenItem);
}

void TNewScreenItem::OnNavigateLeft()
{
	m_pParentGui->SetFocus(m_navigateLeftScreenItem);
}

void TNewScreenItem::OnNavigateRight()
{
	m_pParentGui->SetFocus(m_navigateRightScreenItem);
}






void TNewScreenItem::OnNavigateNextPage() { m_pParentGui->m_pScreen->StartTransitionOut(m_navigateNextPage); }


void TNewScreenItem::OnNavigateNextItem()
{
	m_pParentGui->SetFocus(m_navigateNextItem);
}

void TNewScreenItem::OnNavigatePreviousPage()
{
	TNewGui* lastPage = GetManager()->GetLastGui();

	if (lastPage)
	{



		m_pParentGui->m_pScreen->StartTransitionOut(lastPage->GetName());
	}
}

bool TNewScreenItem::ProcessInput(COMMAND command, INPUT_STREAM)
{
	if (command == GUI_DOWN && (m_navigateDownScreenItem == TIDString()) == false)
	{
		OnNavigateDown();
		return true;
	}

	if (command == GUI_UP && (m_navigateUpScreenItem == TIDString()) == false)
	{
		OnNavigateUp();
		return true;
	}

	if (command == GUI_LEFT && (m_navigateLeftScreenItem == TIDString()) == false)
	{
		OnNavigateLeft();
		return true;
	}

	if (command == GUI_RIGHT && (m_navigateRightScreenItem == TIDString()) == false)
	{
		OnNavigateRight();
		return true;
	}

	if (command == GUI_ACCEPT && (m_navigateNextPage == TIDString()) == false)
	{
		OnNavigateNextPage();
		return true;
	}

	if (command == GUI_ACCEPT && (m_navigateNextItem == TIDString()) == false)
	{
		OnNavigateNextItem();
		return true;
	}

	if (command == GUI_BACK && GetManager()->GetLastGui())
	{
		OnNavigatePreviousPage();
		return true;
	}

	return false;
}

void TNewScreenItem::GetAllChildren(TArray<TNewScreenItem*>& dChildren, bool includeParent)
{
	for (int i = 0; i < m_dChildList.Length(); ++i)
		m_dChildList[i]->GetAllChildren(dChildren, true);

	if (includeParent == true)
		dChildren.Add(this);
}

TNewScreenItem* TNewScreenItem::FindChild(const char* childName) const
{
	return FindChild(TIDStringLiteral(childName));
}

TNewScreenItem* TNewScreenItem::FindChild(TIDString childName) const
{
	if (m_dChildList.Length() <= 0)
		return 0;
	for (int i = 0; i < m_dChildList.Length(); ++i)
	{

		if (m_dChildList[i]->m_name == childName)
			return m_dChildList[i];
	}



	for (int i = 0; i < m_dChildList.Length(); ++i)
	{
		if (TNewScreenItem* child = m_dChildList[i]->FindChild(childName))
			return child;
	}

	return 0;
}

void TNewScreenItem::Tick(float elapsed)
{

	for (int i = 0; i < m_dHelperList.Length(); ++i)
	{
		m_dHelperList[i]->Tick(elapsed);
	}
}

TRGBA TNewScreenItem::GetBasicTRGBA() const // NONMATCHING: color copy and alpha multiplication use different registers
{
	TRGBA color(1.0f, 1.0f, 1.0f, 1.0f);
	color.a *= GetAlpha();
	return color;
}










unsigned int TNewScreenItem::GetRenderFlags() const { return GUI_RENDER_FLAGS; }

void TNewScreenItem::SetChildrenAlpha(float alpha)
{
	TArray<TNewScreenItem*> dChildren;
	GetAllChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); ++i)
		dChildren[i]->SetRunTimeAlpha(alpha);
}

void TNewScreenItem::SetChildrenVisible(bool bVisible)
{
	TArray<TNewScreenItem*> dChildren;
	GetAllChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); ++i)
		dChildren[i]->SetVisible(bVisible);
}

void TNewScreenItem::AddScreenItemHelper(TScreenItemHelper* pHelper)
{
	m_dHelperList.Add(pHelper);
}







void TNewScreenItem::GetItemBounds(TVector2&, TVector2&) { }








// UNWRITTEN: void TFadingScreenItem::Tick(float elapsed)
// {
//   float alpha;









































// }

void TFadingScreenItem::StartFade(float fadeTime, float fadeStart, float fadeDest, bool sinfade, bool pulse)
{
	m_currentAlpha = GetAlpha();
	SetRunTimeAlpha(fadeStart);
	m_fadeTime = fadeTime;
	m_fadeDiff = fadeDest - fadeStart;
	m_fadeElapsed = 0.0f;
	m_sinFade = sinfade;
	m_pulse = pulse;
	m_doneFading = false;
}

void TFadingScreenItem::Reset(float alpha)
{
	if (alpha == -1.0f)
	{
		SetRunTimeAlpha(m_currentAlpha);
		SetChildrenAlpha(m_currentAlpha);
	}
	else
	{
		SetRunTimeAlpha(alpha);
		SetChildrenAlpha(alpha);
	}
	m_fadeTime = 0.0f;
	m_fadeDiff = 0.0f;
	m_fadeElapsed = 0.0f;
	m_sinFade = false;
	m_pulse = false;
	m_doneFading = false;
}



TTextScreenItem::TTextScreenItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_text(0), m_eTextJustification(TEXT_LEFT), m_scale(1.0f),
	  m_fontID(0), m_colorID(0), m_rotation(0), m_bRenderDropShadow(false)
{


}

TTextScreenItem::~TTextScreenItem()
{
	m_text = 0;
}

// UNWRITTEN: void TTextScreenItem::SetText(TIDString text)
// {
//   TText localizedText;

// }
// UNWRITTEN: void TTextScreenItem::SetText(localization::TText text)
// {


// }








void TTextScreenItem::SetText(const unsigned char* text) { m_text = text; }






void TTextScreenItem::SetColorID(short colorID) { m_colorID = colorID; }



const TRGBA& TTextScreenItem::GetColor() const { return GetManager()->GetColor(m_colorID); }


// UNWRITTEN: float TTextScreenItem::GetWidth() const
// {




// }

void TTextScreenItem::HandleJustification(TVector2& location) // NONMATCHING: center case lacks the second constant load and divide delay
{

	if (m_eTextJustification == TEXT_LEFT)
		return;

	float width = GetWidth();

	switch (m_eTextJustification)
	{
	case TEXT_RIGHT:
		location.x -= width;
		break;
	case TEXT_CENTER:
		location.x -= width / 2.0f;

	}
}

// UNWRITTEN: void TTextScreenItem::Render()
// {
//   TVector2 location;





























// }

// UNWRITTEN: void TTextScreenItem::GetItemBounds(TVector2& min, TVector2& max)
// {
//   TVector2 location;
//   float height;
//   float width;








// }

// UNWRITTEN: void TTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {
//   TString fontName;
//   TText localizedText;






















// }


















// UNWRITTEN: void TScaledTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {




// }





TLineWrappedTextScreenItem::TLineWrappedTextScreenItem(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs TLineWrappedText in StdGlobalLineWrappedText.h
	: TTextScreenItem(pGui, pParent), m_pLineBreakCallback(0), m_pCustomGlyphCallback(0),
	  m_maxWidth(100), m_lineHeightOverride(0)
{

}

// UNWRITTEN: void TLineWrappedTextScreenItem::SetText(TIDString text)
// {
//   TText localizedText;


// }

// UNWRITTEN: void TLineWrappedTextScreenItem::SetText(localization::TText text)
// {
//   int tempWidth;
//   int fontID;







// }




// UNWRITTEN: void TLineWrappedTextScreenItem::SetText(const unsigned char* text, int textLength)
// {
//   int tempWidth;
//   int fontID;







// }

// UNWRITTEN: float TLineWrappedTextScreenItem::GetWidth() const
// {

// }

// UNWRITTEN: void TLineWrappedTextScreenItem::Render()
// {
//   TVector2 location;
//   unsigned char bCenterJustify;
//   unsigned char bRightJustify;
























// }

// UNWRITTEN: void TLineWrappedTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {





// }



TAsciiTextScreenItem::TAsciiTextScreenItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_eTextJustification(TEXT_LEFT), m_fontID(0), m_colorID(0),
	  m_bRenderDropShadow(false)
{
	m_text = "";
}

void TAsciiTextScreenItem::ReplaceLastChar(const TString& text)
{
	if (m_text.Length() == 0)
		AppendText(text);
	else
	{
		char lastChar = (*text)[text.Length() - 1];
		m_text.ReplaceSingleCharacter(m_text.Length() - 1, lastChar);
	}
}

void TAsciiTextScreenItem::Backspace()
{
	m_text.SetLength(m_text.Length() - 2);
}

void TAsciiTextScreenItem::AppendText(const TString& text)
{
	m_text.Append(text);
}

void TAsciiTextScreenItem::SetText(const TString& text)
{
	m_text = text;
}






void TAsciiTextScreenItem::SetColorID(short colorID) { m_colorID = colorID; }



const TRGBA& TAsciiTextScreenItem::GetColor() const { return GetManager()->GetColor(m_colorID); }





















// UNWRITTEN: void TAsciiTextScreenItem::Render()
// {
//   TVector2 location;


















// }

// UNWRITTEN: void TAsciiTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {
//   TString fontName;















// }












// UNWRITTEN: TNewTexture::TNewTexture(void* texture)
// {
//   TImage* pImage;










// }
TNewTexture::TNewTexture(void* texture, unsigned short width, unsigned short height)
	: m_renderOffset(0.0f, 0.0f),
	  m_textureHandle(texture),
	  m_width(width),
	  m_height(height),
	  m_bXBoxOnly(false),
	  m_bPS2Only(false),
	  m_bPCOnly(false),
	  m_bDelayedInit(false)
{

}

// UNWRITTEN: TNewTexture::~TNewTexture()
// {


// }

// UNWRITTEN: void TNewTexture::XML_Serialize(TXMLPropertyFormatter& f)
// {








// }




























































void TNewTexture::Callback_Loaded(void* handle, int width, int height, void* pData)
{
	TNewTexture* pDst = static_cast<TNewTexture*>(pData);
	pDst->m_textureHandle = handle;

	if (!pDst->m_width)
		pDst->m_width = width;

	if (!pDst->m_height)
		pDst->m_height = height;
}









































// UNWRITTEN: void TNewGuiColor::XML_Serialize(TXMLPropertyFormatter& f)
// {




// }






TTextureScreenItem::TTextureScreenItem(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_renderChangeParameters(false), m_heightScale(1.0f),
	  m_widthScale(1.0f), m_rotation(0.0f), m_textureIndex(0), m_bFlippedHorizontally(false),
	  m_bFlippedVertically(false)
{

}

TTextureScreenItem::~TTextureScreenItem()
{
	ClearTextureList();
}

void TTextureScreenItem::ClearTextureList()
{
	if (m_dTextureList.Length() > 0)
		ClearAndDelete(m_dTextureList);
}

// UNWRITTEN: void TTextureScreenItem::Init()
// {
//   int i;







// }

// UNWRITTEN: void TTextureScreenItem::DelayedInitTextures()
// {
//   int i;




// }

// UNWRITTEN: void TTextureScreenItem::UnInitTextures()
// {
//   int i;




// }

// UNWRITTEN: void TTextureScreenItem::GetTextureCoordinates(TGuiTextureCoordinates& textureCoordinates) const
// {
//   float width;
//   float height;











// }

void TTextureScreenItem::SetCurrentTextureRenderOffset(float x, float y)
{
	TVector2& offset = m_dTextureList[m_textureIndex]->m_renderOffset;
	offset.x = x;
	offset.y = y;
}

void TTextureScreenItem::GetUVParams(TGuiUVParams& uvParams) const
{
	uvParams.MinU = 0.0f;
	uvParams.MinV = 0.0f;
	uvParams.MaxV = uvParams.MaxU = 1.0f;

}

// UNWRITTEN: void TTextureScreenItem::GetColorCoordinates(TGuiColorCoordinates& colorCoordinates) const
// {




// }

void TTextureScreenItem::HandleTextureFlipping(TGuiUVParams& uvParams)
{
	if (m_bFlippedHorizontally == true)
	{
		float temp = uvParams.MinU;
		uvParams.MinU = uvParams.MaxU;
		uvParams.MaxU = temp;
	}

	if (m_bFlippedVertically == true)
	{
		float temp = uvParams.MinV;
		uvParams.MinV = uvParams.MaxV;
		uvParams.MaxV = temp;
	}
}

// UNWRITTEN: void TTextureScreenItem::HandleTextureRotation(TGuiTextureCoordinates& textureCoordinates)
// {
//   float width;
//   float height;
//   float centerX;
//   float centerY;
//   float half_w;
//   float half_h;













// }

// UNWRITTEN: void TTextureScreenItem::Render()
// {
//   TNewTexture* pCurrentTexture;
//   TGuiUVParams uvParams;
//   TGuiTextureCoordinates textureCoordinates;
//   TGuiColorCoordinates colorCoordinates;
//   unsigned int renderFlags;





























// }







void TTextureScreenItem::SetTextureIndex(unsigned short index) { m_textureIndex = index; }































TNewTexture* TTextureScreenItem::GetCurrentTexture() const
{
	return m_dTextureList[m_textureIndex];
}

float TTextureScreenItem::GetWidth() const
{
	return m_widthScale * GetCurrentTexture()->m_width;
}

float TTextureScreenItem::GetHeight() const
{
	return m_heightScale * GetCurrentTexture()->m_height;
}

void TTextureScreenItem::SetWidth(unsigned short width)
{
	GetCurrentTexture()->m_width = width;
}

void TTextureScreenItem::SetHeight(unsigned short height)
{
	GetCurrentTexture()->m_height = height;
}











void TTextureScreenItem::RemoveTexture(TNewTexture* pTexture)
{
	m_dTextureList.RemoveItem(pTexture);
}














// UNWRITTEN: void TTextureScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {











// }

// UNWRITTEN: void TTextureScreenItem::GetItemBounds(TVector2& min, TVector2& max)
// {
//   TGuiTextureCoordinates textureCoordinates;
//   TNewTexture* pCurrentTexture;
















// }









// UNWRITTEN: void TColoredTexture::Init()
// {



// }

TRGBA TColoredTexture::GetBasicTRGBA() const // NONMATCHING: color component loads and alpha calculation are ordered differently
{
	TRGBA color = m_color.m_trgba;
	color.a *= GetAlpha();
	return color;
}

// UNWRITTEN: void TColoredTexture::XML_Serialize(TXMLPropertyFormatter& f)
// {



// }



TTiledTexture::TTiledTexture(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_numberToTileHorizontally(0), m_numberToTileVertically(0),
	  m_verticalTileOffset(0), m_horizontalTileOffset(0)
{

}

// UNWRITTEN: void TTiledTexture::Render()
// {
//   TGuiUVParams uvParams;
//   TGuiTextureCoordinates textureCoordinates;
//   TGuiTextureCoordinates preRenderCoordinates;
//   TGuiColorCoordinates colorCoordinates;
//   unsigned int renderFlags;
//   float widthBetweenTiles;
//   float heightBetweenTiles;
//   float originalUpperLeftY;
//   float originalUpperRightY;
//   float originalLowerLeftY;
//   float originalLowerRightY;
//   int i;
//   int j;



















































// }

// UNWRITTEN: void TTiledTexture::XML_Serialize(TXMLPropertyFormatter& f)
// {







// }










// UNWRITTEN: TMeshScreenItem::~TMeshScreenItem()
// {





// }

// UNWRITTEN: void TMeshScreenItem::Init()
// {
//   TGMMeshSpec spec;






// }

// UNWRITTEN: void TMeshScreenItem::SetMesh(const TGMMeshSpec& spec, TObjectLightingState* lightState)
// {






















// }

void TMeshScreenItem::Tick(float elapsed)
{
	TNewScreenItem::Tick(elapsed);

	m_elapsedSinceLastRender += elapsed;
}

// UNWRITTEN: void TMeshScreenItem::Render()
// {
//   TRGBA color;
//   unsigned int flags;
//   TMatrix4 camMtx;
//   TMatrix4 rotMtx;
//   TVector2 renderPosition;
//   int screenWidth;
//   int screenHeight;
//   TMatrix4 meshWorld;
//   short tempMaxApplyLight;














































// }

// UNWRITTEN: void TMeshScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {





// }



TGuiScreen::TGuiScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TNewScreenItem(pGui, pParent), m_transitionOnFocus(true), m_totalElapsed(0.0f),
	  m_transitionTime(0.25f), m_transitionState(TRANSITION_NONE)
{

	m_processInput = false;
}

// UNWRITTEN: void TGuiScreen::XML_Serialize(TXMLPropertyFormatter& f)
// {










// }




bool TGuiScreen::ProcessInput(COMMAND, INPUT_STREAM) { return m_processInput; }



void TGuiScreen::Tick(float elapsed) { TransitionTick(elapsed); }


void TGuiScreen::TransitionTick(float elapsed)
{
	m_totalElapsed += elapsed;

	if (m_totalElapsed < m_transitionTime)
		return;

	if (m_transitionState == TRANSITION_IN)
	{
		OnTransitionInCompleted();
	}
	else if (m_transitionState == TRANSITION_OUT)
	{
		OnTransitionOutCompleted();
	}

	m_transitionState = TRANSITION_NONE;
}

void TGuiScreen::OnSetFocus()
{
	if (m_transitionOnFocus)
		StartTransitionIn();
}

void TGuiScreen::StartTransitionIn()
{
	m_totalElapsed = 0.0f;
	m_transitionState = TRANSITION_IN;
}

void TGuiScreen::StartTransitionOut(TIDString nextScreen)
{
	m_totalElapsed = 0.0f;
	m_transitionState = TRANSITION_OUT;
	m_nextScreen = nextScreen;
}

void TGuiScreen::SetFirstFocus()
{
	m_pParentGui->SetFocus(m_firstFocus);
}

void TGuiScreen::OnTransitionInCompleted()
{
	SetFirstFocus();

	TArray<TNewScreenItem*> dGlobalList;

	dGlobalList.Add(m_pParentGui->m_dScreenItemGlobalList);

	int length = dGlobalList.Length();

	for (int i = 0; i < length; ++i)
		dGlobalList[i]->OnScreenTransitionInCompleted();
}

void TGuiScreen::OnTransitionOutCompleted()
{
	if (m_nextScreen == TIDString())
		return;

	TNewGui* lastScreen = GetManager()->GetLastGui();


	if (lastScreen && lastScreen->m_name == m_nextScreen)
	{
		GetManager()->PopScreen();
	}
	else
	{
		m_pParentGui->m_pGuiMan->PushScreen(m_pParentGui);
	}

	GetManager()->SwitchToGui(m_nextScreen);
}









// UNWRITTEN: void TGuiDynamicLoadingScreen::OnScreenSetFocus()
// {
//   TArray dChildren;
//   int i;
























// }

// UNWRITTEN: void TGuiDynamicLoadingScreen::OnScreenRemoveFocus()
// {
//   TArray dChildren;
//   int i;

















// }



TGuiPopupMessage::TGuiPopupMessage(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs TLineWrappedText construction in StdGlobalLineWrappedText.h
	: TLineWrappedTextScreenItem(pGui, pParent), m_popupReturnCode(0), m_pCaller(0)
{


}

void TGuiPopupMessage::Activate(TNewScreenItem* pCaller)
{
	m_pCaller = pCaller;
	m_popupReturnCode = 0;

	OnActivated();

	GetManager()->OnPopupMessageActivated(this);

	if (m_pCaller)
		m_pCaller->OnCalledPopup(this);
}

// UNWRITTEN: void TGuiPopupMessage::Activate(TNewScreenItem* pCaller, localization::TText text)
// {



// }





void TGuiPopupMessage::Activate(TNewScreenItem* pCaller, const unsigned char* text, int textLength)
{
	SetText(text, textLength);

	Activate(pCaller);
}

void TGuiPopupMessage::Terminate()
{
	GetManager()->OnPopupMessageTerminated(this);

	if (m_pCaller)
		m_pCaller->OnReturnedFromPopup(this);
}

void TGuiPopupMessage::XML_Serialize(TXMLPropertyFormatter& f)
{
	TLineWrappedTextScreenItem::XML_Serialize(f);
}









TNewGui::~TNewGui()
{
	m_pGuiMan = 0;
	m_pScreen = 0;
	m_pLastFocus = 0;
	m_pFocusScreenItem = 0;

	m_dScreenItemList.Clear();

	ClearAndDelete(m_dScreenItemGlobalList);
}

// UNWRITTEN: void TNewGui::XML_Serialize(TXMLPropertyFormatter& f)
// {
//   int i;













// }













bool TNewGui::SetFocus(const TIDString& screenItem)
{
	TNewScreenItem* pFocus = FindItem(screenItem);

	return SetFocus(pFocus);
}

bool TNewGui::SetFocus(TNewScreenItem* pFocus)
{
	if (pFocus)
	{
		m_pLastFocus = m_pFocusScreenItem;

		if (m_pFocusScreenItem)
			m_pFocusScreenItem->OnRemoveFocus();

		m_pFocusScreenItem = pFocus;
		m_pFocusScreenItem->OnSetFocus();
		return true;
	}

	return false;
}

void TNewGui::ClearFocus()
{
	if (m_pFocusScreenItem)
	{
		m_pFocusScreenItem->OnRemoveFocus();
		m_pFocusScreenItem = 0;
	}
}

TNewScreenItem* TNewGui::FindItem(const char* name)
{
	return FindItem(TIDStringLiteral(name));
}


TNewScreenItem* TNewGui::FindItem(const TIDString& name)
{
	int length = m_dScreenItemGlobalList.Length();

	for (int i = 0; i < length; ++i)
	{
		TNewScreenItem* screenItem = m_dScreenItemGlobalList[i];

		if (screenItem->m_name == name)
			return screenItem;
	}

	return 0;
}











































































GUI_IMPLEMENT_SCRIPT(INewGuiManager, IEntity)
INewGuiManager::INewGuiManager() // NONMATCHING: needs the out-of-line IEntity constructor in IEntity.h
	: m_timeBetweenInputScans(0.3f), m_timeSinceLastInput(0.0f),
	  m_bDisableRenderDuringCinematics(true), m_bDisableForegroundRendering(false), m_pCurrentGui(0),
	  m_lastCommand(COMMAND_INVALID)
{


	managerFlags |= GUI_MANAGER_FLAGS;
	managerSortOrder = 5;
}

// UNWRITTEN: INewGuiManager::~INewGuiManager()
// {



// }

// UNWRITTEN: unsigned char INewGuiManager::Init()
// {
//   int i;





























// }

bool INewGuiManager::Render_Init(TRenderGameData* pData)
{
	if (!IEntity::Render_Init(pData))
		return false;

	pData->SetGroup(5);

	return true;
}

// UNWRITTEN: void INewGuiManager::InitInLevel()
// {
//   int i;



// }




















// UNWRITTEN: void INewGuiManager::Tick(const TGTickParams& params)
// {
//   float elapsed;
//   int i;






























































// }

// UNWRITTEN: void INewGuiManager::PostRender(const TGRenderParams&)
// {
//   int i;
//   int i;






















// }













// UNWRITTEN: void INewGuiManager::ScanInput()
// {
//   unsigned char foundInput;
//   COMMAND currentCommand;
//   int inputStream;
//   int command;
//   int command;
//   int command;














































































































// }

void INewGuiManager::PushScreen(TNewGui* screen)
{
	m_dGuiStack.Add(screen);
}

void INewGuiManager::PopScreen()
{
	if (m_dGuiStack.Length() > 0)


		m_dGuiStack.Pop();
}

void INewGuiManager::ResetGuiStack()
{
	m_dGuiStack.Clear();
}

bool INewGuiManager::ShowForegroundGui(const TIDString& guiName)
{
	if (TNewGui* gui = GetGui(guiName))
	{
		if (!m_dForegroundGUIs.Contains(gui))
		{
			m_dForegroundGUIs.Add(gui);
		}
		else
		{

			int index;
			if (m_dForegroundGUIs.FindItem(gui, index))
			{
				m_dForegroundGUIs.Remove(index);
				m_dForegroundGUIs.Add(gui);
			}
		}
		return true;
	}
	return false;
}

bool INewGuiManager::HideForegroundGui(const TIDString& guiName)
{
	if (TNewGui* gui = GetGui(guiName))
	{
		if (m_dForegroundGUIs.Contains(gui))
		{
			m_dForegroundGUIs.RemoveItem(gui);
			return true;
		}
	}
	return false;
}

bool INewGuiManager::SwitchToGui(const char* guiName)
{
	return SwitchToGui(TIDStringLiteral(guiName));
}

bool INewGuiManager::SwitchToGui(const TIDString& guiName)
{
	for (int i = 0; i < m_dGuiList.Length(); ++i)
	{
		TNewGui* pGui = m_dGuiList[i];

		if (guiName == pGui->m_name)
		{
			return SwitchToGui(pGui);
		}
	}

	return false;
}

// UNWRITTEN: unsigned char INewGuiManager::SwitchToGui(TNewGui* pGui)
// {



















// }
TNewGui* INewGuiManager::GetLastGui()

{
	if (m_dGuiStack.Length() <= 0)
		return 0;

	return m_dGuiStack[m_dGuiStack.Length() - 1];
}

TNewGui* INewGuiManager::GetGui(const char* guiName)
{
	return GetGui(TIDStringLiteral(guiName));
}

TNewGui* INewGuiManager::GetGui(const TIDString& guiName)
{
	for (int i = 0; i < m_dGuiList.Length(); ++i)
	{
		if (guiName == m_dGuiList[i]->m_name)
			return m_dGuiList[i];
	}

	return 0;
}

// UNWRITTEN: void INewGuiManager::InitFonts()
// {
//   TTextReader* textReader;
//   TTextReaderParams textReaderParams;
//   TString resourceName;
//   int line;
//   char* fontName;
//   TArray dList;
//   TString arguments;



























// }









// UNWRITTEN: unsigned char INewGuiManager::LoadXMLFile(const char* fileName, bool bInitAfterLoad)
// {
//   TNewGui* gui;


































// }

// UNWRITTEN: unsigned char INewGuiManager::ParseXMLFileList(const char* pFileName, bool bInGameReload)
// {
//   TTextReader* textReader;
//   TTextReaderParams textReaderParams;
//   TString resourceName;
//   int line;
//   char* xmlFileName;

































// }

TGuiPopupMessage* INewGuiManager::GetPopupMessage(TIDString popupName)
{
	TNewGui* popupGui = GetGui(TIDString(m_popupMessageFile));


	TNewScreenItem* item = popupGui->FindItem(popupName);

	return static_cast<TGuiPopupMessage*>(item);
}

void INewGuiManager::OnPopupMessageActivated(TGuiPopupMessage* pPopupMessage)
{
	m_dPopupMessageStack.Add(pPopupMessage);


}

void INewGuiManager::OnPopupMessageTerminated(TGuiPopupMessage* pPopupMessage)
{
	int foundIndex = -1;

	for (int i = 0; i < m_dPopupMessageStack.Length(); ++i)
	{
		if (m_dPopupMessageStack[i] == pPopupMessage)
		{
			foundIndex = i;
			break;
		}
	}



	m_dPopupMessageStack.Remove(foundIndex);
}

bool INewGuiManager::ProcessPopupInput(COMMAND command, INPUT_STREAM inputStream) // NONMATCHING: popup stack guard and Back() load are scheduled differently
{

	if (m_dPopupMessageStack.Length() > 0)
		return m_dPopupMessageStack.Back()->ProcessInput(command, inputStream);
	return false;
}

// UNWRITTEN: void INewGuiManager::LaunchMap(const char* mapName)
// {
//   TParamsMapSet mapParams;






// }



const TRGBA& INewGuiManager::GetColor(int) const
{
	return s_defaultColor;
}

// void INewGuiManager::PlayMusic(int index) // NONMATCHING: needs TAudioItemManaged in NewAudio.h
// {
// 	if (index < 0 || index >= m_dGuiMusic.Length())
// 		return;

// 	if (m_dGuiMusic[index]->IsPlaying() == true)
// 		return;

// 	m_dGuiMusic[index]->Play();
// }

// void INewGuiManager::PlayAmbient(int index) // NONMATCHING: needs TAudioItemManaged in NewAudio.h
// {
// 	if (index < 0 || index >= m_dGuiAmbient.Length())
// 		return;

// 	if (m_dGuiAmbient[index]->IsPlaying() == true)
// 		return;

// 	m_dGuiAmbient[index]->Play();
// }

// void INewGuiManager::PlaySound(int index, bool bIgnoreIfAlreadyPlaying) // NONMATCHING: needs TAudioItemManaged in NewAudio.h
// {
// 	if (index < 0 || index >= m_dGuiSounds.Length())
// 		return;

// 	if (m_dGuiSounds[index]->IsPlaying() == true)
// 	{
// 		if (bIgnoreIfAlreadyPlaying == true)
// 			return;

// 		m_dGuiSounds[index]->Stop();
// 	}

// 	m_dGuiSounds[index]->Play();
// }

// void INewGuiManager::StopMusic(int index) // NONMATCHING: needs TAudioItemManaged in NewAudio.h
// {
// 	if (index < 0 || index >= m_dGuiMusic.Length())
// 		return;

// 	m_dGuiMusic[index]->Stop();
// }

// void INewGuiManager::StopAmbient(int index) // NONMATCHING: needs TAudioItemManaged in NewAudio.h
// {
// 	if (index < 0 || index >= m_dGuiAmbient.Length())
// 		return;

// 	m_dGuiAmbient[index]->Stop();
// }

// void INewGuiManager::StopSound(int index) // NONMATCHING: needs TAudioItemManaged in NewAudio.h
// {
// 	if (index < 0 || index >= m_dGuiSounds.Length())
// 		return;

// 	m_dGuiSounds[index]->Stop();
// }

// void INewGuiManager::StopAllMusic() // NONMATCHING: needs TAudioItemManaged in NewAudio.h
// {
// 	for (int i = 0; i < m_dGuiMusic.Length(); ++i)
// 	{
// 		if (m_dGuiMusic[i]->IsPlaying())
// 			m_dGuiMusic[i]->Stop();
// 	}
// }

// void INewGuiManager::StopAllAmbient() // NONMATCHING: needs TAudioItemManaged in NewAudio.h
// {
// 	for (int i = 0; i < m_dGuiAmbient.Length(); ++i)
// 	{
// 		if (m_dGuiAmbient[i]->IsPlaying())
// 			m_dGuiAmbient[i]->Stop();
// 	}
// }

// void INewGuiManager::StopAllSound() // NONMATCHING: needs TAudioItemManaged in NewAudio.h
// {
// 	for (int i = 0; i < m_dGuiSounds.Length(); ++i)
// 	{
// 		if (m_dGuiSounds[i]->IsPlaying())
// 			m_dGuiSounds[i]->Stop();
// 	}
// }



































// UNWRITTEN: /* static */ void TGuiTextureRenderer::Render(void* texture, unsigned int renderFlags, const TVector2& upperLeftLocation, const TVector2& lowerRightLocation, const TRGBA& color, bool bFlipHorizontally)
// {
//   TGuiColorCoordinates colorCoordinates;
//   TGuiUVParams uvParams;
//   TGuiTextureCoordinates textureCoordinates;

















// }

// UNWRITTEN: /* static */ void TGuiTextureRenderer::Render(void* texture, unsigned int renderFlags, const TGuiTextureCoordinates& textureCoordinates, const TGuiUVParams& uvParams, const TGuiColorCoordinates& colorCoordinates)
// {
































// }

// UNWRITTEN: /* static */ unsigned char TGuiTextureRenderer::GroupRenderBegin(void* texture, unsigned int renderFlags, int totalVerticies)
// {











// }

// UNWRITTEN: /* static */ void TGuiTextureRenderer::GroupRender(TVector2& upperLeftLocation, TVector2& lowerRightLocation, TRGBA& color)
// {
//   TGuiColorCoordinates colorCoordinates;
//   TGuiUVParams uvParams;
//   TGuiTextureCoordinates textureCoordinates;











// }

// UNWRITTEN: /* static */ void TGuiTextureRenderer::GroupRender(TGuiTextureCoordinates& textureCoordinates, TGuiUVParams& uvParams, TGuiColorCoordinates& colorCoordinates)
// {


























// }

// UNWRITTEN: /* static */ void TGuiTextureRenderer::GroupRenderEnd()
// {




// }
