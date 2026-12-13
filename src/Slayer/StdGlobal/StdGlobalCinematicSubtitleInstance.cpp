#include "StdGlobalCinematicSubtitleInstance.h"

int g_LINE_CRUNCH;








void TCinematicSubtitleInstance::DoCreate(CFontInterfaceAbstractor* pFontInterface, int font, int screenOrBoxWidth, int horzPosition, int vertPosition, localization::TText* pSpeaker, localization::TText text, float time, bool bUseAltPositionLogic, bool bShouldCenter, int maxLinesToDisplayAtOnce, bool bCenterOneLiners, int lineHeight)
{
	m_font = font;

	m_text = text;
	m_timeToDisplay = time;
	m_pFontInterface = pFontInterface;
	m_screenOrBoxWidth = screenOrBoxWidth;
	m_maxLinesToDisplayAtOnce = maxLinesToDisplayAtOnce;
	m_bCenterOneLiners = bCenterOneLiners;

	m_bShouldCenter = bShouldCenter;





	if (pSpeaker)
	{
		m_speaker = *pSpeaker;
		m_speakerWidth = m_pFontInterface->GetStringWidth(m_font, m_speaker.UnicodeString());



		unsigned char colonSpaceBuf[3] = ": ";

		m_speakerWidth += m_pFontInterface->GetStringWidth(m_font, colonSpaceBuf);

		m_bHasSpeaker = true;
	}
	else
	{
		m_speakerWidth = 0;
		m_bHasSpeaker = false;
	}

	if (bUseAltPositionLogic)
	{
		m_textRect.y = vertPosition;
		m_textRect.width = screenOrBoxWidth;
		m_textRect.x = horzPosition;
		m_textRect.height = 1000;

		int realWidth = m_textRect.width - m_speakerWidth;

		m_TextWrapper.Initialize(pFontInterface, m_font, realWidth, m_text.UnicodeString(), m_text.Length(), lineHeight, 0, 0, false, OnCustomGlyph, OnLineBreak, this, 0.0f);
	}
	else
	{


		m_textRect.y = vertPosition;
		m_textRect.width = (int)(0.8f * screenOrBoxWidth);
		m_textRect.x = (screenOrBoxWidth - m_textRect.width) / 2;
		m_textRect.height = 1000;

		int realWidth = m_textRect.width - m_speakerWidth;

		m_TextWrapper.Initialize(pFontInterface, m_font, realWidth, m_text.UnicodeString(), m_text.Length(), lineHeight, 0, 0, false, OnCustomGlyph, OnLineBreak, this, 0.0f);
	}

	m_firstDisplayedLine = 0;
	m_state = STATE_FADEIN;
	m_stateElapsed = 0;

	m_beatTime = (time - 0.05f) / m_TextWrapper.GetNumLines();
	m_lineCursor = 0;

	m_beatTime /= 2.0f;
}



void TCinematicSubtitleInstance::Create(CFontInterfaceAbstractor* pFontInterface, int font, int screenWidth, int vertPosition, localization::TText text, float time)
{
	DoCreate(pFontInterface, font, screenWidth, 0, vertPosition, 0, text, time, false, false, 2, false, 0);
}


void TCinematicSubtitleInstance::Create(CFontInterfaceAbstractor* pFontInterface, int font, int screenWidth, int vertPosition, localization::TText speaker, localization::TText text, float time)
{
	DoCreate(pFontInterface, font, screenWidth, 0, vertPosition, &speaker, text, time, false, false, 2, false, 0);
}



void TCinematicSubtitleInstance::CreateAtPosition(CFontInterfaceAbstractor* pFontInterface, int font, int textBoxWidth, int horzPosition, int vertPosition, localization::TText speaker, localization::TText text, float time, int lineHeight)
{
	DoCreate(pFontInterface, font, textBoxWidth, horzPosition, vertPosition, &speaker, text, 1.7f * time, true, false, 3, true, lineHeight);
}

void TCinematicSubtitleInstance::CreateAtPosition(CFontInterfaceAbstractor* pFontInterface, int font, int textBoxWidth, int horzPosition, int vertPosition, localization::TText text, float time, int lineHeight)
{
	DoCreate(pFontInterface, font, textBoxWidth, horzPosition, vertPosition, 0, text, 1.7f * time, true, false, 3, true, lineHeight);
}

