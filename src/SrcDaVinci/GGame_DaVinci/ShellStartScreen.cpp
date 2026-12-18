#include "ShellStartScreen.h"
#include "StdMathTrig.h"
float TDaVinciScrollingTexture::m_sGlobalOffset;
#include "EGInterface.h"
#include "EngineMain.h"
#include "TXMLPropertyFormatter.h"
#include "GO.h"
#include "GameExec.h"
#include "CommandManager.h"
#include "input.h"
#include "TDaVinciDeviceManager.h"
bool TDaVinciStartScreen::m_sbIgnoreInput;


















TDaVinciStartScreen::TDaVinciStartScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TGuiScreen(pGui, pParent)
{

}

















// UNWRITTEN: void TDaVinciStartScreen::Init()
// {


























// }

void TDaVinciStartScreen::OnScreenSetFocus()
{
	int i;

	for (i = 0; i < 4; i++)
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream((INPUT_STREAM)i, true);

	g_pGInterface->pInput->UnBlockAllDevices();

	m_attractModeCountdown = 30.0f;
	SetChildrenAlpha(0.0f);
}

// UNWRITTEN: void TDaVinciStartScreen::Tick(float elapsed)
// {
//   int i;
//   int i;
//   int i;
//   int i;
//   int i;
//   int i;
































// }

// UNWRITTEN: /* static */ unsigned char TDaVinciStartScreen::AttractModeInputCallback()
// {
//   unsigned char bStopMovie;
//   int numberOfConnectedDevices;
//   int i;





































// }

bool TDaVinciStartScreen::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
{
	if (m_sbIgnoreInput == true)
		return true;

	if (TGuiScreen::ProcessInput(command, inputStream) == true)
		return true;

	if (command == COMMAND_UI_START)
	{
		TDaVinciControllerManager::GetInstance()->SetPrimaryStream(inputStream);
		StartTransitionOut(TIDStringLiteral("memory_screen"));
		return true;
	}

	return false;
}
















TDaVinciScrollingTexture::TDaVinciScrollingTexture(TNewGui* pGui, TNewScreenItem* pParent)
	: TTiledTexture(pGui, pParent), m_scrollSpeed(0.0f), m_bUsesGlobalOffset(true),
	  m_additiveBlend(false)
{

}



void TDaVinciScrollingTexture::OnScreenSetFocus()
{
	if (m_bUsesGlobalOffset == true)
	{
		m_verticalOffset = m_sGlobalOffset;
	}
}

void TDaVinciScrollingTexture::Tick(float elapsed)
{
	TTiledTexture::Tick(elapsed);

	float verticalOffset = m_verticalOffset;
	float maxVerticalOffset = GetHeight();

	verticalOffset += m_scrollSpeed * elapsed;

	if (verticalOffset > maxVerticalOffset)
		verticalOffset -= maxVerticalOffset;

	m_sGlobalOffset = verticalOffset;

	m_verticalOffset = verticalOffset;
}


unsigned int TDaVinciScrollingTexture::GetRenderFlags() const
{
	unsigned int renderFlags = TNewScreenItem::GetRenderFlags();
	if (m_additiveBlend)
		renderFlags |= GUI_BLEND_ADDITIVE;
	return renderFlags;
}

// UNWRITTEN: void TDaVinciScrollingTexture::XML_Serialize(TXMLPropertyFormatter& f)
// {



// }



