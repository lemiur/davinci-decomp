#include "IDaVinciSpawnPoint.h"
#include "InstanceManager.h"
#include "Main.h"
#include "TDaVinciLoadSaveInterface.h"
#include "IStreamSegment.h"
// PreFirstFrame inlines ActivateTriggers, which the unit defines after it:
// flags: -inline deferred







IMPLEMENT_INSTANCE(IDaVinciCheckpointSpawn, "IPointSpawnPlayer")

IDaVinciCheckpointSpawn::IDaVinciCheckpointSpawn()
{
	m_pStartSegment = 0;
	managerFlags |= 0x100000;
}







// UNWRITTEN: unsigned char IDaVinciCheckpointSpawn::Init()
// {
//   int i;






























// }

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

// UNWRITTEN: void IDaVinciCheckpointSpawn::SpawnPlayer(ICharacter* pPlayer)
// {







// }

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

// UNWRITTEN: IDaVinciCheckpointSpawn* FindCheckpointSpawn(int id)
// {
//   IDaVinciCheckpointSpawn* pSpawnPoint;
//   TArray dPoint;
//   int i;




















// }
