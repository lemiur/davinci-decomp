#include "ICutscene.h"
#include "InstanceManager.h"
#include "GO.h"
#include "AI.h"
#include "CharacterInventory.h"
#include "CommandManager.h"
#include "DialogueEngine.h"
#include "ICharacter.h"
#include "ICinematicsManager.h"
#include "IDirector.h"
#include "IEventDialogue.h"
#include "ILetterBox.h"
#include "IMapTrigger.h"
#include "IMasterCamera.h"
#include "IPickup.h"
#include "IStreamSegment.h"
#include "TFlowControl.h"
#include "TGCoreInterface.h"
#include "EGInterface.h"
#include "StdGlobalParams.h"
#include "input.h"
#include "GameExec.h"
#include "StdAssert.h"

char* s_dSkipModeDesc[] =
{
	"None",
	"Load Level",
	"(Obsolete)",
	"(Obsolete)",
	"Abort",
	"Elapse Director",
	0
};

char* s_dPlayerItemFadeMode[] =
{
	"No Change",
	"Instant Fade",
	"Normal Fade",
	"Put Item Away",
	"Put Item Away Instantly",
	0
};

// The flag and skip-mode names are inferred from what they do. Warning and Log compile to nothing in this build,
// so their messages are not in retail; their wording follows the sister game.
enum { CUTSCENE_HIDE_HUD = 0x1, CUTSCENE_USE_LETTERBOX = 0x2 };
enum { CUTSCENE_SKIP_FAST_FORWARD = 3 };


IMPLEMENT_INSTANCE(ICutscene, "IEntity")

ICutscene* ICutscene::s_pCurrent;
bool ICutscene::s_bLastCutsceneWasSkipped;
bool ICutscene::s_bAllowCombat;
int ICutscene::m_lockCount;
int ICutscene::m_cutsceneSkipCount;







// Makes pNew the current cutscene, stopping the one it replaces.
inline void ICutscene::SetCurrent(ICutscene* pNew)
{
	if (s_pCurrent)
	{
		ICutscene* pOld = s_pCurrent;
		s_pCurrent = 0;
		pOld->DoStop();
	}

	s_pCurrent = pNew;
}








bool ICutscene::IsCurrentSkipping()
{
	bool bSkipping = false;

	if (s_pCurrent)
	{
		bSkipping = s_pCurrent->m_nState == CUTSCENE_SKIPPING;
	}

	return bSkipping;
}

bool ICutscene::IsCurrentFastForwarding()
{
	bool bFastForwarding = false;

	if (s_pCurrent)
	{
		if (s_pCurrent->m_nState == CUTSCENE_SKIPPING)
			bFastForwarding = IStandard->base.pIF->pDynamicParams->ffAllCinematics || s_pCurrent->m_nSkipMode == CUTSCENE_SKIP_FAST_FORWARD;
	}

	return bFastForwarding;
}

unsigned int ICutscene::GetCurrentSkipMode()
{
	unsigned int nSkipMode = 0;

	if (s_pCurrent)
	{
		if (s_pCurrent->m_nState == CUTSCENE_SKIPPING)
			nSkipMode = s_pCurrent->m_nSkipMode;
	}

	return nSkipMode;
}

void ICutscene::SkipCutscene()
{
	if (s_pCurrent && s_pCurrent->m_nState == CUTSCENE_PLAYING)
	{
		s_pCurrent->DoSkip();
	}
}



ICutscene::ICutscene() : m_UseVerticalLetterbox(false)
{

	m_playerItemFadeMode = 2;

	m_nState = CUTSCENE_STOPPED;
	m_fElapsed = 0.0f;
	m_fLetterBoxOpenTime = 0.5f;
	m_fLetterBoxCloseTime = 0.0f;
	m_fLetterBoxClosePercentage = 0.166f;
	m_bStopWhenTriggered = false;
	m_aFlags = CUTSCENE_HIDE_HUD | CUTSCENE_USE_LETTERBOX;

	m_nSkipMode = 4;
	m_bFadeUponSkip = true;
	m_pMapIndexer = 0;
	m_pSetupObject = 0;
	m_strSetupSequence.Set("");

	m_pAllowSkipWhenSegmentIsLoaded = 0;

	managerFlags = 8;

	m_bRestoreHeldItem = true;

	m_bDelayStop = false;
	m_nTicksUntilStop = 0;

	m_fOldFlowControl = 0.0f;

	m_pCharWithItemForPlayer = 0;

	m_bAllowCombat = false;


	m_bCanSleep = false;
}

