#ifndef IRENDERDISABLER_H
#define IRENDERDISABLER_H

#include "IEntity.h"

class IRenderDisabler : public IEntity
{
public:
	bool m_enabled;
	TArray<IObject*> m_objects;
	// Virtual overrides not yet reconstructed.
};

#endif
