#ifndef IRENDERDISABLER_H
#define IRENDERDISABLER_H

#include "IEntity.h"

class IRenderDisabler : public IEntity
{
public:
	static TTypeInfoPrim GetRTTI(); // Defined inline in IEnabler.h, line 44.
	bool m_enabled;
	TArray<IObject*> m_objects;
	// Virtual overrides not yet reconstructed.
};

#endif
