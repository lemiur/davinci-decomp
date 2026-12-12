#include "ShellStartScreen.h"
#include "StdMathTrig.h"
float TDaVinciScrollingTexture::m_sGlobalOffset;



























TDaVinciStartScreen::TDaVinciStartScreen(TNewGui* pGui, TNewScreenItem* pParent)
	: TGuiScreen(pGui, pParent)
{

}

















// UNWRITTEN: void TDaVinciStartScreen::Init()
// {


























// }

// UNWRITTEN: void TDaVinciStartScreen::OnScreenSetFocus()
// {
//   int i;








// }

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

// UNWRITTEN: unsigned char TDaVinciStartScreen::ProcessInput(COMMAND command, INPUT_STREAM inputStream)
// {














// }
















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

// UNWRITTEN: void TDaVinciFlashingTexture::XML_Serialize(TXMLPropertyFormatter& f)
// {


// }










TDaVinciRotatingTexture::TDaVinciRotatingTexture(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent), m_rotationSpeed(0.0f)
{


}

void TDaVinciRotatingTexture::Init()
{
	TTextureScreenItem::Init();
	m_pSymbolItem = rtti_cast<TDaVinciFlashingTexture>(FindChild(TIDStringLiteral("ChildSymbol")));
}

// UNWRITTEN: void TDaVinciRotatingTexture::Tick(float elapsed)
// {
//   float newRotation;












// }

// UNWRITTEN: void TDaVinciRotatingTexture::XML_Serialize(TXMLPropertyFormatter& f)
// {


// }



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

// UNWRITTEN: void TDaVinciPlanet::XML_Serialize(TXMLPropertyFormatter& f)
// {




// }



TDaVinciPressStartText::TDaVinciPressStartText(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextScreenItem(pGui, pParent), m_interpolatedColor(1.0f, 1.0f, 1.0f, 1.0f),
	  m_pulseElapsed(0.0f)
{

}

void TDaVinciPressStartText::Init()
{

	m_pGlow = rtti_cast<TTextureScreenItem>(GetParentGui()->FindItem(TIDStringLiteral("StartGlow")));
}

// UNWRITTEN: void TDaVinciPressStartText::OnScreenSetFocus()
// {
//   float width;







// }




const TRGBA& TDaVinciPressStartText::GetColor() const { return m_interpolatedColor; }











// UNWRITTEN: void TDaVinciPressStartText::Tick(float elapsed)
// {
//   float alpha;
//   TRGBA& white;
//   TRGBA& yellow;










// }



TDaVinciLocalizedTexture::TDaVinciLocalizedTexture(TNewGui* pGui, TNewScreenItem* pParent)
	: TTextureScreenItem(pGui, pParent)
{

}

// UNWRITTEN: void TDaVinciLocalizedTexture::Init()
// {












// }
