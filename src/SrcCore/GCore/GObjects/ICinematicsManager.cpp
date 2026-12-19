#include "ICinematicsManager.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "ICutscene.h"
#include "IMasterCamera.h"
#include "IScriptProjectile.h"
#include "CommandManager.h"
#include "DialogueEngine.h"
#include "EGInterface.h"
#include "StdDynArray.hpp"
#include "Manager_Object.h"






IMPLEMENT_SINGLETON(ICinematicsManager, IEntity)

ICinematicsManager::ICinematicsManager()
{
	managerFlags |= MANAGER_SINGLETON | 8;
	m_bPaused = false;
	m_nFadeState = FS_None;
	m_fCurrentCutsceneElapsed = -1.0f;
	m_bSkipCutsceneThisTick = false;
	m_bSkipCommandOnLastTick = false;
	m_drawScreenFilter = true;
}





bool ICinematicsManager::Init() { m_dInfo.Clear(); return IEntity::Init(); }






bool ICinematicsManager::DoesUserWantToSkip()
{
	if (IsSkipCommandOn() && !m_bSkipCommandOnLastTick)
	{
		ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
		if (pPlayer)
		{
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->FlushStream((INPUT_STREAM)pPlayer->inputId, true);
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease((INPUT_STREAM)pPlayer->inputId, GetSkipCommand(), true);


			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease((INPUT_STREAM)pPlayer->inputId, COMMAND_GAME_START, true);
			static_cast<TCommandManager*>(TCommandManager::GetSingleton())->IgnoreCommandUntilRelease((INPUT_STREAM)pPlayer->inputId, COMMAND_KICK, true);
		}

		return true;
	}

	return false;
}

bool ICinematicsManager::IsSkipCommandOn()
{
	ICharacter* pPlayer = static_cast<ICharacter*>(TGO::GetPlayer());
	if (pPlayer)
	{
		TCommandState* pState = 0;
		static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState((INPUT_STREAM)pPlayer->inputId, &pState, GetSkipCommand(), false, 0);













		if (pState && pState->m_Info.m_on)
		{
			return true;
		}
	}
	else
	{


		for (int i = 0; i < 4; i++)
		{
			if (static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetActive((INPUT_STREAM)i))
			{
				TCommandState* pState = 0;
				static_cast<TCommandManager*>(TCommandManager::GetSingleton())->GetCommandState((INPUT_STREAM)i, &pState, GetSkipCommand(), false, 0);
				if (pState && pState->m_Info.m_on)
				{
					return true;
				}
			}
		}
	}

	return false;
}







COMMAND ICinematicsManager::GetSkipCommand() { return COMMAND_SKIP_CUTSCENE; }

bool ICinematicsManager::IsCutsceneSkippable() const // NONMATCHING: retail returns the condition without narrowing it to bool again; the copy inlined into Tick matches
{
	ICutscene* pCutscene = ICutscene::GetCurrent();
	return pCutscene ? pCutscene->GetSkipMode() && pCutscene->StreamingEnabledSkip() && m_fCurrentCutsceneElapsed > 1.5f : false;

}

