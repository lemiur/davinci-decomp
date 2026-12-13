#include "StdGlobalLineWrappedText.h"
#include "ps2_vu0.h"



static void CopyText(unsigned char* dst, const unsigned char* src, int length)
{
	for (int i = 0; i < length; ++i)
		*dst++ = *src++;
	*dst = 0;
}

static int GetMaxLineWidth(const TLineWrappedText& text)
{
	int width = 0;
	for (int i = 0; i < text.m_numLines; ++i)
	{
		int lineWidth = text.GetLineWidth(i);
		if (width < lineWidth)
			width = lineWidth;
	}
	return width;
}

























void TLineWrappedText::Initialize(CFontInterfaceAbstractor* pFontInterface, int font, int& width, // NONMATCHING: chunk iteration and shared array inlining
	const unsigned char* pStrText, int textLength, unsigned char nLineHeight, unsigned char nMaxGlyphWidth,
	unsigned char nTextVertOffset, bool bCenter, CustomGlyphCB pCustomGlyphCBFunc,
	LineBreakCB pLineBreakCBFunc, void* pCallbackArg, float angle)
{



	m_Angle = angle;

	m_Chunks.Clear();
	int numChunks = 0;
	int curChunk = 0;
	for (int notCountingChunks = 0; notCountingChunks < 2; ++notCountingChunks)
	{
		const unsigned char* unicodeText = pStrText;




		m_pFontInterface = pFontInterface;
		m_Font = font;
		m_pStrText = pStrText;
		m_nTextVertOffset = nTextVertOffset;
		m_bCenterJustify = bCenter;
		m_pCustomGlyphCBFunc = pCustomGlyphCBFunc;
		m_pLineBreakCBFunc = pLineBreakCBFunc;
		m_pCallbackArg = pCallbackArg;
		m_Width = width;


		TRectangle rectTextbox;
		rectTextbox.width = width;
		rectTextbox.height = 1000;
		rectTextbox.x = rectTextbox.y = 0;

		int cursorX = rectTextbox.x;
		int cursorY = rectTextbox.y;
		unsigned short ndx, anchor = 0;
		bool bLineBreak = false;
		bool bAtLeastOneChunkOnThisLine = false;
		int lineNum = 0;
		int curline = 0;
		TRGBA color(1, 1, 1, 1);



		if (!nLineHeight)
		{
			nLineHeight = m_pFontInterface->GetHeight(font);
		}

		m_Height = nLineHeight;
		m_nLineHeight = nLineHeight;



		if (!nMaxGlyphWidth)
		{
			nMaxGlyphWidth = 10;
		}
		m_nMaxGlyphWidth = nMaxGlyphWidth;


		if (!textLength)
			return;

		while (anchor < textLength)
		{
			int endIndex;

			if (bLineBreak || cursorX + m_nMaxGlyphWidth > rectTextbox.x + rectTextbox.width)
			{
				++lineNum;

				int oldcursorY = cursorY;

				cursorX = rectTextbox.x;
				cursorY += m_nLineHeight;

				if (pLineBreakCBFunc)
				{

					pLineBreakCBFunc(unicodeText, anchor, color, rectTextbox, cursorX, cursorY, nLineHeight, lineNum, true, pCallbackArg);
				}


				m_Height += cursorY - oldcursorY;
				bAtLeastOneChunkOnThisLine = false;

				if (notCountingChunks)
				{
					TChunkSpecifier& chunk = m_Chunks[curChunk++];

					chunk.m_endNdx = anchor;
					chunk.m_startNdx = anchor;
					chunk.m_line = curline++;
					chunk.m_Opcode = CHUNKOP_LINEBREAK;

					chunk.m_pixelWidth = 0;
				}
				else
				{
					++numChunks;
				}


				while (unicodeText[anchor] == ' ' && anchor < textLength)
					++anchor;

				bLineBreak = false;
			}


			if (pLineBreakCBFunc && !lineNum)
			{
				pLineBreakCBFunc(unicodeText, anchor, color, rectTextbox, cursorX, cursorY, nLineHeight, lineNum, true, pCallbackArg);
			}

			bool bFoundGlyph = false;

			if (unicodeText[anchor] == '\\')
			{
				int oldanchor = anchor;
				int oldcursorx = cursorX;


				if (pCustomGlyphCBFunc)
					bFoundGlyph = pCustomGlyphCBFunc(unicodeText, anchor, color, rectTextbox, cursorX, cursorY, true, pCallbackArg);

				if (bFoundGlyph)
				{
					if (notCountingChunks)
					{
						TChunkSpecifier& chunk = m_Chunks[curChunk++];

						chunk.m_startNdx = oldanchor;
						chunk.m_endNdx = anchor;
						chunk.m_line = curline;
						chunk.m_Opcode = CHUNKOP_CUSTOMGLYPH;
						chunk.m_pixelWidth = cursorX - oldcursorx;
					}
					else
					{
						++numChunks;
					}
					bAtLeastOneChunkOnThisLine = true;
				}


				else if (unicodeText[anchor + 1] == 'n')
				{
					bLineBreak = true;
					anchor += 2;
					bFoundGlyph = true;
				}
			}


			if (bFoundGlyph)
				continue;




			int lastSpace = -1;
			int ndxDelta = 0;

			ndx = anchor;
			if (unicodeText[ndx] == '\\')
				++ndx;
			for (; ndx < textLength; ++ndx)
			{
				if (unicodeText[ndx] == ' ')
				{
					lastSpace = ndx;
					continue;
				}
				if (ndx > anchor)
				{
					unsigned char buff[256];
					int chunkWidth;


					CopyText(buff, unicodeText + anchor, ndx - anchor);
					chunkWidth = m_pFontInterface->GetStringWidth(font, buff);
					if (cursorX + chunkWidth > rectTextbox.x + rectTextbox.width)
					{

						if (lastSpace == -1)
						{






							if ((notCountingChunks && curChunk && m_Chunks[curChunk - 1].m_line == curline) ||
								(!notCountingChunks && bAtLeastOneChunkOnThisLine))
							{


								ndx = anchor;
							}
							else
							{
								ndx = ndx - 1;
								ndxDelta = 0;
							}
						}
						else
						{

							ndx = lastSpace;
							ndxDelta = 1;
						}
						bLineBreak = true;
						break;
					}
				}

				if (unicodeText[ndx] == '\\')
					break;
			}


			if (ndx > textLength)
			{
				ndx = textLength;
			}
			endIndex = ndx;







			unsigned char buff[256];
			CopyText(buff, unicodeText + anchor, endIndex - anchor);
			bAtLeastOneChunkOnThisLine = true;

			if (notCountingChunks)
			{
				TChunkSpecifier& chunk = m_Chunks[curChunk++];
				chunk.m_startNdx = anchor;
				chunk.m_endNdx = ndx;
				chunk.m_line = curline;
				chunk.m_Opcode = CHUNKOP_NORMALTEXT;
				chunk.m_pixelWidth = m_pFontInterface->GetStringWidth(font, buff);
				cursorX += chunk.m_pixelWidth;
			}
			else
			{
				++numChunks;
				cursorX += m_pFontInterface->GetStringWidth(font, buff);
			}

			anchor = endIndex + ndxDelta;

		}

		m_numLines = curline + 1;

		if (!notCountingChunks)
		{


			m_Chunks.SetLength(numChunks);
		}




	}



	int maxWidth = GetMaxLineWidth(*this);
	if (maxWidth < m_Width)
	{
		m_Width = maxWidth;
	}


	width = m_Width;

}


