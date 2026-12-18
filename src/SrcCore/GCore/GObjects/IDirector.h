#ifndef IDIRECTOR_H
#define IDIRECTOR_H

#include "IStreamedCinematicManager.h"

// Only the layout is declared so far: the item lists are a span named by comment, and the RTTI
// (recorded on line 79), the virtuals and the inline functions are not reconstructed yet.
class IDirector : public IStreamedCinematicManager
{
public:
	unsigned char unk540[0x580 - 0x540]; // m_aItemList, m_aRuntimeList, m_aRunningHash, two flags, m_dTriggerWhenDone and a flag
};

#endif
