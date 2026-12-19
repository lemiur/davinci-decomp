#include "GMCharMesh.h"
#include "StdSimple.h"
#include "EGInterface.h"
#include "SceneMeshModelInstance.h"



























TGMCharMesh::TGMCharMesh()
{
	m_acceptDefaultGin = true;

	m_pAnimState = 0;
}

TGMCharMesh::~TGMCharMesh()
{



















}







// UNWRITTEN: bool TGMCharMesh::Load(TGMMeshSpec& specIn, bool instanceVerts, bool mustBeSkinned, bool bLockResourcesOnly)
// Retail builds and destroys an unused local array of 132-byte elements on the line that binds the bone groups.
































TVector TGMCharMesh::GetMeshOrigin()
{
	if (m_hAnim)
		return IStandard->base.pIF->pBoneAnim->Model_GetBoneMatrix(m_hAnim, 0).rl;

	return TGMMesh::GetMeshOrigin();
}