TDaVinciFlashingTexture::TDaVinciFlashingTexture(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_flashElapsed(0.0f), m_flashSpeed(1.0f)
{


}

void TDaVinciFlashingTexture::Tick(float elapsed)
{
	TTextureScreenItem::Tick(elapsed);

	if (!m_bIsVisible)
		return;

	m_flashElapsed += elapsed;

	float alpha = MSin(m_flashElapsed * m_flashSpeed);

	if (alpha < 0.0f)
		SetVisible(false);
	else
		SetRunTimeAlpha(alpha);
}

void TDaVinciFlashingTexture::XML_Serialize(TXMLPropertyFormatter& f)
{
	TTextureScreenItem::XML_Serialize(f);
	f.XML_Attr("FlashSpeed", m_flashSpeed);
}










TDaVinciRotatingTexture::TDaVinciRotatingTexture(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_rotationSpeed(0.0f)
{


}

void TDaVinciRotatingTexture::Init()
{
	TTextureScreenItem::Init();
	m_pSymbolItem = rtti_cast<TDaVinciFlashingTexture>(FindChild(TIDStringLiteral("ChildSymbol")));
}

void TDaVinciRotatingTexture::Tick(float elapsed) // MATCH-PENDING: R17, the symbol local and the one-line blocks on 330 and 333 stand in for inlined helpers (a TDaVinciFlashingTexture restart, a rotation-wrap setter) whose names have no evidence; row 329 lands on 328
{
	TTextureScreenItem::Tick(elapsed);
	float newRotation;


	newRotation = m_rotation + elapsed * m_rotationSpeed;

	if (m_runTimeAlpha == 1.0f && (newRotation >= 360.0f || newRotation <= 0.0f))
	{ TDaVinciFlashingTexture* symbol = m_pSymbolItem;
		if (symbol)
		{ symbol->SetVisible(true); symbol->SetRunTimeAlpha(0.0f); symbol->m_flashElapsed = 0.0f;
		}
	}
	m_rotation = newRotation; if (newRotation > 360.0f) m_rotation = newRotation - 360.0f; if (m_rotation < 0.0f) m_rotation += 360.0f;
}

void TDaVinciRotatingTexture::XML_Serialize(TXMLPropertyFormatter& f)
{
	TTextureScreenItem::XML_Serialize(f);
	f.XML_Attr("RotationSpeed", m_rotationSpeed);
}



TDaVinciPlanet::TDaVinciPlanet(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_orbitRadius(0.0f), m_orbitSpeed(1.0f),
	  m_orbitElapsed(0.0f)
{

}

void TDaVinciPlanet::Tick(float elapsed)
{
	TTextureScreenItem::Tick(elapsed);

	m_orbitElapsed += elapsed;

	float verticalOffset = m_orbitRadius * MSin(m_orbitElapsed * m_orbitSpeed);
	float horizontalOffset = m_orbitRadius * MCos(m_orbitElapsed * m_orbitSpeed);

	m_verticalOffset = verticalOffset;
	m_horizontalOffset = horizontalOffset;
}

void TDaVinciPlanet::XML_Serialize(TXMLPropertyFormatter& f)
{
	TTextureScreenItem::XML_Serialize(f);
	f.XML_Attr("OrbitRadius", m_orbitRadius);
	f.XML_Attr("OrbitSpeed", m_orbitSpeed);
	f.XML_Attr("OrbitElapsed", m_orbitElapsed);
}



TDaVinciPressStartText::TDaVinciPressStartText(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextScreenItem(pGui, pParent), m_interpolatedColor(1.0f, 1.0f, 1.0f, 1.0f),
	  m_pulseElapsed(0.0f)
{

}

void TDaVinciPressStartText::Init()
{

	m_pGlow = rtti_cast<TTextureScreenItem>(GetParentGui()->FindItem(TIDStringLiteral("StartGlow")));
}

void TDaVinciPressStartText::OnScreenSetFocus()
{


	if (m_pGlow)
	{
		float width = 2.0f * TGOFont::GetStringWidth(m_fontID, m_text, 1.0f);
		m_pGlow->m_widthScale = width / m_pGlow->GetCurrentTexture()->m_width;
		m_pGlow->m_horizontalOffset = -width / 2.0f;
	}
}




const TRGBA& TDaVinciPressStartText::GetColor() const { return m_interpolatedColor; }











void TDaVinciPressStartText::Tick(float elapsed) // NONMATCHING: row 428 computes all three channels before any store, as an inlined three-float RGB setter on TRGBA would; no such setter has an evidenced name
{
	TTextScreenItem::Tick(elapsed);
	float alpha;
	m_pulseElapsed += elapsed;

	alpha = 0.5f * (1.0f + Vu0Sine(m_pulseElapsed)) * m_runTimeAlpha;

	if (m_pGlow)
		m_pGlow->SetRunTimeAlpha(alpha);

	const TRGBA& white = GetManager()->GetColor(0);
	const TRGBA& yellow = GetManager()->GetColor(7);

	m_interpolatedColor.r = yellow.r + alpha * (white.r - yellow.r); m_interpolatedColor.g = yellow.g + alpha * (white.g - yellow.g); m_interpolatedColor.b = yellow.b + alpha * (white.b - yellow.b);
}



TDaVinciLocalizedTexture::TDaVinciLocalizedTexture(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent)
{

}

void TDaVinciLocalizedTexture::Init()
{
	TTextureScreenItem::Init();

	if (StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "english") == 0)
		SetTextureIndex(0);
	else if (StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "french") == 0)
		SetTextureIndex(1);
	else if (StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "german") == 0)
		SetTextureIndex(2);
	else if (StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "italian") == 0)
		SetTextureIndex(3);
	else if (StrICmp(*IStandard->base.pIF->pStaticParams->strLanguage_text, "spanish") == 0)
		SetTextureIndex(4);
}
