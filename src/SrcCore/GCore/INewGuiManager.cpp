#include "INewGuiManager.h"
#include "StdMathTrig.h"
#include "InstanceManager.h"
#include "GOTypes.h"
enum { GUI_RENDER_FLAGS = 0x2360, GUI_MANAGER_FLAGS = 0x100408 };
float TNewScreenItem::m_globalAlphaScale = 1.0f;
static TRGBA s_defaultColor;

#include "EngineMain.h"
#include "StdSimple.h"
#include "StdGlobalIDStringTable.h"
#include "EGlobalInterfaceTexture.h"
#include "StdSTImage.h"
#include "StdFileName.h"
// Deferred inlining expands later navigation helpers. Bottom-up inlining reproduces GetAllChildren.
// flags: -inline deferred,auto,level=8,bottomup



static int GetMaxLineWidth(const TLineWrappedText& text)
{
	int width = 0;
	for (int i = 0; i < text.m_numLines; ++i)
	{
		int lineWidth = text.GetLineWidth(i);
		if (lineWidth > width)
			width = lineWidth;
	}
	return width;
}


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

void TTextScreenItem::SetText(TIDString text)
{
	localization::TText localizedText = IStandard->base.pIF->pStringTable->GetLocalText(text, 0);
	SetText(localizedText);
}

void TTextScreenItem::SetText(localization::TText text)
{
	m_text = text.UnicodeString();
}








void TTextScreenItem::SetText(const unsigned char* text) { m_text = text; }






void TTextScreenItem::SetColorID(short colorID) { m_colorID = colorID; }



const TRGBA& TTextScreenItem::GetColor() const { return GetManager()->GetColor(m_colorID); }


// float TTextScreenItem::GetWidth() const // NONMATCHING: needs TGOFont::GetStringWidth in GO.h
// {

// 	return m_text ? TGOFont::GetStringWidth(m_fontID, m_text, GetWidthScale()) : 0.0f;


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
	case Center:
		location.x -= width / 2.0f;

	}
}

// void TTextScreenItem::Render() // NONMATCHING: needs TGOFont::DrawString in GO.h
// {
// 	if (!m_bIsVisible)
// 		return;

// 	if (!m_text)
// 		return;

// 	TRGBA color = GetColor();

// 	TVector2 location;
// 	GetRenderPosition(location);
// 	HandleJustification(location);


// 	if (location.x < 0.0f)
// 	{
// 		if (location.x + GetWidth() < 0.0f)
// 			return;
// 	}



// 	color.a *= GetAlpha();

// 	if (m_bRenderDropShadow)
// 	{
// 		TRGBA shadow(1.0f, 0.0f, 0.0f, 0.0f);
// 		shadow.a *= GetAlpha();
// 		TGOFont::DrawString(m_fontID, 2.0f + location.x, 2.0f + location.y, m_text, shadow, m_scale * GetWidthScale(), m_scale * GetHeightScale(), GetRotation());
// 	}
// 	TGOFont::DrawString(m_fontID, location.x, location.y, m_text, color, m_scale * GetWidthScale(), m_scale * GetHeightScale(), GetRotation());
// }

// void TTextScreenItem::GetItemBounds(TVector2& min, TVector2& max) // NONMATCHING: needs TGOFont::GetHeight in GO.h
// {

// 	TVector2 location;
// 	GetRenderPosition(location);
// 	HandleJustification(location);

// 	float height = TGOFont::GetHeight(m_fontID, GetHeightScale());
// 	float width = GetWidth();
// 	min = location;
// 	max = location;
// 	max.x += width;
// 	max.y += height;
// }

// UNWRITTEN: void TTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {
//   TString fontName;
//   TText localizedText;






















// }


















// UNWRITTEN: void TScaledTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {




// }



CFontInterface_TGOFont TLineWrappedTextScreenItem::m_fontInterface;

