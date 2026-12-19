#ifndef GMCHARMESH_H
#define GMCHARMESH_H
#include "GMMesh.h"

class TCharAnimState;
class TGMBoneGroup;



// TGMCharMesh -- A character's mesh: a game mesh with an animation state and bone groups.
class TGMCharMesh : public TGMMesh
{
public:

	PROPERTY_RTTI(TGMCharMesh, TGMMesh)
	TGMCharMesh();
	virtual ~TGMCharMesh();
	virtual TVector GetMeshOrigin();
	virtual bool Load(TGMMeshSpec& specIn, bool instanceVerts, bool mustBeSkinned, bool bLockResourcesOnly);

	TCharAnimState* m_pAnimState;
	TArray<TGMBoneGroup*>* m_pBoneGroups; // the element type is not recorded
};

#endif
