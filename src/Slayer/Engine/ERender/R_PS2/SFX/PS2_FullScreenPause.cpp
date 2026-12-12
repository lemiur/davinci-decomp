#include "PS2_FullScreenPause.h"






































PS2FSPause::PS2FSPause()
{
	m_bActive = false;
	m_pTexture = 0;
	m_alphaVal = 0;
}



PS2FSPause::~PS2FSPause()
{

}



void PS2FSPause::SetParams(float alphaScale)
{
	if (this)
	{
		m_alphaVal = (int)(128 * alphaScale);

		if (m_alphaVal > 128) m_alphaVal = 128;
	}
}



void PS2FSPause::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}



// UNWRITTEN: void PS2FSPause::Render()
// {
//   PS2Surface* pRenderTarget3;
//   PS2Surface* pRenderTarget4;

























































// }
