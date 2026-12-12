#include "RenderSubtitles.h"
#include "EGInterface.h"
#include "EngineMain.h"
#include "GameAPIScene.h"
#include "EGlobalInterfaceTexture.h"
#include "StdGlobalIDStringTable.h"
#include "StdGlobalRenderExt.h"
#include "RenderInterface.h"
#include "StdTextReader.h"
#include "StdFileName.h"
#include "stdMemory.h"

static inline float SubtitleElapsed(float elapsed)
{
	if (!(0.0f < elapsed))
		elapsed = 0.0f;
	return elapsed;
}
static inline void SubtitleScale(float& scaleX, float& scaleY)
{
	scaleX = (1.0f / 640.0f) * gI->pRender->GetState()->width;
	scaleY = (1.0f / 480.0f) * gI->pRender->GetState()->height;
}

float TRenderExtFontAdapter::GetStringWidth(int, const unsigned char* pszText) { return gI->pRenderExt->Font_GetStringWidth(m_pSubtitleRenderer->m_pFont, pszText, 1.0f); }



float TRenderExtFontAdapter::GetHeight(int) { return gI->pRenderExt->Font_GetHeight(m_pSubtitleRenderer->m_pFont, 1.0f); }





void TRenderExtFontAdapter::DrawStringAbsoluteCoordinate(int, float x, float y, const unsigned char* pszText, const TColor& color, float angle)
{
	gI->pRenderExt->Font_SetFont(m_pSubtitleRenderer->m_pFont);
	gI->pRenderExt->Font_DrawString(x, y, pszText, color, 1.0f, 1.0f, -1, angle);
}




void TRenderExtFontAdapter::DrawString(int, float x, float y, const unsigned char* pszText, const TColor& color, float angle) // NONMATCHING: screen scale and position register allocation
{





	float scaleX, scaleY;

	SubtitleScale(scaleX, scaleY);



	x *= scaleX;
	y *= scaleY;
	gI->pRenderExt->Font_SetFont(m_pSubtitleRenderer->m_pFont);
	gI->pRenderExt->Font_DrawString(x, y, pszText, color, scaleX, scaleY, -1, angle);
}


void* TIF_SubtitleRenderer_Implement::LoadSubtitleFont(const char* pFontFilename)
{

	if (!m_pFont)
	{
		bool UseAsianFont = false;






		TString AsianTextFileName("Interfc\\fonts\\font_mm_small01");
		TString AsianFontFileName("Interfc\\fonts\\font_mm_small01");

		if (!StrCmp(IStandard->base.pIF->pLanguageString_text, "_JPN"))
		{
			UseAsianFont = true;

			AsianTextFileName = "Interfc\\fonts\\font_japanese";
			AsianFontFileName = "Interfc\\fonts\\font_japanese";


			AsianTextFileName.Append("_ps2");
			AsianFontFileName.Append("_ps2");

		}
		else if (!StrCmp(IStandard->base.pIF->pLanguageString_text, "_KOR"))
		{
			UseAsianFont = true;

			AsianTextFileName = "Interfc\\fonts\\font_korean";
			AsianFontFileName = "Interfc\\fonts\\font_korean";


			AsianTextFileName.Append("_ps2");
			AsianFontFileName.Append("_ps2");

		}
		else if (!StrCmp(IStandard->base.pIF->pLanguageString_text, "_TCH"))
		{
			UseAsianFont = true;

			AsianTextFileName = "Interfc\\fonts\\font_chinese";
			AsianFontFileName = "Interfc\\fonts\\font_chinese";
		}

		TString fontFile("%s\\fonts\\%s", "Interfc", pFontFilename);
		TETexture* pTexture = static_cast<TETexture*>(gI->pRes->Lock(fontFile, 0, 0));




		if (UseAsianFont)
		{
			int textureWidth;
			int textureHeight;


			pTexture = static_cast<TETexture*>(StdGetInterface()->base.pIF->pTexture->Cache(AsianFontFileName, &textureWidth, &textureHeight, true, true, true));
		}


		fontFile += ".txt";

		TTextReaderParams textparams(" ", "", " ", "");
		TString textFileName(fontFile);

		TTextReader* pReader = gI->pRes->TextFileLock(textFileName, 16, textparams, 0);



		if (UseAsianFont)
		{
			gI->pRes->Unlock(pReader);

			AsianTextFileName.Append(".txt");

			TFileName fileName(AsianTextFileName);
			pReader = new TTextReader(fileName, textparams);
		}

		m_pFont = static_cast<TFont*>(gI->pRenderExt->Font_CreateFromFile(pTexture, pReader, 1.0f));



		if (UseAsianFont)
			delete pReader;
		else
			gI->pRes->Unlock(pReader);
	}


	gI->pRenderExt->Font_SetFont(m_pFont);

	return m_pFont;
}

