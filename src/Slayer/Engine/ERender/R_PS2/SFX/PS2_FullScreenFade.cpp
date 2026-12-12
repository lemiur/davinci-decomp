// flags: -inline deferred
// The constructor expands the parameter setters defined below.
#include "PS2_FullScreenFade.h"
#include "StdMoviePS2.h"




































PS2FSFade::PS2FSFade()
{
	m_pFXBuffer = 0;
	m_bActive = false;

	SetParams(3.0f);
}



PS2FSFade::~PS2FSFade()
{
}



void PS2FSFade::SetParams(float timeSeconds)
{
	if (this)
	{
		m_time = 1000.0f * timeSeconds;
		m_timeScale = 1.0f / m_time;
	}
}



void PS2FSFade::SetActive(bool isActive)
{
	if (this)
	{
		m_bActive = isActive;

		if (!isActive)
		{
			if (m_pFXBuffer)
			{
				m_pFXBuffer->Delete();
				m_pFXBuffer = 0;
			}
		}
	}
}



// UNWRITTEN: void PS2FSFade::Render()
// {















































// }
