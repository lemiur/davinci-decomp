#include "PS2_FullScreenBlur.h"






































PS2FSBlur::PS2FSBlur()
{
	m_bActive = false;
	m_alpha = 128;
}



PS2FSBlur::~PS2FSBlur()
{

}



void PS2FSBlur::SetParams(float red, float green, float blue, float blendScale)
{
	if (this)
	{
		m_red = (unsigned int)(128 * red);
		m_green = (unsigned int)(128 * green);
		m_blue = (unsigned int)(128 * blue);
		m_alpha = (unsigned int)(128 * blendScale);

		if (m_red > 128) m_red = 128;
		if (m_green > 128) m_green = 128;
		if (m_blue > 128) m_blue = 128;
		if (m_alpha > 128) m_alpha = 128;
	}
}



void PS2FSBlur::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}



// UNWRITTEN: void PS2FSBlur::Render()
// {
//   PS2Surface* pRenderTarget;
//   PS2Surface* pRenderBlur1;
//   PS2Surface* pRenderBlur2;













































// }