TLineWrappedTextScreenItem::TLineWrappedTextScreenItem(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs TLineWrappedText constructor in StdGlobalLineWrappedText.h
	: TTextScreenItem(pGui, pParent), m_pLineBreakCallback(0), m_pCustomGlyphCallback(0),
	  m_maxWidth(100), m_lineHeightOverride(0)
{

}

void TLineWrappedTextScreenItem::SetText(TIDString text)
{
	m_textTag = text;
	localization::TText localizedText = IStandard->base.pIF->pStringTable->GetLocalText(text, 0);
	SetText(localizedText);
}

void TLineWrappedTextScreenItem::SetText(localization::TText text)
{
	TTextScreenItem::SetText(text);

	int tempWidth = m_maxWidth;
	int fontID = m_fontID;

	if (m_lineHeightOverride == 0)
		m_lineWrapper.Initialize(&m_fontInterface, fontID, tempWidth, text.UnicodeString(), text.Length(), 0, 0, 0, false, m_pCustomGlyphCallback, m_pLineBreakCallback, 0, GetRotation());
	else
		m_lineWrapper.Initialize(&m_fontInterface, fontID, tempWidth, text.UnicodeString(), text.Length(), m_lineHeightOverride, 0, 0, false, m_pCustomGlyphCallback, m_pLineBreakCallback, 0, GetRotation());
}




void TLineWrappedTextScreenItem::SetText(const unsigned char* text, int textLength)
{
	m_text = text;

	int tempWidth = m_maxWidth;
	int fontID = m_fontID;

	if (m_lineHeightOverride == 0)
		m_lineWrapper.Initialize(&m_fontInterface, fontID, tempWidth, text, textLength, 0, 0, 0, false, m_pCustomGlyphCallback, m_pLineBreakCallback, 0, GetRotation());
	else
		m_lineWrapper.Initialize(&m_fontInterface, fontID, tempWidth, text, textLength, m_lineHeightOverride, 0, 0, false, m_pCustomGlyphCallback, m_pLineBreakCallback, 0, GetRotation());
}

float TLineWrappedTextScreenItem::GetWidth() const
{
	return GetMaxLineWidth(m_lineWrapper);
}

void TLineWrappedTextScreenItem::Render() // NONMATCHING: needs RGBA copy order in StdColor.h
{
	if (!m_bIsVisible)
		return;

	TRGBA color = TTextScreenItem::GetColor();

	TVector2 location;
	GetRenderPosition(location);
	HandleJustification(location);


	color.a *= GetAlpha();
	bool bCenterJustify = false;
	bool bRightJustify = false;

	if (m_eTextJustification == Center)
		bCenterJustify = true;
	else if (m_eTextJustification == TEXT_RIGHT)
		bRightJustify = true;

	if (m_bRenderDropShadow == true)
	{
		TRGBA shadow(1.0f, 0.0f, 0.0f, 0.0f);
		shadow.a *= GetAlpha();
		m_lineWrapper.RenderAllLines(2.0f + location.x, 2.0f + location.y, shadow, bCenterJustify, bRightJustify);
	}

	m_lineWrapper.RenderAllLines(location.x, location.y, color, bCenterJustify, bRightJustify);
}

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

// void TAsciiTextScreenItem::HandleJustification(TVector2& location) // NONMATCHING: needs TGOFont::GetASCIIStringWidth in GO.h
// {
// 	if (m_eTextJustification == TEXT_LEFT)
// 		return;
//
// 	float width = TGOFont::GetASCIIStringWidth(m_fontID, *m_text, 1.0f);
// 	switch (m_eTextJustification)
// 	{
// 	case TEXT_RIGHT:
// 		location.x -= width;
// 		break;
// 	case Center:
// 		location.x -= width / 2.0f;
// 		break;
// 	}
// }




// void TAsciiTextScreenItem::Render() // NONMATCHING: needs TGOFont::DrawASCIIString in GO.h
// {
// 	if (!m_bIsVisible)
// 		return;

// 	TRGBA color = GetColor();

// 	TVector2 location;
// 	GetRenderPosition(location);
// 	HandleJustification(location);



// 	color.a *= GetAlpha();

// 	if (m_bRenderDropShadow == true)
// 	{
// 		TRGBA shadow(GetAlpha(), 0.0f, 0.0f, 0.0f);
// 		TGOFont::DrawASCIIString(m_fontID, 2.0f + location.x, 2.0f + location.y, *m_text, shadow, 1.0f, 1.0f, 0.0f);
// 	}
// 	TGOFont::DrawASCIIString(m_fontID, location.x, location.y, *m_text, color, 1.0f, 1.0f, 0.0f);
// }

// UNWRITTEN: void TAsciiTextScreenItem::XML_Serialize(TXMLPropertyFormatter& f)
// {
//   TString fontName;















// }












TNewTexture::TNewTexture(void* texture)
	: m_renderOffset(0.0f, 0.0f),
	  m_bXBoxOnly(false),
	  m_bPS2Only(false),
	  m_bPCOnly(false),
	  m_bDelayedInit(false)
{


	m_textureHandle = texture;
	TImage* pImage = StdGetInterface()->base.pIF->pTexture->AccessData(texture);
	m_height = pImage->m_createdHeight;
	m_width = pImage->m_createdWidth;
}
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

TNewTexture::~TNewTexture()
{
	if (m_textureHandle)
		StdGetInterface()->base.pIF->pTexture->Uncache(GetTextureHandle());
}

// UNWRITTEN: void TNewTexture::XML_Serialize(TXMLPropertyFormatter& f)
// {








// }

inline void TNewTexture::DelayedInit()
{
	if (m_bPCOnly == true || m_bXBoxOnly == true)
		return;

	StdGetInterface()->base.pIF->pTexture->Cache_Loose_Asynchronous(TFileName(m_textureFileName), Callback_Loaded, this);
}

inline void TNewTexture::UnInit()
{
	StdGetInterface()->base.pIF->pTexture->Uncache(m_textureHandle);
	m_textureHandle = 0;
}

inline void TNewTexture::Init()
{
	if (m_bPCOnly == true || m_bXBoxOnly == true || m_bDelayedInit == true)
		return;

	int width, height;
	m_textureHandle = StdGetInterface()->base.pIF->pTexture->Cache(TFileName(m_textureFileName), &width, &height, true, false, true);
	if (!m_width)
		m_width = width;
	if (!m_height)
		m_height = height;
}

int TTextureScreenItem::m_screenResolutionHeight;
int TTextureScreenItem::m_screenResolutionWidth;



static inline TVector2 GetRotatedCorner(float centerX, float centerY, const TVector2& right, const TVector2& up, float x, float y)
{
	TVector2 corner;
	corner.x = centerX + right.x * x + up.x * y;
	corner.y = centerY + right.y * x + up.y * y;
	return corner;
}

static const float DEG_TO_RAD = 0.0174532924f;


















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

// void TTextureScreenItem::Init() // NONMATCHING: needs TGORender::QueryResolution in GO.h
// {
// 	for (int i = 0; i < m_dTextureList.Length(); ++i)
// 		m_dTextureList[i]->Init();


// 	if (!m_screenResolutionHeight || !m_screenResolutionWidth)

// 		TGORender::QueryResolution(&m_screenResolutionWidth, &m_screenResolutionHeight);

// }

void TTextureScreenItem::DelayedInitTextures()
{
	for (int i = 0; i < m_dTextureList.Length(); ++i)
	{
		if (m_dTextureList[i]->m_bDelayedInit == true)
			m_dTextureList[i]->DelayedInit();
	}
}

void TTextureScreenItem::UnInitTextures()
{
	for (int i = 0; i < m_dTextureList.Length(); ++i)
	{
		if (m_dTextureList[i]->m_bDelayedInit == true)
			m_dTextureList[i]->UnInit();
	}
}

void TTextureScreenItem::GetTextureCoordinates(TGuiTextureCoordinates& textureCoordinates) const
{
	float width = GetWidth();
	float height = GetHeight();

	GetRenderPosition(textureCoordinates.UpperLeftCorner);

	textureCoordinates.UpperRightCorner.x = textureCoordinates.UpperLeftCorner.x + width;
	textureCoordinates.UpperRightCorner.y = textureCoordinates.UpperLeftCorner.y;

	textureCoordinates.LowerLeftCorner.x = textureCoordinates.UpperLeftCorner.x;
	textureCoordinates.LowerLeftCorner.y = textureCoordinates.UpperLeftCorner.y + height;

	textureCoordinates.LowerRightCorner.x = textureCoordinates.UpperLeftCorner.x + width;
	textureCoordinates.LowerRightCorner.y = textureCoordinates.UpperLeftCorner.y + height;
}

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

void TTextureScreenItem::GetColorCoordinates(TGuiColorCoordinates& colorCoordinates) const
{
	colorCoordinates.UpperLeftCornerColor = GetBasicTRGBA();
	colorCoordinates.UpperRightCornerColor = colorCoordinates.UpperLeftCornerColor;
	colorCoordinates.LowerLeftCornerColor = colorCoordinates.UpperLeftCornerColor;
	colorCoordinates.LowerRightCornerColor = colorCoordinates.UpperLeftCornerColor;
}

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

void TTextureScreenItem::HandleTextureRotation(TGuiTextureCoordinates& textureCoordinates) // NONMATCHING: rotation angle and corner products use different FPU registers
{
	if (m_rotation == 0.0f)
		return;

	float width = GetWidth();
	float height = GetHeight();

	float centerX = (textureCoordinates.UpperLeftCorner.x + textureCoordinates.LowerRightCorner.x) / 2.0f;
	float centerY = (textureCoordinates.UpperLeftCorner.y + textureCoordinates.LowerRightCorner.y) / 2.0f;
	float half_w = width / 2.0f;
	float angle = m_rotation * DEG_TO_RAD;
	float half_h = height / 2.0f;
	TVector2 right(MCos(angle), MSin(angle));
	TVector2 up(MSin(angle), -MCos(angle));


	textureCoordinates.UpperLeftCorner = GetRotatedCorner(centerX, centerY, right, up, -half_w, half_h);
	textureCoordinates.LowerLeftCorner = GetRotatedCorner(centerX, centerY, right, up, -half_w, -half_h);
	textureCoordinates.UpperRightCorner = GetRotatedCorner(centerX, centerY, right, up, half_w, half_h);
	textureCoordinates.LowerRightCorner = GetRotatedCorner(centerX, centerY, right, up, half_w, -half_h);
}

void TTextureScreenItem::Render()
{
	if (!m_bIsVisible)
		return;


	TNewTexture* pCurrentTexture = 0;
	if (m_dTextureList.Length() > 0)
		pCurrentTexture = GetCurrentTexture();

	if (!pCurrentTexture)
		return;

	void* texture = pCurrentTexture->GetTextureHandle();

	if (!texture)
		return;

	TGuiUVParams uvParams;
	TGuiTextureCoordinates textureCoordinates;
	TGuiColorCoordinates colorCoordinates;
	unsigned int renderFlags = GetRenderFlags();

	GetUVParams(uvParams);
	GetTextureCoordinates(textureCoordinates);
	GetColorCoordinates(colorCoordinates);

	HandleTextureFlipping(uvParams);
	HandleTextureRotation(textureCoordinates);

	if (m_renderChangeParameters)

		textureCoordinates.AddOffset(pCurrentTexture->m_renderOffset.x, pCurrentTexture->m_renderOffset.y);


	TGuiTextureRenderer::Render(texture, renderFlags, textureCoordinates, uvParams, colorCoordinates);
}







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

void TTextureScreenItem::GetItemBounds(TVector2& min, TVector2& max)
{
	TGuiTextureCoordinates textureCoordinates;
	GetTextureCoordinates(textureCoordinates);
	HandleTextureRotation(textureCoordinates);

	if (m_renderChangeParameters)
	{

		TNewTexture* pCurrentTexture = 0;
		if (m_dTextureList.Length() > 0)
			pCurrentTexture = GetCurrentTexture();
		if (pCurrentTexture)
			textureCoordinates.AddOffset(pCurrentTexture->m_renderOffset.x, pCurrentTexture->m_renderOffset.y);

	}


	min = textureCoordinates.UpperLeftCorner;
	max = textureCoordinates.LowerRightCorner;
}









void TColoredTexture::Init() // NONMATCHING: needs TGORender::QueryResolution in GO.h for inlined texture initialization
{
	TTextureScreenItem::Init();

	m_color.m_trgba = m_color.m_color;
}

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
	  m_transitionTime(0.25f), m_transitionState(Screen_Transition_None)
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

	if (m_transitionState == Screen_Transition_In)
	{
		OnTransitionInCompleted();
	}
	else if (m_transitionState == Screen_Transition_Out)
	{
		OnTransitionOutCompleted();
	}

	m_transitionState = Screen_Transition_None;
}