ICutscene::~ICutscene()
{
	if (m_nState != CUTSCENE_STOPPED)
	{
		if (s_pCurrent == this)
			s_pCurrent = 0;
	}
}

void ICutscene::Prop_Serialize()
{
	IObject::Prop_Serialize();
	// The help texts are SHH's; SetHelpText drops them in release.
	GetScriptDef()->_fl_Prop_AddFlg_Begin("CutScene Flags", m_aFlags, 0, "ICutscene.cpp", __LINE__);
	GetScriptDef()->Prop_AddFlgBit("Hide HUD", m_aFlags, 0, CUTSCENE_HIDE_HUD);
	GetScriptDef()->Prop_AddFlgBit("Activate Letterbox", m_aFlags, 0, CUTSCENE_USE_LETTERBOX);
	GetScriptDef()->Prop_AddFlg_End();
	GetScriptDef()->Prop_AddFlt("Letterbox slide time", m_fLetterBoxOpenTime, 0, 0.0f, 1e38f)->SetHelpText("The number of seconds to take opening the letterbox.");
	GetScriptDef()->Prop_AddFlt("Letterbox close time", m_fLetterBoxCloseTime, 0, 0.0f, 1e38f)->SetHelpText("The number of seconds to take closing the letterbox.");
	GetScriptDef()->Prop_AddFlt("Letterbox Closed Screen Percentage", m_fLetterBoxClosePercentage, 0, 0.0f, 1e38f)->SetHelpText("The percentage of screen height each half of the letterbox will take up.");
	GetScriptDef()->Prop_AddBool("Vertical Letterbox", m_UseVerticalLetterbox, 0);

	GetScriptDef()->Prop_AddDrp("Skip Mode", m_nSkipMode, 0, s_dSkipModeDesc)->SetHelpText("What mechanism to use to skip this cutscene.")->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddBool("Fade Upon Skip", m_bFadeUponSkip, 0)->SetHelpText("If TRUE, the screen will fade in and out upon skipping this cutscene.");

	GetScriptDef()->Prop_AddInst("Only skip when segment is loaded", m_pAllowSkipWhenSegmentIsLoaded, 0)->SetHelpText("Some cinematics should only be able to skip when a certain segment is loaded, else the player will see undesirables.  Point this to a required-load segment, and the user won't be able to skip until it is loaded");

	GetScriptDef()->Prop_AddDrp("Fade Player Held Item", m_playerItemFadeMode, 0, s_dPlayerItemFadeMode)->SetHelpText("How to deal with any items in buffy's hand during cinematic.");




	GetScriptDef()->Prop_AddInst("Map Trigger", m_pMapIndexer, 0)->SetHelpText("The IMapTrigger entity to trigger when this cutscene is skipped.")->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddInst("Setup Object", m_pSetupObject, 0)->SetHelpText("The instance to send a cinematic trigger to when this cutscene is skipped.")->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddStr("Setup Sequence", m_strSetupSequence, 0)->SetHelpText("The name of the sequence to start on the Setup Object.");
	GetScriptDef()->Prop_AddInstList("Trigger Upon Skip", m_dTriggerUponSkip, 16, 0)->SetHelpText("These items will be immediately triggered at the start of cutscene skipping.")->nSlayEdPropType = 2;
	GetScriptDef()->Prop_AddBool("Stop if Triggered", m_bStopWhenTriggered, 0)->SetHelpText("When this property is true, a trigger event will stop this cutscene if it is running.");

	GetScriptDef()->Prop_AddInst("Character With Item For Player", m_pCharWithItemForPlayer, 0)->SetHelpText("For Buffy to fix some bad cinematics.")->nSlayEdPropType = 2;

	GetScriptDef()->Prop_AddBool("Allow Combat?", m_bAllowCombat, 0)->SetHelpText("If TRUE, ai combat continues.");
}

























