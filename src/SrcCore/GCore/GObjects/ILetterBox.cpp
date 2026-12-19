#include "ILetterBox.h"
#include "InstanceManager.h"
#include "TGCoreInterface.h"
#include "StdAssert.h"

const float LETTERBOX_DEFAULT_SIZE = 0.166f;

IMPLEMENT_SINGLETON(ILetterBox, IEntity)

ILetterBox::ILetterBox() : m_IsVertical(false)
{

	managerFlags |= MANAGER_SINGLETON | 0x100000 | 8;

	m_fBoxSize = LETTERBOX_DEFAULT_SIZE;
	m_fPercentClosed = 0.0f;

	m_nState = LETTERBOX_OPEN;
	m_fTweenTimeLeft = 0.0f;
}

void ILetterBox::Activate(bool bActivate, float fTween, float fSize, bool bVertical)
{
	if (fSize > 0.5f)
	{
		Warning(WARNING_Programming, TString("ILetterBox::Activate : fSize = %.3f should be no larger than 0.5", fSize));
		fSize = 0.5f;
	}

	if (bActivate)
	{
		m_IsVertical = bVertical;


		switch (m_nState)
		{



		case LETTERBOX_OPENING:
		{
			float fCurrentSize = m_fPercentClosed * m_fBoxSize;

			m_nState = LETTERBOX_CLOSING;
			m_fTweenTimeLeft = (fSize - fCurrentSize) / (fSize / fTween);
			m_fTotalTweenTime = fTween;
			m_fBoxSize = fSize;
			break;
		}

		case LETTERBOX_OPEN:

			m_nState = LETTERBOX_CLOSING;
			m_fTweenTimeLeft = fTween;
			m_fTotalTweenTime = fTween;
			m_fBoxSize = fSize;
			break;

		case LETTERBOX_CLOSING:
		case LETTERBOX_CLOSED:
			break;
		}
	}


	else
	{

		m_IsVertical = false;


		switch (m_nState)
		{
		case LETTERBOX_OPENING:
		case LETTERBOX_OPEN:
			break;



		case LETTERBOX_CLOSING:
			m_fTweenTimeLeft = fTween * (m_fTotalTweenTime - m_fTweenTimeLeft) / m_fTotalTweenTime;
			// The store below replaces the interpolated time when reversing a close.
			m_nState = LETTERBOX_OPENING;
			m_fTweenTimeLeft = fTween;
			m_fTotalTweenTime = fTween;
			break;

		case LETTERBOX_CLOSED:

			m_nState = LETTERBOX_OPENING;
			m_fTweenTimeLeft = fTween;
			m_fTotalTweenTime = fTween;
			break;
		}
	}



	if (m_nState == LETTERBOX_CLOSING || m_nState == LETTERBOX_OPENING)
		TGCoreInterface::GetGCoreInterface()->KillDialogText();

	if (m_fTotalTweenTime <= 0.0f && m_nState == LETTERBOX_CLOSING)
	{
		m_nState = LETTERBOX_CLOSED;
		m_fPercentClosed = 1.0f;
		m_fTweenTimeLeft = 0.0f;
	}
}


#include "Manager_Object.h"
#include "GO.h"
#include "GameExec.h"
#include "EGInterface.h"
#include "GameAPI.h"
#include "RenderInterface.h"
#include "StdColor.h"





void ILetterBox::Tick(const TGTickParams& params)
{
	switch (m_nState)
	{
	case LETTERBOX_CLOSING:
		m_fTweenTimeLeft -= params.elapsed;
		if (m_fTweenTimeLeft < 0.0f)
		{
			m_fTweenTimeLeft = 0.0f;
			m_nState = LETTERBOX_CLOSED;
		}

		m_fPercentClosed = (m_fTotalTweenTime - m_fTweenTimeLeft) / m_fTotalTweenTime;
		break;

	case LETTERBOX_OPENING:
		m_fTweenTimeLeft -= params.elapsed;
		if (m_fTweenTimeLeft < 0.0f)
		{
			m_fTweenTimeLeft = 0.0f;
			m_nState = LETTERBOX_OPEN;
		}

		m_fPercentClosed = 1.0f - (m_fTotalTweenTime - m_fTweenTimeLeft) / m_fTotalTweenTime;
		break;
	}
}

void ILetterBox::PostRender(const TGRenderParams& params)
{
	int nWidth, nHeight;






	g_pGInterface->pEngine->Draw_QueryResolution(&nWidth, &nHeight, 0);
	float fBarHeight = nHeight * m_fBoxSize;


	TRectangle upperBar(0, 0, nWidth, int(fBarHeight));
	TRectangle lowerBar(0, int(nHeight - fBarHeight), nWidth, nHeight);

	TGOFont::Draw2D_Rectangle(&upperBar, true, TRGBA(1.0f, 0.0f, 0.0f, 0.0f), false, 0.0f, true);
	TGOFont::Draw2D_Rectangle(&lowerBar, true, TRGBA(1.0f, 0.0f, 0.0f, 0.0f), false, 0.0f, true);
































}

bool ILetterBox::IsClosed() const
{
	return m_nState == LETTERBOX_CLOSING || m_nState == LETTERBOX_CLOSED;
}