void TGuiScreen::OnSetFocus()
{
	if (m_transitionOnFocus)
		StartTransitionIn();
}

void TGuiScreen::StartTransitionIn()
{
	m_totalElapsed = 0.0f;
	m_transitionState = Screen_Transition_In;
}

void TGuiScreen::StartTransitionOut(TIDString nextScreen)
{
	m_totalElapsed = 0.0f;
	m_transitionState = Screen_Transition_Out;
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






#include "EGlobalSound.h"
#include "libgraph.h"

void TGuiDynamicLoadingScreen::OnScreenSetFocus()
{


	TArray<TNewScreenItem*> dChildren;
	GetAllChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); ++i)
	{
		TTextureScreenItem* pTexture = rtti_cast<TTextureScreenItem>(dChildren[i]);

		if (pTexture)

			pTexture->DelayedInitTextures();

	}

	while (StdGetInterface()->base.pIF->pTexture->IsAsyncStreaming() == true)
	{
		StdGetInterface()->base.pIF->pTexture->Tick();

		if (IStandard->base.pIF->pSound)
			IStandard->base.pIF->pSound->UpdateStatus(0, 0.0f);
	}


	sceGsSyncPath(0, 0);

}

void TGuiDynamicLoadingScreen::OnScreenRemoveFocus()
{


	sceGsSyncPath(0, 0);




	TArray<TNewScreenItem*> dChildren;
	GetAllChildren(dChildren, false);

	for (int i = 0; i < dChildren.Length(); ++i)
	{
		TTextureScreenItem* pTexture = rtti_cast<TTextureScreenItem>(dChildren[i]);

		if (pTexture)

			pTexture->UnInitTextures();

	}
}