bool TIF_SubtitleRenderer_Implement::Init(const TFileName& movieFilename, const char* pFontFilename)
{
	LoadSubtitleFont(pFontFilename);



	m_subtitleIdx = 0;
	m_totalTime = 0.0f;
	m_drawSubtitle = false;
	m_showSubtitle = IStandard->base.pIF->pStaticParams->subTitles;

	m_lastUpdateTicks = 0;
	m_disableSubtitle = false;
	m_subtitleLines.Clear();
	m_pSpeakerNames.Clear();
	m_pLines.Clear();
	if (IStandard->base.pIF->pMovieSubtitleManager)
	{
		if (!IStandard->base.pIF->pMovieSubtitleManager->Query(movieFilename.GetFile(), m_subtitleLines))
		{
			return false;
		}
	}


	for (int i = 0; i < m_subtitleLines.Length(); ++i)
	{
		const TMovieSubtitleManager::TLineEntry& line = m_subtitleLines[i];

		if (line.m_bHasSpeaker)
		{
			if (StrCmp(IStandard->base.pIF->pMovieSubtitleManager->String(line.m_speaker), "IDS_SPEAKER_CRAWL_NA"))
			{
				m_pSpeakerNames.Add(IStandard->base.pIF->pStringTable->GetLocalText(TIDString(IStandard->base.pIF->pMovieSubtitleManager->String(line.m_speaker)), 0));
			}
			else
			{
				m_pSpeakerNames.Add(IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral(""), 0));
			}
		}
		else
		{
			m_pSpeakerNames.Add(IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral(""), 0));
		}
		m_pLines.Add(IStandard->base.pIF->pStringTable->GetLocalText(line.m_stringID, 0));
	}

	return true;
}

void TIF_SubtitleRenderer_Implement::Update(int frameNum)
{
	if (m_disableSubtitle)
		return;

















	float oldTotalTime = m_totalTime;














	m_totalTime = frameNum / 29.97f;
	float elapsed = SubtitleElapsed(m_totalTime - oldTotalTime);



	if (m_subtitleLines.Length() && m_subtitleIdx < m_subtitleLines.Length())
	{
		if (m_totalTime > m_subtitleLines[m_subtitleIdx].m_startTime)
		{






			if (m_showSubtitle)
			{
				if (m_pSpeakerNames[m_subtitleIdx].IsEmpty())
				{
					m_subtitleInstance.Create(&m_fontAdapter, 0, 640, 380, m_pLines[m_subtitleIdx], m_subtitleLines[m_subtitleIdx].m_duration);





				}
				else
				{
					m_subtitleInstance.Create(&m_fontAdapter, 0, 640, 380, m_pSpeakerNames[m_subtitleIdx], m_pLines[m_subtitleIdx], m_subtitleLines[m_subtitleIdx].m_duration);
				}
			}







			++m_subtitleIdx;
			m_drawSubtitle = true;
		}
	}

	if (m_showSubtitle && m_drawSubtitle)
	{

		m_subtitleInstance.Tick(elapsed);



		int width = gI->pRender->pState->width;
		int height = gI->pRender->pState->height;

		TRectangle lowerLetterbox(0, int(376.0f * ((1.0f / 480.0f) * height)), width, int(104.0f * ((1.0f / 480.0f) * height)));
		gI->pRenderExt->Draw2D_Rectangle(&lowerLetterbox, true, TColor(255, 0, 0, 0), false, 0.0f, false);

		m_subtitleInstance.Draw();
	}


}

void TIF_SubtitleRenderer_Implement::Enable(bool enabled)
{
	m_disableSubtitle = !enabled;
}
