#ifndef ISTREAMEDCINEMATICMANAGER_H
#define ISTREAMEDCINEMATICMANAGER_H

#include "StdDynArray.h"

// Only the static list used by IMesh::Object_Remove is declared so far;
// the rest of this IEntity-derived class is not reconstructed yet.
class IStreamedCinematicManager
{
public:
	static TArray<int> s_dpMeshesToDelete;
};

#endif