TGuiPopupMessage::TGuiPopupMessage(TNewGui* pGui, TNewScreenItem* pParent) // NONMATCHING: needs TLineWrappedText constructor in StdGlobalLineWrappedText.h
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

void TGuiPopupMessage::Activate(TNewScreenItem* pCaller, localization::TText text)
{
	SetText(text);

	Activate(pCaller);
}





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

void INewGuiManager::InitInLevel()
{
	for (int i = 0; i < m_dGuiList.Length(); ++i)
	{
		m_dGuiList[i]->InitInLevel();
	}
}




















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

bool INewGuiManager::SwitchToGui(TNewGui* pGui)
{


	if (m_pCurrentGui)
	{
		m_pCurrentGui->ClearFocus();
		m_pCurrentGui->OnScreenRemoveFocus();
	}

	OnSwitchedGui(m_pCurrentGui, pGui);

	m_pCurrentGui = pGui;

	m_pCurrentGui->OnScreenSetFocus();



	m_pCurrentGui->SetFocus(m_pCurrentGui->m_pScreen->GetName());

	return true;
}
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
#include "GO.h"
void INewGuiManager::LaunchMap(const char* mapName) // NONMATCHING: needs TParamsMapSet constructor with default spawn index in GO.h
{
	EndShellSession();

	TParamsMapSet mapParams = { false, false, mapName, 0, false };


	if (!TGO::Map_Set(mapParams))
		IStandard->base.pAbort(*TString("Could not launch map '%s'.", mapParams.pNewName));
}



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


