void TCinematicSubtitleInstance::Tick(float elapsed)
{
	m_stateElapsed += elapsed;

	switch (m_state)
	{
	case STATE_FADEIN:
		if (m_stateElapsed > 0.05f)


			m_state = STATE_RESTING;
		break;

	case STATE_RESTING:
		if (m_stateElapsed > m_beatTime)
		{
			m_stateElapsed = 0;
			++m_lineCursor;

			if (m_lineCursor > m_firstDisplayedLine + m_maxLinesToDisplayAtOnce - 1)
			{
				m_state = STATE_SWITCHING_LINES;
			}

			if (m_lineCursor >= m_TextWrapper.m_numLines)
				m_state = STATE_FADEOUT;
		}


		break;
	case STATE_SWITCHING_LINES:

		if (m_stateElapsed > m_beatTime / 2)
		{
			m_firstDisplayedLine = m_lineCursor;
		}
		if (m_stateElapsed > m_beatTime)
		{
			m_stateElapsed = 0;
			m_state = STATE_RESTING;
		}
		break;

	case STATE_FADEOUT:
		if (m_stateElapsed > m_beatTime)

			m_state = STATE_DEAD;
		break;
	}

}

void TCinematicSubtitleInstance::Draw() // NONMATCHING: subtitle color conversion and opacity scheduling differ
{
	if (m_state == STATE_DEAD)
		return;

	if (m_stateElapsed == STATE_FADEOUT) // BUG: compares elapsed time to the state value 3.
	{
		m_speakerColor.a = 1.0f - m_stateElapsed / m_beatTime;
	}
	else if (m_state == STATE_FADEIN)
	{
		m_speakerColor.a = m_stateElapsed / 0.05f;
	}
	else
		m_speakerColor.a = 1.0f;



	if (m_state == STATE_SWITCHING_LINES)
	{
		if (m_stateElapsed >= m_beatTime / 2)
		{

			m_textColor.a = (m_stateElapsed - m_beatTime / 2) / (m_beatTime / 2);
		}
		else
		{
			m_textColor.a = 1.0f - m_stateElapsed / (m_beatTime / 2);
		}
	}
	else
	{
		m_textColor.a = m_speakerColor.a;
	}


	if (m_bCenterOneLiners && m_TextWrapper.GetNumLines() == 1)
	{

		float w = m_screenOrBoxWidth;
		int speakerWidth = 0;



		unsigned char colonSpaceBuf[3] = ": ";

		if (m_bHasSpeaker)
		{
			speakerWidth = m_pFontInterface->GetStringWidth(m_font, m_speaker.UnicodeString());
			speakerWidth += m_pFontInterface->GetStringWidth(m_font, colonSpaceBuf);
		}

		int x = (w - m_TextWrapper.GetLineWidth(0) - speakerWidth) / 2;

		x += m_textRect.x;

		if (m_bHasSpeaker)
		{

			m_pFontInterface->DrawString(m_font, x, m_textRect.y, m_speaker.UnicodeString(), m_speakerColor, 0);






			x += speakerWidth; // QUIRK: this width already includes the separator.

			m_pFontInterface->DrawString(m_font, x, m_textRect.y, colonSpaceBuf, m_speakerColor, 0);





			x += m_pFontInterface->GetStringWidth(m_font, colonSpaceBuf);
		}

		int cursorY = m_textRect.y;
		m_TextWrapper.RenderLine(0, x, m_textRect.y, x, cursorY, m_textColor);
		return;
	}


	if (m_bHasSpeaker)
	{

		m_pFontInterface->DrawString(m_font, m_textRect.x, m_textRect.y, m_speaker.UnicodeString(), m_speakerColor, 0);








		unsigned char colonSpaceBuf[3] = ": ";

		m_pFontInterface->DrawString(m_font, m_textRect.x + m_pFontInterface->GetStringWidth(m_font, m_speaker.UnicodeString()),
			m_textRect.y, colonSpaceBuf, m_speakerColor, 0);
	}





	int startLine = m_firstDisplayedLine;

	int cursorX = m_textRect.x + m_speakerWidth;
	int cursorY = m_textRect.y;

	int y = m_textRect.y;

	for (int q = 0; q < m_maxLinesToDisplayAtOnce && q + startLine < m_TextWrapper.GetNumLines(); ++q)
	{
		if (m_bShouldCenter)
		{

			float w = m_screenOrBoxWidth;
			int x = (w - m_TextWrapper.GetLineWidth(q + startLine)) / 2;
			m_TextWrapper.RenderLine(q + startLine, x, y, x, cursorY, m_textColor);
		}
		else
		{
			m_TextWrapper.RenderLine(q + startLine, m_textRect.x + m_speakerWidth, y, cursorX, cursorY, m_textColor);
		}
	}

}








bool TCinematicSubtitleInstance::OnCustomGlyph(const unsigned char*, unsigned short&, TRGBA&, const TRectangle&, int&, int&, bool, void*) { return false; }




void TCinematicSubtitleInstance::OnLineBreak(const unsigned char*, unsigned short&, TRGBA&, const TRectangle&, int&, int& newCursorY, unsigned char, int, bool, void*)
{
	newCursorY -= g_LINE_CRUNCH;
}