void ICinematicsManager::Tick(const TGTickParams& params)
{
	for (int ii = 0; ii < m_dEvent.Length(); ii++)
	{
		m_dEvent[ii].fTimeSince += params.elapsed;

		if (m_dEvent[ii].fTimeSince > 20.0f)
		{
			m_dEvent.Remove(ii);
		}
	}

	switch (m_nFadeState)
	{
	case FS_None:
		{
			if (ICutscene* pCutscene = ICutscene::GetCurrent())
			{
				m_fCurrentCutsceneElapsed += params.elapsed;

				if (IsCutsceneSkippable())
				{
					if (DoesUserWantToSkip())
					{
						if (pCutscene->FadeUponSkip())
						{
							TGO::SetPauseScreenDelayCount(10);
							m_nFadeState = FS_Out;
							m_fFadeTimeLeft = 0.5f;
						}
						else
						{
							ICutscene::SkipCutscene();


							IMasterCamera* pCamera = TGO::Interface_MasterCamera();
							if (pCamera)
								pCamera->PostCutSceneSkip();
						}
					}
				}
			}
			break;
		}

	case FS_Out:
		{
			m_fFadeTimeLeft -= params.elapsed;

			if (m_fFadeTimeLeft < 0.0f)
			{
				if (m_bSkipCutsceneThisTick)
				{
					m_nFadeState = FS_In;
					m_fFadeTimeLeft = 0.5f;
					if (ICutscene::GetCurrent())
						ICutscene::SkipCutscene();


					TGO::Interface_DialogueEngine()->SkipDialog(false);


					TGO::ScaleSFXVolume(1.0f);
					m_bSkipCutsceneThisTick = false;
				}
				else
					m_bSkipCutsceneThisTick = true;

				if (m_drawScreenFilter)
					TGORender::DrawScreenFilter(TRGBA(1.0f, 0.0f, 0.0f, 0.0f), true, false);
			}
			else
			{
				float fAlpha = (0.5f - m_fFadeTimeLeft) / 0.5f;
				if (m_drawScreenFilter)
					TGORender::DrawScreenFilter(TRGBA(fAlpha, 0.0f, 0.0f, 0.0f), true, false);
				TGO::ScaleSoundVolume(1.0f - fAlpha);
			}
		}
		break;

	case FS_In:
		{

			if (m_fFadeTimeLeft == 0.5f)
			{

				IMasterCamera* pCamera = TGO::Interface_MasterCamera();
				if (pCamera)
					pCamera->PostCutSceneSkip();
			}

			m_fFadeTimeLeft -= params.elapsed;

			if (m_fFadeTimeLeft < 0.0f)
			{
				TGO::ScaleSoundVolume(1.0f);
				m_nFadeState = FS_None;
			}
			else
			{
				float fAlpha = m_fFadeTimeLeft / 0.5f;
				if (m_drawScreenFilter)
					TGORender::DrawScreenFilter(TRGBA(fAlpha, 0.0f, 0.0f, 0.0f), true, false);
				TGO::ScaleSoundVolume(1.0f - fAlpha);
			}
		}
		break;
	}


	m_bSkipCommandOnLastTick = IsSkipCommandOn();
}

void ICinematicsManager::AddStreamedCinematic(IStreamedCinematicManager* pCine)
{
	if (!m_playingStreamedCinematics.Contains(pCine))
	{
		m_playingStreamedCinematics.Add(pCine);
	}
}

void ICinematicsManager::RemoveStreamedCinematic(IStreamedCinematicManager* pCine)
{
	m_playingStreamedCinematics.RemoveItem(pCine);
}

void ICinematicsManager::AddObject(IObject* pNew)
{
	if (!m_dInfo.Contains(pNew))
	{
		TCinematicInfo aNew;
		m_dInfo.Add(pNew, aNew);

		TCineEventInfo aEventInfo;


		aEventInfo.strDesc.Set("Start : %s", pNew->GetScriptName());



		aEventInfo.nType = TCineEventInfo::CE_Start;
		AddEvent(aEventInfo);
	}

}















void ICinematicsManager::RemoveObject(IObject* pObject)
{
	if (m_dInfo.RemoveKey(pObject))
	{
		TCineEventInfo aEventInfo;


		aEventInfo.strDesc.Set("Stop : %s", pObject->GetScriptName());



		aEventInfo.nType = TCineEventInfo::CE_Stop;
		AddEvent(aEventInfo);
	}
}

void ICinematicsManager::Event_CutsceneStart(ICutscene* pCutscene)
{
	TCineEventInfo aEventInfo;
	aEventInfo.nType = TCineEventInfo::CE_Cutscene;

	aEventInfo.strDesc.Set("Cutscene Start : %s('0x%08X')", pCutscene->GetScriptName(), pCutscene->m_instanceName.m_CRC);



	AddEvent(aEventInfo);

	for (int ii = m_dInfo.Length() - 1; ii >= 0; ii--)
	{
		m_dInfo[ii].bRunningBeforeCurrentCutscene = true;
	}


	TArray<IObject*> dObjects;
	TGO::List_GetAllObjects(dObjects);
	for (int i = dObjects.Length() - 1; i >= 0; i--)
	{
		if (dObjects[i]->IsTypeOf(IScriptProjectile::GetRTTI()))
		{

			if (static_cast<IScriptProjectile*>(dObjects[i])->DeleteIfCinematicStarts())
				TGO::Object_Delete(dObjects[i]);
		}
	}

	TArray<ICharacter*> dChar;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dChar), TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int n = 0; n < dChar.Length(); n++)
		dChar[n]->Event_CutSceneStart();

	m_fCurrentCutsceneElapsed = 0.0f;
}