bool ICutscene::Init()
{



	if (!m_pMapIndexer && m_nSkipMode == 1) // Load Level
	{
		for (int i = m_dTriggerUponSkip.Length() - 1; i >= 0; --i)
		{
			IMapIndexer* pIndexer = rtti_cast<IMapIndexer>(m_dTriggerUponSkip[i]);
			if (pIndexer)
			{
				Log(TString("ICutscene(%d) : Moving map trigger from trigger list to my 'Map Trigger' property.", GetID()));

				m_pMapIndexer = pIndexer;
				m_dTriggerUponSkip.Remove(i);
				break;
			}
		}
	}

	if (IEntity::Init())
	{
		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->RegisterCutscene(this);

		return true;
	}

	return false;
}

void ICutscene::Tick(const TGTickParams& params)
{
	if (m_nTicksUntilStop > 0)
	{
		--m_nTicksUntilStop;

		if (m_nTicksUntilStop == 0)
		{
			m_bDelayStop = false;
			DoStop();
		}
	}

	if (m_nState == CUTSCENE_PLAYING) // QUIRK: retail tests for playing (row 283) and does nothing for it, as SHH does
	{



	}
	else if (m_nState == CUTSCENE_SKIPPING)
	{
		if (m_nSkipMode == 4) // Abort
		{
			if (--m_nTicksUntilStop <= 0)
			{
				DoStop();
			}
		}
	}
}


static inline bool L_PlayIfPlayerIsDead(IObject* pObject)
{
	IDirector* pDirector = rtti_cast<IDirector>(pObject);
	if (pDirector)
		return pDirector->PlayIfPlayerIsDead();
	return true;
}

void ICutscene::Trigger()
{
	if (TGO::GetPlayer() && TGO::GetPlayer()->m_health.current <= 0.0f)
	{
		if (!L_PlayIfPlayerIsDead(m_pPassthroughTrigger))
			return;
		for (int i = 0; i < m_dPassthroughTrigger.Length(); ++i)
			if (!L_PlayIfPlayerIsDead(m_dPassthroughTrigger[i]))
				return;
	}
	switch (m_nState)
	{
	case CUTSCENE_STOPPED:

		DoStart();
		break;

	case CUTSCENE_PLAYING:
	case CUTSCENE_SKIPPING:

		if (m_bStopWhenTriggered)
		{
			DoStop();
		}
		break;
	}
}

bool ICutscene::StreamingEnabledSkip()
{

	if (m_pAllowSkipWhenSegmentIsLoaded) return m_pAllowSkipWhenSegmentIsLoaded->IsLoaded();

	return true;
}

void ICutscene::UnTrigger()
{
	ICharacter* pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());
	pPlayer->m_cutSceneUnTriggered = true;
	switch (m_nState)
	{
	case CUTSCENE_PLAYING:
	case CUTSCENE_SKIPPING:
		{
			DoStop();
			break;
		}
	}
}

void ICutscene::DoStart()
{
	if (TGO::PlayCinematics())
	{
		s_bAllowCombat = m_bAllowCombat;

		s_bLastCutsceneWasSkipped = false;

		SetCurrent(this);

		if (m_aFlags & CUTSCENE_HIDE_HUD)
		{
			TGO::EnableHUD(false);
		}

		if (m_aFlags & CUTSCENE_USE_LETTERBOX)
		{
			static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(true, m_fLetterBoxCloseTime, m_fLetterBoxClosePercentage, m_UseVerticalLetterbox);
		}

		TArray<IObject*> players;
		TGCoreInterface::GetGCoreInterface()->Query_Players(players);
		for (int i = 0; i < players.Length(); ++i)
		{
			if (ICharacter* pCharacter = rtti_cast<ICharacter>(players[i]))
			{
				static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream((INPUT_STREAM)pCharacter->inputId, true, true, "ICutscene::DoStart");

				if (pCharacter->IsCategory(26, 27))
					pCharacter->Phys_RemoveController();
			}
		}
		++m_lockCount;

		m_nState = CUTSCENE_PLAYING;

		static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Event_CutsceneStart(this);

		m_fElapsed = 0.0f;

		UpdateHeldItem(true);
	}

}

