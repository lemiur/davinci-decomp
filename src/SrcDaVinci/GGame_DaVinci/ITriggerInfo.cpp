#include "ITriggerInfo.h"
#include "InstanceManager.h"
#include "GO.h"
#include "INewGuiManager.h"
#include "IDaVinciGameShell.h"
#include "EGInterface.h"
#include "StdGlobalIDStringTable.h"

IMPLEMENT_INSTANCE(ITriggerInfo, "ITriggerBound")


ITriggerInfo::ITriggerInfo()
{
	managerFlags |= 0x100000;
	m_NextButton = 0;
	m_ExitButton = 0;
	m_TextItem = 0;
	m_NextButtonText = 0;
	m_ExitButtonText = 0;
	m_triggerWhenComplete = 0;
	m_triggerWhenCancelled = 0;
	m_InfoCounter = 0;
	m_fadeDown = false;
	m_fadeTime = 0.0f;
	m_IsPaused = false;
	m_IsActive = false;
	m_headerText = 0;
	m_headerAlphaFadeAmount = 0.0f;
}

bool ITriggerInfo::Init()
{
	if (!ITriggerBound::Init())
		return false;
	int i;
	TString id;
	for (i = 0; ; i++)
	{
		id.Set("%s_%d", *m_InfoTextIDBase, i);
		localization::TText text = IStandard->base.pIF->pStringTable->GetLocalText(TIDStringLiteral(*id), 0);
		if (text.IsEmpty())
			break;

		m_infoTextList.Add(text);
	}

	if (m_infoTextList.Length() <= 0)
	{

		return false;
	}

	m_NextButton = rtti_cast<TNewScreenItem>(IDaVinciGameShell::m_instance->GetCurrentGui()->FindItem(TIDStringLiteral("InfoNextButton")));
	m_ExitButton = rtti_cast<TNewScreenItem>(IDaVinciGameShell::m_instance->GetCurrentGui()->FindItem(TIDStringLiteral("InfoExitButton")));
	m_NextButtonText = rtti_cast<TTextScreenItem>(IDaVinciGameShell::m_instance->GetCurrentGui()->FindItem(TIDStringLiteral("InfoNextButtonText")));
	m_ExitButtonText = rtti_cast<TTextScreenItem>(IDaVinciGameShell::m_instance->GetCurrentGui()->FindItem(TIDStringLiteral("InfoExitButtonText")));
	m_headerText = rtti_cast<TTextScreenItem>(IDaVinciGameShell::m_instance->GetCurrentGui()->FindItem(TIDStringLiteral("OldInfoHeaderText")));
	m_TextItem = rtti_cast<TLineWrappedTextScreenItem>(IDaVinciGameShell::m_instance->GetCurrentGui()->FindItem(TIDStringLiteral("InfoTriggerText")));


	if (!m_NextButton || !m_ExitButton || !m_NextButtonText || !m_ExitButtonText || !m_TextItem || !m_headerText)
		return false;




	return true;
}

void ITriggerInfo::Prop_Serialize()
{
	ITriggerBound::Prop_Serialize();
	__s_ITriggerInfoScriptDef.Prop_AddInst<IObject>("Trigger When Complete", m_triggerWhenComplete, 0)->nSlayEdPropType = 2;
	__s_ITriggerInfoScriptDef.Prop_AddInst<IObject>("Trigger When Cancelled", m_triggerWhenCancelled, 0)->nSlayEdPropType = 2;
	__s_ITriggerInfoScriptDef.Prop_AddStr("Information name base", m_InfoTextIDBase, 0)->nSlayEdPropType = 2;
}



// UNWRITTEN: void ITriggerInfo::Tick(const TGTickParams& params)
// {
//   ITriggerActivateInteraction* pis;
//   INPUT_STREAM stream;



































































































// }


void ITriggerInfo::Trigger()
{
	if (TGO::Cine_IsCutsceneRunning()) return;

	if (m_infoTextList.Length() > 1)
	{
		m_NextButton->SetVisible(true);
		m_NextButtonText->SetVisible(true);
	}
	m_fadeTime = 0.0f;

	m_InfoCounter = 0;
	m_headerText->SetText(m_infoTextList[0]);
	m_headerText->SetVisible(true);

	m_IsActive = true;
}


void ITriggerInfo::UnTrigger()
{

	m_TextItem->SetVisible(false);
	m_NextButton->SetVisible(false);
	m_ExitButton->SetVisible(false);
	m_NextButtonText->SetVisible(false);
	m_ExitButtonText->SetVisible(false);
	m_headerText->SetVisible(false);

	m_InfoCounter = 0;
	m_headerAlphaFadeAmount = -2.0f;
	m_IsActive = false;
}

void ITriggerInfo::Event_UnTouch(const TEventParams_UnTouch& params)
{
	if (TGO::GetPlayer() != params.m_pObject) return;

	UnTrigger();

}





void ITriggerInfo::PostRender(const TGRenderParams&) { }
