#include "CinematicSubtitle.h"
#include "INewGuiManager.h"















void TCinematic2DItem::Tick(float elapsed)
{
	m_totalElapsed += elapsed;

	if (m_totalElapsed >= m_duration)
		m_pManager->RemoveCinematic2DItem(this);
}









// UNWRITTEN: TCinematicText::TCinematicText(int fontID, float xCordinate, float yCordinate, TIDString textTag, float duration, float fadeInTime, float fadeOutTime, const TColor& color)
















// UNWRITTEN: void TCinematicText::PostRender()


















TCinematicTexture::TCinematicTexture(void* textureHandle, float xCordinate, float yCordinate, float height, float width, float duration, float fadeInTime, float fadeOutTime)
{
	m_textureHandle = textureHandle;

	m_duration = duration;
	m_fadeInTime = fadeInTime;
	m_fadeOutTime = fadeOutTime;

	m_upperLeftCorner.Set(xCordinate, yCordinate);
	m_lowerRightCorner.Set(xCordinate + width, yCordinate + height);
}

void TCinematicTexture::PostRender()
{





	TRGBA color(1.0f, 1.0f, 1.0f, 1.0f);

	if (m_totalElapsed <= m_fadeInTime)
	{
		color.a *= m_totalElapsed / m_fadeInTime;
	}
	else if (m_totalElapsed >= m_duration - m_fadeOutTime)
	{
		color.a *= (m_duration - m_totalElapsed) / m_fadeOutTime;
	}

	TGuiTextureRenderer::Render(m_textureHandle, 8800, m_upperLeftCorner, m_lowerRightCorner, color, false);
}




void TCinematic2DItemManager::Tick(float elapsed)
{
	for (int i = 0; i < m_dCinematic2DItemList.Length(); i++)
		m_dCinematic2DItemList[i]->Tick(elapsed);
}

void TCinematic2DItemManager::PostRender()
{
	for (int i = 0; i < m_dCinematic2DItemList.Length(); i++)
		m_dCinematic2DItemList[i]->PostRender();
}

void TCinematic2DItemManager::AddCinematic2DItem(TCinematic2DItem* pCinematicText)
{
	pCinematicText->SetManager(this);

	m_dCinematic2DItemList.Add(pCinematicText);
}










void TCinematic2DItemManager::Event_StopPlaying() { ClearAndDelete(m_dCinematic2DItemList); }
