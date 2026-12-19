#include "IGroupEntity.h"
#include "InstanceManager.h"
IMPLEMENT_INSTANCE(IGroupEntity, "IEntity")

IGroupEntity::IGroupEntity() : m_bPositionDirty(false)
{
}

IGroupEntity::~IGroupEntity()
{
}

void IGroupEntity::UpdateLastPosition()
{
	m_tmLastPosition = Mtx_GetWorld();
	m_bPositionDirty = false;
}

void IGroupEntity::Tick_PreProcess()
{
	if (Mtx_GetWorld() != m_tmLastPosition)
	{
		m_bPositionDirty = true;

		// How far the group moved since the last tick, and in which direction.
		m_vMovement = Mtx_GetWorld().rl - m_tmLastPosition.rl;
		m_vMovementNorm = m_vMovement;
		m_vMovementNorm.Normalize();
	}
	else
		m_bPositionDirty = false;
}

void IGroupEntity::Tick_PostProcess()
{
	if (m_bPositionDirty)
	{
		m_tmLastPosition = Mtx_GetWorld();
		m_bPositionDirty = false;
	}
}