void ICutscene::DoStop()
{
	if (m_bDelayStop && m_nTicksUntilStop == 0)
	{
		m_nTicksUntilStop = 2;
		return;
	}

	s_bAllowCombat = false;

	unsigned int nSkipMode = m_nSkipMode;
	if (IStandard->base.pIF->pDynamicParams->ffAllCinematics)
		nSkipMode = CUTSCENE_SKIP_FAST_FORWARD;

	if (m_nState == CUTSCENE_SKIPPING)
	{
		switch (nSkipMode)
		{
		case CUTSCENE_SKIP_FAST_FORWARD:

			TGO::TimeScalePop(0);
			TFlowControl::s_flowThrottleFactor = m_fOldFlowControl;
			break;
		}
	}


	if (m_aFlags & CUTSCENE_HIDE_HUD)
	{
		TGO::EnableHUD(true);
	}

	if (m_aFlags & CUTSCENE_USE_LETTERBOX)
	{
		static_cast<ILetterBox*>(ILetterBox::GetSingleton())->Activate(false, m_fLetterBoxOpenTime, 0.166f, false);
	}

	if (TCommandManager::GetSingleton())
	{
		while (m_lockCount)
		{
			TArray<IObject*> players;
			TGCoreInterface::GetGCoreInterface()->Query_Players(players);
			for (int i = 0; i < players.Length(); ++i)
			{
				if (ICharacter* pCharacter = rtti_cast<ICharacter>(players[i]))
				{
					static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream((INPUT_STREAM)pCharacter->inputId, true);
					static_cast<TCommandManager*>(TCommandManager::GetSingleton())->LockInputStream((INPUT_STREAM)pCharacter->inputId, false, true, "ICutscene::DoStop");
				}
			}
			--m_lockCount;
		}
	}

	m_nState = CUTSCENE_STOPPED;

	s_pCurrent = 0;

	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Event_CutsceneStop(this);

	UpdateHeldItem(false);


	if (m_pCharWithItemForPlayer)
	{
		ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());

		IPickup* pItem = m_pCharWithItemForPlayer->ai->GetGiveItem(true);
		if (pItem)
		{
			m_pCharWithItemForPlayer->Inventory()->Drop(pItem);
			pItem->BeOwned(0);
			pPlayer->Inventory()->Grab(pItem, true);
		}
	}


	g_pGInterface->pInput->UnBlockAllDevices();
}


void ICutscene::UpdateHeldItem(bool bFadeDown)
{
	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());

	if (!pPlayer)
		return;

	IPickup* pHeldItem = pPlayer ? pPlayer->Inventory()->HeldItem() : 0;

	if (pHeldItem && pHeldItem->AccessoryType() != ACC_NOTACCESSORY)
	{
		pPlayer->Inventory()->Wear(pHeldItem, true);
		return;
	}

	if (m_playerItemFadeMode == 0)
		return;

	if (!bFadeDown)
		pPlayer->Inventory()->FadeControlled(false);

	if (pPlayer && pHeldItem)
	{
		if (!m_bRestoreHeldItem && !bFadeDown)
		{
			if (!pHeldItem->CanPack(pPlayer))
			{
				pPlayer->Inventory()->SetSpecialHeldItem(pHeldItem);
				pPlayer->Inventory()->Drop(pHeldItem);
				pHeldItem->Ghost();
				pHeldItem->SetOwner(0);
			}
			else
				pPlayer->Inventory()->ToggleHeld(true);
			return;
		}

		switch (m_playerItemFadeMode)
		{
		case 2: // Normal Fade
			if (bFadeDown)
			{
				pPlayer->Inventory()->FadeControlled(true);
				pHeldItem->FadeDown(1.8f);
			}
			else
			{
				pHeldItem->FadeUp(1.0f, 0);
			}
			break;
		case 1: // Instant Fade
			if (bFadeDown)
			{
				pPlayer->Inventory()->FadeControlled(true);
				pHeldItem->FadeDown(-1.0f);
			}
			else
			{
				pHeldItem->FadeUp(-1.0f, 0);
			}
			break;
		case 3: // Put Item Away
		case 4: // Put Item Away Instantly
			if (!pHeldItem->CanPack(pPlayer))
			{
				Warning(WARNING_Programming, TString("Item %s was supposed to be packed but player is holding an unpackable item - fading instead.", pHeldItem->GetScriptName()));
				if (bFadeDown)
				{
					pPlayer->Inventory()->FadeControlled(true);
					if (m_playerItemFadeMode == 4)
						pHeldItem->FadeDown(-1.0f);
					else
						pHeldItem->FadeDown(1.8f);
				}
				else
				{
					pPlayer->Inventory()->FadeControlled(false);
					if (m_playerItemFadeMode == 4)
						pHeldItem->FadeUp(-1.0f, 0);
					else
						pHeldItem->FadeUp(1.0f, 0);
				}
			}
			else if (bFadeDown)
			{
				Log(TString("ICutScene was set to pack item %s, so it will not be restored to player's hand.", pHeldItem->GetScriptName()));
				pPlayer->Inventory()->ToggleHeld(m_playerItemFadeMode == 4);
			}
			break;
		}
	}
}

