#include "GMMesh.h"
#include "GAAnimState.h"












































































































TGMAnimMesh::TGMAnimMesh()
	: m_fAutoBindAnims(true)
{
	m_inCinematicSuspendAnim = false;
	m_abortOnMissingAnims = false;
	m_bonesLocked = false;
	m_pAnimState = 0;
	m_baseAnimNameLength = 0;
	m_playedAnim = 0;
	m_playedLooping = false;

	m_lastScale = 1.0f;

	m_stdTween = 0.0f;
	m_fullTween = 0.1f;
	m_bSetTweenDestinations = false;

	m_playingAnim = -1;

	m_animBound = false;

	m_fAnimSpeed = 0.0f;
}

TGMAnimMesh::~TGMAnimMesh()
{
	RemoveHash();

	delete m_pAnimState;
}

bool TGMAnimMesh::Unload()
{
	RemoveHash();

	return TGMMesh::Unload();
}
