#ifndef ICAMERAMOD_H
#define ICAMERAMOD_H

#include "IEntity.h"

class ICameraMod : public IEntity
{
public:
	static void Event_SceneShutdown();

	// Camera state and the remaining methods are not yet declared.
};

#endif