void ICinematicsManager::Event_CutsceneStop(ICutscene* pCutscene)
{
	TCineEventInfo aEventInfo;
	aEventInfo.nType = TCineEventInfo::CE_Cutscene;

	aEventInfo.strDesc.Set("Cutscene Stop : %s('0x08X')", pCutscene->GetScriptName(), pCutscene->m_instanceName.m_CRC);



	AddEvent(aEventInfo);

	for (int ii = m_dUntriggerAtEndOfCutscene.Length() - 1; ii >= 0; ii--)
	{
		SendTrigger(m_dUntriggerAtEndOfCutscene[ii], true);
	}

	m_dUntriggerAtEndOfCutscene.Clear();

	TArray<ICharacter*> dChar;
	TGO::List_GetNearObject(reinterpret_cast<TArray<IObject*>&>(dChar), TProximity(), ICharacter::GetClassScriptDef(), true, (unsigned int)-1, false);
	for (int n = 0; n < dChar.Length(); n++)
		dChar[n]->Event_CutSceneStop();

	m_fCurrentCutsceneElapsed = -1.0f;
}

void ICinematicsManager::GetActiveCinematicObjects(TArray<IObject*>& dObjects)
{
	dObjects.Clear();

	for (int i = m_dInfo.Length() - 1; i >= 0; --i)
	{
		IObject* pObject;
		m_dInfo.Get(i, pObject);

		dObjects.Add(pObject);
	}
}

void ICinematicsManager::CleanupSingleton() // NONMATCHING: retail keeps the script def's address in a register across the five inlined GetSingleton calls
{
	static_cast<ICinematicsManager*>(GetSingleton())->m_dInfo.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->m_bPaused = false;
	static_cast<ICinematicsManager*>(GetSingleton())->m_dUntriggerAtEndOfCutscene.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->m_dCutscene.Clear();
	static_cast<ICinematicsManager*>(GetSingleton())->m_dEvent.Clear();
}

bool ICinematicsManager::Pause(bool bPause)
{
	bool bWasPaused = m_bPaused;
	m_bPaused = bPause;
	return bWasPaused;
}


bool ICinematicsManager::IsPaused(IObject* pObject)
{
	bool bReturn = false;
	if (m_bPaused)
	{
		TCinematicInfo aInfo;
		if (m_dInfo.Get(pObject, aInfo))
		{
			bReturn = !aInfo.bRunningBeforeCurrentCutscene;
		}
	}

	return bReturn;
}

void ICinematicsManager::AddCutsceneUntriggerItems(TArray<IObject*>& dObjects)
{
	if (TGO::Cine_IsCutsceneRunning())
	{
		m_dUntriggerAtEndOfCutscene.Add(dObjects);
	}
}

void ICinematicsManager::RegisterCutscene(ICutscene* pCutscene)
{
	m_dCutscene.Add(pCutscene);
}

bool ICinematicsManager::GetCutsceneList(TArray<ICutscene*>& dCutscene)
{
	dCutscene.Add(m_dCutscene);

	return dCutscene.Length() != 0;
}






















void ICinematicsManager::AddEvent(TCineEventInfo& aEvent)
{
	if (IStandard->base.pIF->pStaticParams)
	{
		m_dEvent.Add(aEvent);

		if (m_dEvent.Length() > 20)
		{
			m_dEvent.Remove(0, m_dEvent.Length() - 20);
		}



	}
}

void ICinematicsManager::GetEventList(const TArray<TCineEventInfo>*& pdEvent)
{
	pdEvent = &m_dEvent;
}
