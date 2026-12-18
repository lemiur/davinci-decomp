#include "ITipTrigger.h"
#include "InstanceManager.h"
#include "StdSimple.h"
#include "StdGlobalIDStringTable.h"
#include "EGInterface.h"
#include "IDaVinciGameShell.h"
#include "ShellGameScreen.h"
#include "ICameraControl.h"
#include "GO.h"
#include "Manager_Object.h"




IMPLEMENT_INSTANCE(ITip, "IEntity")
ITip::ITip()
	: m_time(10.0f), m_bFreezesGame(false), m_bSkippable(false),
	  m_bYellowVersion(false), m_allowWhenInDanger(false), m_EventTimer(0.0f)
{
	Sleep_Allow(false);
}







void ITip::SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&) { }


void ITip::Prop_Serialize()
{
	IObject::Prop_Serialize();

	__s_ITipScriptDef.Prop_AddStr("Tip name", m_name, 0);
	__s_ITipScriptDef.Prop_AddStr("Tip text", m_text, 0);
	__s_ITipScriptDef.Prop_AddFlt("Time to show tip", m_time, 0, 0.0f, 1000.0f);
	__s_ITipScriptDef.Prop_AddBool("Freezes Game", m_bFreezesGame, 0);
	__s_ITipScriptDef.Prop_AddBool("Skippable", m_bSkippable, 0);
	__s_ITipScriptDef.Prop_AddBool("Yellow Version", m_bYellowVersion, 0);
	__s_ITipScriptDef.Prop_AddBool("Allow When In Danger", m_allowWhenInDanger, 0);

	__s_ITipScriptDef._fl_Prop_AddGrpList("Freeze Event List", m_dTipEventList, 16, 0, __FILE__, __LINE__);
}


bool ITip::Init()
{
	if (IObject::Init() == false)
		return false;

	localization::TText localizeTest = IStandard->base.pIF->pStringTable->GetLocalText(m_text, 0); // QUIRK: the debug info records localizeTest; the original looks the tip text up and never uses the result






	return true;
}


void ITip::Tick(const TGTickParams& params)
{
	float OldTime = m_EventTimer;
	m_EventTimer += params.elapsed;

	TTipEventList* ArrayIndex = m_dTipEventList.Begin();
	TTipEventList* EndIndex = m_dTipEventList.End();

	for (; ArrayIndex != EndIndex; ArrayIndex++)
	{

		if (ArrayIndex->m_TriggerTime >= 0.0f && OldTime <= ArrayIndex->m_TriggerTime && m_EventTimer > ArrayIndex->m_TriggerTime)
		{
			if (ArrayIndex->m_pTrigger)
			{
				if (ArrayIndex->m_pTrigger->IsTypeOf(ICameraControl::GetRTTI()))
					TGO::FreezeCamera(false);
				SendTrigger(ArrayIndex->m_pTrigger, false);
			}
		}

		if (ArrayIndex->m_UnTriggerTime >= 0.0f && OldTime <= ArrayIndex->m_UnTriggerTime && m_EventTimer > ArrayIndex->m_UnTriggerTime)
		{
			if (ArrayIndex->m_pTrigger)
			{
				SendTrigger(ArrayIndex->m_pTrigger, true);
			}
		}
	}

	if (m_EventTimer > m_time)
		SetManagerFlags(managerFlags & ~0x408);
}


void ITip::Trigger()
{






	if (id == 2590713) // QUIRK: the original switches off two tip instances by their instance ids
		return;


	if (id == 2767480)
		return;

	if (m_bFreezesGame && m_dTipEventList.Length() > 0)
		SetManagerFlags(managerFlags | 0x408);

	TNewGui* gameScreen = IDaVinciGameShell::GetInstance()->GetGui(TIDStringLiteral("info_hud"));

	localization::TText localizedText = IStandard->base.pIF->pStringTable->GetLocalText(m_text, 0);
	if (localizedText.IsEmpty())
		return;

	if (gameScreen)
	{
		TDaVinciTip* pTip = rtti_cast<TDaVinciTip>(gameScreen->FindItem(TIDStringLiteral("Tip")));

		if (pTip)
		{
			if (!m_bSkippable)
				pTip->TriggerTip(m_text, m_time, m_bFreezesGame, COMMAND_INVALID, m_bYellowVersion);
			else
				pTip->TriggerTip(m_text, m_time, m_bFreezesGame, COMMAND_UI_SELECT, m_bYellowVersion);
		}
	}

	m_EventTimer = 0.0f;
}


void ITip::UnTrigger()
{
	TNewGui* gameScreen = IDaVinciGameShell::GetInstance()->GetGui(TIDStringLiteral("info_hud"));

	if (gameScreen)
	{
		TDaVinciTip* pTip = rtti_cast<TDaVinciTip>(gameScreen->FindItem(TIDStringLiteral("Tip")));

		if (pTip)
		{
			pTip->UntriggerTip();
		}
	}
}
ITip::TTipEventList::TTipEventList()
	: m_TriggerTime(-1.0f), m_UnTriggerTime(-1.0f), m_pTrigger(0)
{



}


void ITip::TTipEventList::Prop_Serialize(TScriptDef* pScriptDef)
{
	pScriptDef->Prop_AddFlt("Trigger Time", m_TriggerTime, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddFlt("UnTrigger Time", m_UnTriggerTime, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddInst("Trigger", m_pTrigger, 0);
}