int TLineWrappedText::GetLineWidth(int lineNum) const
{
	int totalLineWidth = 0;

	const TChunkSpecifier* iter;
	for (iter = m_Chunks.Begin(); iter != m_Chunks.End(); ++iter)
	{
		if (iter->m_line == lineNum)
			break;


	}

	while (iter != m_Chunks.End() && iter->m_line == lineNum)
	{
		totalLineWidth += iter->m_pixelWidth;
		++iter;
	}
	return totalLineWidth;
}

void TLineWrappedText::RenderLine(int lineNum, int leftMargin, int topMargin, int& cursorX, int& cursorY, TRGBA& color) // NONMATCHING: chunk iteration register allocation and line break layout differ
{
	TRectangle dummyTextRect(leftMargin, topMargin, m_Width, 1000);

	TChunkSpecifier* iter = m_Chunks.Begin();
	for (; iter != m_Chunks.End(); ++iter)
	{
		if (iter->m_line == lineNum)
			break;

	}
	if (iter == m_Chunks.End())
	{
		return;
	}




	if (m_bCenterJustify)
	{
		cursorX = leftMargin + (m_Width - GetLineWidth(lineNum)) / 2;
	}
	else if (m_bRightJustify)
	{
		cursorX = leftMargin + m_Width - GetLineWidth(lineNum);
	}

	while (iter != m_Chunks.End() && iter->m_line == lineNum)
	{
		switch (iter->m_Opcode)
		{
		case CHUNKOP_CUSTOMGLYPH:
		{
			unsigned short ndx = iter->m_startNdx;
			m_pCustomGlyphCBFunc(m_pStrText, ndx, color, dummyTextRect, cursorX, cursorY, false, m_pCallbackArg);

			break;
		}

		case CHUNKOP_LINEBREAK:

			cursorX = leftMargin + m_nLineHeight * lineNum * Vu0Sine(m_Angle);
			cursorY += m_nLineHeight * Vu0Cosine(m_Angle);

			if (m_pLineBreakCBFunc)
			{

				m_pLineBreakCBFunc(m_pStrText, iter->m_startNdx, color, dummyTextRect,
					cursorX, cursorY, m_nLineHeight, lineNum, false, m_pCallbackArg);
			}
			break;

		case CHUNKOP_NORMALTEXT:
		{


			unsigned char* pIntraStringStart = const_cast<unsigned char*>(m_pStrText + iter->m_startNdx);
			unsigned char displaced = m_pStrText[iter->m_endNdx];


			pIntraStringStart[iter->m_endNdx - iter->m_startNdx] = 0;

			m_pFontInterface->DrawString(m_Font, cursorX, cursorY + m_nTextVertOffset, pIntraStringStart, color, m_Angle);








			pIntraStringStart[iter->m_endNdx - iter->m_startNdx] = displaced;
			cursorX += iter->m_pixelWidth;
			break;
		}
		}

		++iter;
	}
}

void TLineWrappedText::RenderAllLines(int offsetX, int offsetY, TRGBA color, bool bCenterJustify, bool bRightJustify)
{
	int leftMargin = offsetX;
	int topMargin = offsetY;

	m_bCenterJustify = bCenterJustify;
	m_bRightJustify = bRightJustify;

	for (int q = 0; q < m_numLines; ++q)
	{
		RenderLine(q, leftMargin, topMargin, offsetX, offsetY, color);
	}
}
