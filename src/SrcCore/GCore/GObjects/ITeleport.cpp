#include "ITeleport.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "IPoint.h"
#include "PathNode.h"
#include "EGInterface.h"
#include "GameExec.h"
#include "stdcollision.h"
#include "StdAssert.h"












IMPLEMENT_INSTANCE(ITeleportTarget, "IEntity")


ITeleportTarget::ITeleportTarget()
{
	managerFlags |= 8;

	m_affectRotation = true;
	m_teleportCamera = true;
	m_triggeredCount = 0;
	m_pCharacter = 0;
	m_bSnapToGround = true;
	m_bResetSequence = true;
}
ITeleportTarget::~ITeleportTarget()
{
}
bool ITeleportTarget::Init()
{
	TMatrix4 m(Mtx_GetWorld());
	m.ry.Set(0.0f, 1.0f, 0.0f);

	m.rz.y = 0.0f;
	if (!m.rz.Normalize())
		m.rz.Set(0.0f, 0.0f, 1.0f);
	m.rx = Cross(m.ry, m.rz);
	Mtx_SetWorld(m);

	if (m_pCharacter && !rtti_cast<ICharacter>(m_pCharacter) && !rtti_cast<IPointSpawnPlayer>(m_pCharacter))
	{
		Warning(WARNING_LevelDesign, TString("ITeleportTarget (%d) not linked to character or spawn point.", GetID()));
		return false;
	}

	return IEntity::Init();
}
void ITeleportTarget::Trigger()
{
	m_triggeredCount++;

	ICharacter* pCharacter = GetCharacter();
	if (!pCharacter)
		return;

	if (pCharacter->m_fPlayingCinematic)
		pCharacter->m_fTeleportedDuringCinematic = true;
	TeleportCharacter(pCharacter, m_bResetSequence);
}

void ITeleportTarget::TeleportCharacter(ICharacter* pCharacter, bool bResetSequence)
{
	TMatrix4 m(Mtx_GetWorld());
	bool bOnGround = false;

	if (m_bSnapToGround)
	{
		TCollision col;
		if (TPathSystem::DetectPoint(&col, m.rl, m.rl - TVector(0.0f, 200.0f, 0.0f), g_pGInterface->Collision(), 0, TGO::TestCollision_IsDynamicallyWalkable, false))
		{
			bOnGround = true;
			m.rl = col.point;
		}
	}

	if (!pCharacter->Disabled())
	{
		pCharacter->SetVelocity(TVector(0.0f, 0.0f, 0.0f));

		pCharacter->Teleport(m, m_affectRotation, m_teleportCamera, bResetSequence, bOnGround, true);
	}
}

void ITeleportTarget::Prop_Serialize()
{
	IObject::Prop_Serialize();

	__s_ITeleportTargetScriptDef.Prop_AddBool("Affect rotation?", m_affectRotation, 0);
	__s_ITeleportTargetScriptDef.Prop_AddBool("Teleport camera?", m_teleportCamera, 0);
	__s_ITeleportTargetScriptDef.Prop_AddInst("Character", m_pCharacter, 0);
	__s_ITeleportTargetScriptDef.Prop_AddBool("Snap To Ground?", m_bSnapToGround, 0);
	__s_ITeleportTargetScriptDef.Prop_AddBool("Reset Sequence?", m_bResetSequence, 0);
}










ICharacter* ITeleportTarget::GetCharacter() const
{
	ICharacter* pCharacter = 0;
	if (IPointSpawnPlayer* pSpawnPlayer = rtti_cast<IPointSpawnPlayer>(m_pCharacter))
		pCharacter = pSpawnPlayer->GetPlayer();

	if (!pCharacter)
		pCharacter = static_cast<ICharacter*>(m_pCharacter ? m_pCharacter : TGO::GetPlayer());


	return pCharacter;
}