#include "ps2_immediaterender.h"

bool TGuiTextureRenderer::m_bInGroupRender;






void TGuiTextureRenderer::Render(void* texture, unsigned int renderFlags, const TVector2& upperLeftLocation, const TVector2& lowerRightLocation, const TRGBA& color, bool bFlipHorizontally)
{
	TGuiColorCoordinates colorCoordinates(color);
	TGuiUVParams uvParams;


	if (bFlipHorizontally == true)
	{
		uvParams.MinU = 1.0f;
		uvParams.MaxU = 0.0f;
	}
	TGuiTextureCoordinates textureCoordinates;
	textureCoordinates.UpperLeftCorner = upperLeftLocation;
	textureCoordinates.LowerRightCorner = lowerRightLocation;

	textureCoordinates.UpperRightCorner.x = lowerRightLocation.x;
	textureCoordinates.UpperRightCorner.y = upperLeftLocation.y;

	textureCoordinates.LowerLeftCorner.x = upperLeftLocation.x;
	textureCoordinates.LowerLeftCorner.y = lowerRightLocation.y;

	Render(texture, renderFlags, textureCoordinates, uvParams, colorCoordinates);
}

// UNWRITTEN: /* static */ void TGuiTextureRenderer::Render(void* texture, unsigned int renderFlags, const TGuiTextureCoordinates& textureCoordinates, const TGuiUVParams& uvParams, const TGuiColorCoordinates& colorCoordinates)
// {
