void ICutscene::UpdateAfterInventorySerialization()
{
	if (s_pCurrent)
		s_pCurrent->UpdateHeldItem(true);
}

void ICutscene::HaltCinematics()
{




	TArraySorted<TCinematicInfo, IObject*> dInfo;
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetCinematicsInfo(dInfo);
	for (int ii = dInfo.Length() - 1; ii >= 0; --ii)
	{
		IObject* pObject;
		TCinematicInfo aInfo = dInfo.Get(ii, pObject);
		if (!aInfo.bRunningBeforeCurrentCutscene && pObject->Cine_GetState() != CINESTATE_DIRECTOR_PLAYING)
		{
			pObject->Cine_Play(CINESTATE_STOP, false);
		}
	}
}

void ICutscene::DoSkip()
{

	s_bLastCutsceneWasSkipped = true;

	IMasterCamera* pCamera = TGO::Interface_MasterCamera();
	if (pCamera)
		pCamera->PreCutSceneSkip();

	unsigned int nSkipMode = m_nSkipMode;
	if (IStandard->base.pIF->pDynamicParams->ffAllCinematics)
		nSkipMode = CUTSCENE_SKIP_FAST_FORWARD;

	if (nSkipMode == 0)
		return;

	++m_cutsceneSkipCount;


	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Pause(false);

	m_nState = CUTSCENE_SKIPPING;

	TArray<IObject*> dDialogue;
	TGO::List_GetNearObject(dDialogue, TProximity(), IEventDialogue::GetClassScriptDef(), false, (unsigned int)-1, false);
	for (int i = 0; i < dDialogue.Length(); ++i)
		SendTrigger(dDialogue[i], true);

	for (int i = m_dTriggerUponSkip.Length() - 1; i >= 0; --i)
	{
		SendTrigger(m_dTriggerUponSkip[i], false);
	}

	switch (nSkipMode)
	{
	case 4: // Abort


		TGO::Interface_DialogueEngine()->SkipDialog(false);

		HaltCinematics();
		m_nTicksUntilStop = 1;
		break;


	case CUTSCENE_SKIP_FAST_FORWARD:

		m_fOldFlowControl = TFlowControl::s_flowThrottleFactor;

		TFlowControl::s_flowThrottleFactor = 0.0f;
		break;


	case 2:

		if (m_pSetupObject)
		{
			HaltCinematics();

			IObject::GlobalSendTrigger(m_pSetupObject, false, this, true, &m_strSetupSequence, false);

			DoStop();
		}
		else
		{
			Warning(WARNING_LevelDesign, TString("ICutscene(%d) : The Setup Object property is blank.", GetID()));
		}
		break;


	case 1: // Load Level

		if (m_pMapIndexer)
		{
			HaltCinematics();
			DoStop();




			m_pMapIndexer->Trigger();
		}
		else
		{
			Warning(WARNING_LevelDesign, TString("ICutscene(%d) : The Map Trigger property is blank.", GetID()));
		}
		break;


	case 5: // Elapse Director
		{
			TArraySorted<TCinematicInfo, IObject*> dInfo;
			static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->GetCinematicsInfo(dInfo);











			m_bDelayStop = true;

			for (int i = 0; i < dInfo.Length(); ++i)
			{
				IObject* pObject;
				IDirector* pDirector;
				TCinematicInfo aInfo = dInfo.Get(i, pObject);
				if (!aInfo.bRunningBeforeCurrentCutscene && (pDirector = rtti_cast<IDirector>(pObject)) != 0)
					pDirector->ElapseToEnd();
			}


			if (dInfo.Length() == 0)
			{
				DoStop();
			}


			TGO::Interface_DialogueEngine()->SkipDialog(true);
		}
		break;
	}



	if (pCamera)
		pCamera->PostCutSceneSkip();

	--m_cutsceneSkipCount;
}

void ICutscene::Pause()
{
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Pause(true);
}

void ICutscene::UnPause()
{
	static_cast<ICinematicsManager*>(ICinematicsManager::GetSingleton())->Pause(false);
}
