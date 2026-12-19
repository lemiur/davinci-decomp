#include "IPoint.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "TGCoreInterface.h"

// flags: -inline auto,level=8,bottomup
// CreateDefaultInstance at 005b7680 calls the spawn constructor, which inlines IPoint at 005b6ef0.




















IMPLEMENT_INSTANCE(IPoint, "IEntity")


IPoint::IPoint()
{
	m_bShowDirection = false;
}
IPoint::~IPoint()
{
}













void IPoint::Prop_Serialize()
{
	__s_IPointScriptDef.Prop_AddBool("Use Direction", m_bShowDirection, 0)->SetHelpText("Show the Z Axis.")->nSlayEdPropType = 2; // Help text from SHH, stripped in release.

	IObject::Prop_Serialize();
}








IMPLEMENT_INSTANCE(IPointWarp, "IPoint")

IPointWarp::IPointWarp()
{
	m_index = -1;
}
IPointWarp::~IPointWarp()
{
}









void IPointWarp::Prop_Serialize()
{
	IPoint::Prop_Serialize();

	__s_IPointWarpScriptDef.Prop_AddStr("Description", m_desc, 0);
	__s_IPointWarpScriptDef.Prop_AddInt("Index", m_index, 0, -1, 10000);
}















































































































































IMPLEMENT_OBJECT(IPointSpawnPlayer, IPoint)


IPointSpawnPlayer::IPointSpawnPlayer()
{
	weight = 1.0f;
	m_execTriggers = false;
	m_spawnIndex = 0;
	m_pPlayerDeathTrigger = 0;
	m_pPlayer = 0;
	m_bPutItemsAway = false;
	m_execTriggers = StrICmp("Wrath", TGO::Interface_GetGameName()) == 0;
}
IPointSpawnPlayer::~IPointSpawnPlayer()
{
}

// bool IPointSpawnPlayer::Init() // NONMATCHING: needs IPickup inheritance through IMesh in IPickup.h and IMesh.h
// {
// 	if (!IPoint::Init())
// 		return false;

// 	TMatrix4 dst = Mtx_GetWorld();







// 	for (int i = 0; i < m_dItems.Length(); ++i)
// 	{
// 		IObject* pObject;



// 		pObject = m_dItems[i].m_optionalEntityID ? TGCoreInterface::GetGCoreInterface()->SpawnEntityIDPickup(m_dItems[i].m_optionalEntityID) : TGO::Object_Spawn(m_dItems[i].m_pickupID, 0, m4Identity);
// 		if (pObject)
// 			pObject->Ghost();
// 	}

// 	Mtx_SetWorld(dst);

// 	if (Ghosted())
// 		UnGhost();
// 	return true;
// }

void IPointSpawnPlayer::PreFirstFrame()
{
	if (m_execTriggers)
	{

		for (int i = 0; i < m_dInitialTrigger.Length(); ++i)
		{
			if (m_dInitialTrigger[i])
				SendTrigger(m_dInitialTrigger[i]);
		}
	}
}
void IPointSpawnPlayer::SpawnPlayer(ICharacter* pPlayer)
{
	m_pPlayer = pPlayer;
	m_execTriggers = true;

	pPlayer->Teleport(Mtx_GetWorld(), true, true, false, false, true);
	pPlayer->m_pPointSpawnPlayer = this;
	pPlayer->m_pTriggerWhenDead = m_pPlayerDeathTrigger;
}
















void IPointSpawnPlayer::Prop_Serialize()
{
	IPoint::Prop_Serialize();

	__s_IPointSpawnPlayerScriptDef.Prop_AddBool("Put Items Away", m_bPutItemsAway, 0);

	__s_IPointSpawnPlayerScriptDef.Prop_AddFlt("Weight", weight, 0, 0.0f, 1.0f);
	__s_IPointSpawnPlayerScriptDef.Prop_AddInst("Death Trigger", m_pPlayerDeathTrigger, 0);

	__s_IPointSpawnPlayerScriptDef.Prop_AddInstList("Initially trigger objects", m_dInitialTrigger, 256, 0);

	__s_IPointSpawnPlayerScriptDef._fl_Prop_AddGrpList("Inventory Items", m_dItems, 10, 0, __FILE__, __LINE__);
	__s_IPointSpawnPlayerScriptDef.Prop_AddInt("Spawn index", m_spawnIndex, 0, 0, 100);
	__s_IPointSpawnPlayerScriptDef.Prop_AddInstList("Placed Inventory Items", m_dStartingPickups, 10, 0);
}
