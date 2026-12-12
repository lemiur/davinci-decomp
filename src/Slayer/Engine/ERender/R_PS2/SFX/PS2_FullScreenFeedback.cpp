#include "PS2_FullScreenFeedback.h"




































PS2FSFeedback::PS2FSFeedback()
{
	m_bActive = false;
	m_alphaScale = 64;
}



PS2FSFeedback::~PS2FSFeedback()
{
}



void PS2FSFeedback::SetParams(float scale)
{
	if (this)
	{
		m_alphaScale = (int)(128 * scale);

		if (m_alphaScale < 1) m_alphaScale = 1;
		else if (m_alphaScale > 128) m_alphaScale = 128;
	}
}



void PS2FSFeedback::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;
	}
}



// UNWRITTEN: void PS2FSFeedback::Render()
// {









// }
