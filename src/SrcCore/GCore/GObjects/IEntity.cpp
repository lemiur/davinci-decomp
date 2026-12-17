// Line table: IEntity.h, InstanceManager.h
#include "IEntity.h"
#include "InstanceManager.h"












IMPLEMENT_INSTANCE(IEntity, "IObject")

IEntity::IEntity()
{
	pDebugRender = 0;
}

IEntity::~IEntity()
{
}