// }

// bool TGuiTextureRenderer::GroupRenderBegin(void* texture, unsigned int renderFlags, int totalVerticies) // NONMATCHING: needs GetTextureSurface and SetMaterial in ps2_immediaterender.h
// {


// 	TImmediate2DRenderer::SetMaterial(TImmediate3DRenderer::GetTextureSurface(texture, -1), renderFlags, 15);

// 	if (TImmediate2DRenderer::BeginRender(totalVerticies, 2, false))
// 	{
// 		m_bInGroupRender = true;
// 		return true;
// 	}

// 	return false;
// }

void TGuiTextureRenderer::GroupRender(TVector2& upperLeftLocation, TVector2& lowerRightLocation, TRGBA& color)
{
	TGuiColorCoordinates colorCoordinates(color);
	TGuiUVParams uvParams;

	TGuiTextureCoordinates textureCoordinates;
	textureCoordinates.UpperLeftCorner = upperLeftLocation;
	textureCoordinates.LowerRightCorner = lowerRightLocation;

	textureCoordinates.UpperRightCorner.x = lowerRightLocation.x;
	textureCoordinates.UpperRightCorner.y = upperLeftLocation.y;

	textureCoordinates.LowerLeftCorner.x = upperLeftLocation.x;
	textureCoordinates.LowerLeftCorner.y = lowerRightLocation.y;

	GroupRender(textureCoordinates, uvParams, colorCoordinates);
}

// UNWRITTEN: /* static */ void TGuiTextureRenderer::GroupRender(TGuiTextureCoordinates& textureCoordinates, TGuiUVParams& uvParams, TGuiColorCoordinates& colorCoordinates)
// {


























// }

void TGuiTextureRenderer::GroupRenderEnd()
{


	TImmediate2DRenderer::EndRender();
	m_bInGroupRender = false;
}
