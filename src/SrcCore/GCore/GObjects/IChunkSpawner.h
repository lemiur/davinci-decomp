#ifndef ICHUNKSPAWNER_H
#define ICHUNKSPAWNER_H

#include "IEntity.h"


























































// IChunkSpawner -- Deprecated; kept so that old levels still load.
class IChunkSpawner : public IEntity
{
public:
	INSTANCE_RTTI(IChunkSpawner, IEntity)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool IsDeprecated() const;
};

#endif
