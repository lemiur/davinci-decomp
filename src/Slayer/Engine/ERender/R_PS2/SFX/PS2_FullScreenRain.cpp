#include "PS2_FullScreenRain.h"

















































PS2FSRain::PS2FSRain()
{
	m_bActive = false;

	m_density = 0;
}



PS2FSRain::~PS2FSRain()
{
}



void PS2FSRain::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}






void PS2FSRain::SetParams(float fogDensity) { m_density = fogDensity; }





// UNWRITTEN: void PS2FSRain::Render()
// {
//   PS2Surface* m_pTexture;
//   PS2Surface* pRenderTarget3;
//   PS2Surface* pRenderTarget4;
//   float brightness;















































// }
