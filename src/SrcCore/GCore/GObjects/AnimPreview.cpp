#include <limits.h>
#include "AnimPreview.h"
#include "InstanceManager.h"
#include "StdDynArray.hpp"
#include "StdString.h"
#include "Standard.h"
#include "StdMathTrig.h"
#include "LinkScript.h"
#include "EGInterface.h"
void TAnimPreviewData::Clear()
{
	m_strAnimPreview = "--idle--";
	m_nAnimPreviewLength = 0; m_nAnimPreviewFrame = 0; m_fAnimPreviewElapsed = 0.0f; m_fAnimScaleSpeed = 1.0f; m_nAnimPreviewMode = 0;
}
TAnimPreviewData::TAnimPreviewData()
{
	Clear();
}











void TAnimPreviewData::Tick(float fElapsed)
{
	m_fAnimPreviewElapsed += fElapsed * m_fAnimScaleSpeed;

	float fLength = TTickTime::TicksToTime(m_nAnimPreviewLength);

	m_fAnimPreviewElapsed = m_nAnimPreviewLength ? MathWrapFloat(m_fAnimPreviewElapsed, fLength) : 0.0f;
	m_nAnimPreviewFrame = TTickTime::TimeToTicks(m_fAnimPreviewElapsed);
}





TAnimPreview::TAnimPreview()
{
	m_nPreviewMode = 0;
	m_bEnableAnimation = true;
}


#include "GameExec.h"











void TAnimPreview::Prop_Serialize(TScriptDef* pDef, const TString& scriptName) // NONMATCHING: retail fills the second Prop_AddInt delay slot with INT_MAX's low half, ours with the copy of 2
{
	struct TInline
	{
		static int StringCompare(const TString* p1, const TString* p2)
		{
			return StrICmp(p1->GetBufPtr(), p2->GetBufPtr());
		}
	};

	TLinkScript::GetCharacterAnimationData(scriptName, m_dAnimPreviewList, g_pGInterface->pRes);
	m_dAnimPreviewList.Sort(TInline::StringCompare);

	const char** pDesc = new const char*[m_dAnimPreviewList.Length() + 3];

	pDesc[0] = "--idle--";
	pDesc[1] = "--Nothing--";

	for (int i = 0; i < m_dAnimPreviewList.Length(); i++)
	{
		pDesc[i + 2] = m_dAnimPreviewList[i].GetBufPtr();
	}

	pDesc[m_dAnimPreviewList.Length() + 2] = 0;
	pDef->Prop_AddDrpStr("First frame preview", m_strAnimPreview, 0, pDesc)->nSlayEdPropType = 2;
	delete[] pDesc;

	const char* pAnimationMode[] = { "Static (Not animated)", "Animate In Place", "Animate", 0 };







	pDef->Prop_AddInt("Animation preview length", m_nAnimPreviewLength, 1, INT_MIN, INT_MAX);
	pDef->Prop_AddInt("Animation preview frame", m_nAnimPreviewFrame, 0, INT_MIN, INT_MAX)->nSlayEdPropType = 2;
	pDef->Prop_AddDrp("Animation preview mode", m_nAnimPreviewMode, 0, pAnimationMode)->nSlayEdPropType = 2;
	pDef->Prop_AddFlt("Animation preview speed", m_fAnimScaleSpeed, 0, 0.0f, 10.0f);
}