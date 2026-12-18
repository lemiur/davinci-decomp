#ifndef ICUTSCENE_H
#define ICUTSCENE_H

#include "IEntity.h"

class ICutscene : public IEntity
{
public:
	static bool IsCurrentSkipping();
	static bool IsCurrentFastForwarding();
	static bool s_bLastCutsceneWasSkipped;
	// Instance members and overrides not yet reconstructed.













































	ENTITY_RTTI(ICutscene, IEntity)
};

#endif
