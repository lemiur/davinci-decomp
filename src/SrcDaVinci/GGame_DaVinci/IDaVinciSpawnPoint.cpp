#include "IDaVinciSpawnPoint.h"
#include "InstanceManager.h"
#include "Main.h"
#include "TDaVinciLoadSaveInterface.h"
#include "IStreamSegment.h"
// PreFirstFrame inlines ActivateTriggers, which the unit defines after it:
// flags: -inline deferred
#include "GO.h"
#include "ICharacterDaVinci.h"
#include "EGInterface.h"
#include "GameAPIScene.h"
#include "ICutscene.h"
static int s_checkpointId[8];

IMPLEMENT_INSTANCE(IDaVinciCheckpointSpawn, "IPointSpawnPlayer")

IDaVinciCheckpointSpawn::IDaVinciCheckpointSpawn()
{
	m_pStartSegment = 0;
	managerFlags |= 0x100000;
}







bool IDaVinciCheckpointSpawn::Init() // NONMATCHING: 113/114, retail loads m_spawnIndex into t0 and copies it to a2 for the first TString; ours loads it straight into a2
{
	if (m_spawnIndex > 7 || m_spawnIndex < 0)
	{
		IStandard->base.pAbort(*TString("Checkpoint with id=%d has spawn index of %d - this value should be in the range of 0 to 7", m_spawnIndex)); // BUG: one argument for the two %d; the id is missing
		return false;
	}

	if (s_checkpointId[m_spawnIndex])
		IStandard->base.pAbort(*TString("You have at least two checkpoints (id=%d and id=%d) that share the same 'spawn index' value of %d", s_checkpointId[m_spawnIndex], id)); // BUG: no argument for the third %d (the spawn index)

	s_checkpointId[m_spawnIndex] = id;

	if (!IPointSpawnPlayer::Init())
		return false;

	if (!m_pStartSegment && m_tieToSegment)
	{
		m_pStartSegment = m_tieToSegment;
	}

	for (int i = m_triggers.Length() - 1; i >= 0; i--)
	{
		if (rtti_cast<ICutscene>(m_triggers[i]))
		{
			m_dInitialTrigger.InsertAtIndex(0, m_triggers[i]);
			m_triggers.Remove(i);
		}
	}

	m_fontTimer = 0.0f;

	return true;
}

void IDaVinciCheckpointSpawn::Trigger()
{
	if (TManager_DaVinci::m_level == LEVEL_M06 && (m_spawnIndex == 1 || m_spawnIndex == 2))
		return;

	TDaVinciLoadSaveInterface::m_pInstance->SaveCheckpoint(m_spawnIndex, false);
	m_fontTimer = 3.0f;
}

void IDaVinciCheckpointSpawn::PreFirstFrame()
{
	if (m_execTriggers)
	{
		ActivateTriggers();
	}

	IPointSpawnPlayer::PreFirstFrame();
}

void IDaVinciCheckpointSpawn::SpawnPlayer(ICharacter* pPlayer)
{
	if (m_pStartSegment)
		IStandard->base.pIF->pRes->Segment_AssignInitialSegment(m_pStartSegment->m_sequentialIndex);

	if (m_pStartSegment)
		static_cast<ICharacterDaVinci*>(pPlayer)->m_initialSegment = m_pStartSegment->m_sequentialIndex;

	IPointSpawnPlayer::SpawnPlayer(pPlayer);
}

void IDaVinciCheckpointSpawn::Prop_Serialize()
{
	IPointSpawnPlayer::Prop_Serialize();
	__s_IDaVinciCheckpointSpawnScriptDef.Prop_AddInstList("Spawn Triggers", m_triggers, 16, 0);
	__s_IDaVinciCheckpointSpawnScriptDef.Prop_AddInst("Streaming segment to start in", m_pStartSegment, 0);
}

void IDaVinciCheckpointSpawn::ActivateTriggers()
{
	for (int i = 0; i < m_triggers.Length(); i++)
		SendTrigger(m_triggers[i], false);
}

// UNWRITTEN: void IDaVinciCheckpointSpawn::PostRender(const TGRenderParams&)
// {
//   TNewGui* infoScreen;
//   float alpha;
//   TText text;
//   int xCordinate;





















// }

IDaVinciCheckpointSpawn* FindCheckpointSpawn(int id)
{
	IDaVinciCheckpointSpawn* pSpawnPoint = 0;

	if (id > -1)
	{
		TArray<IObject*> dPoint;

		TGO::List_GetNearObject(dPoint, TProximity(), &__s_IDaVinciCheckpointSpawnScriptDef, true, -1, false);


		if (dPoint.Length())

			for (int i = 0; i < dPoint.Length(); i++)
			{
				if (static_cast<IDaVinciCheckpointSpawn*>(dPoint[i])->m_spawnIndex == id)
				{
					pSpawnPoint = static_cast<IDaVinciCheckpointSpawn*>(dPoint[i]);
					break;
				}
			}
	}


	return pSpawnPoint;
}
