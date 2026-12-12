#include "IPoint.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "TGCoreInterface.h"























IMPLEMENT_INSTANCE(IPoint, "IEntity")


IPoint::IPoint()
{
	m_bShowDirection = false;
}
IPoint::~IPoint() // NONMATCHING: needs out-of-line IEntity::~IEntity in IEntity.cpp
{
}













void IPoint::Prop_Serialize() // NONMATCHING: editor property type assignment saves an extra register
{
	__s_IPointScriptDef.Prop_AddBool("Use Direction", m_bShowDirection, 0)->nSlayEdPropType = 2;

	IObject::Prop_Serialize();
}








IMPLEMENT_INSTANCE(IPointWarp, "IPoint")

IPointWarp::IPointWarp()
{
	m_index = -1;
}
IPointWarp::~IPointWarp() // NONMATCHING: needs out-of-line IEntity::~IEntity in IEntity.cpp
{
}









void IPointWarp::Prop_Serialize() // NONMATCHING: inherits the editor property type register difference in IPoint
{
	IPoint::Prop_Serialize();

	__s_IPointWarpScriptDef.Prop_AddStr("Description", m_desc, 0);
	__s_IPointWarpScriptDef.Prop_AddInt("Index", m_index, 0, -1, 10000);
}















































































































































IMPLEMENT_OBJECT(IPointSpawnPlayer, IPoint)


// UNWRITTEN: IPointSpawnPlayer::IPointSpawnPlayer()
// {







// }
// UNWRITTEN: IPointSpawnPlayer::~IPointSpawnPlayer()
// {
// }

// UNWRITTEN: unsigned char IPointSpawnPlayer::Init()
// {
//   TMatrix4 dst;
//   int i;
//   IObject* pObject;
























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
















// UNWRITTEN: void IPointSpawnPlayer::Prop_Serialize()
// {












// }
