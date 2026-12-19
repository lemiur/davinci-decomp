#include "ICinematicsPlayer.h"
#include "InstanceManager.h"
#include "GO.h"
#include "TCinematics.h"
#include "SequenceUsageTracker.h"
#include "TGCoreInterface.h"
#include "StdRtti.h"



IMPLEMENT_INSTANCE(ICinematicsPlayer, "IEntity")

ICinematicsPlayer::ICinematicsPlayer()
{
	managerFlags |= 0x400088;
	m_applyAutoMinTween = true;
	m_saveMinTween = true;
}

ICinematicsPlayer::~ICinematicsPlayer()
{
	m_pCinematics = 0;
}

bool ICinematicsPlayer::Init()
{
	m_pPlayer = rtti_cast<ICharacter>(TGO::GetPlayer());

	return m_pPlayer && IEntity::Init();
}



















bool ICinematicsPlayer::Cine_IsEventTypeSupported(int nType)
{
	return nType == 0x4e27 || nType == 0x4e25 || nType == 0x4e24 || nType == 0x4e23 || nType == 0x4e26 || nType == 0x2711 || IEntity::Cine_IsEventTypeSupported(nType);
}

void ICinematicsPlayer::Tick(const TGTickParams& params)
{
	IEntity::Tick(params);

	if (m_pPlayer->Cine_GetState() == CINESTATE_STOP && m_pPlayer->m_pCinematics == m_pCinematics)
	{
		m_pPlayer->m_pCinematics = 0;
	}
}

CINESTATE ICinematicsPlayer::Cine_Play(CINESTATE nNewState, bool bRelative)
{
	CINESTATE nReturn = CINESTATE_STOP;

	if (m_pPlayer)
	{
		switch (nNewState)
		{
		case CINESTATE_STOP:

			if (m_pPlayer->m_pCinematics == m_pCinematics)
			{
				m_pPlayer->Cine_Play(CINESTATE_STOP, bRelative);
				m_pPlayer->m_pCinematics = 0;
				m_pPlayer->m_applyAutoMinTween = m_saveMinTween;
			}
			break;

		case CINESTATE_PLAY:
		case CINESTATE_DIRECTOR_PLAYING:

			if (m_pPlayer->m_pCinematics && m_pPlayer->m_pCinematics != m_pCinematics)
			{
				m_pPlayer->Cine_Play(CINESTATE_STOP, false);
			}


			m_pPlayer->m_pCinematics = m_pCinematics;
			nReturn = m_pPlayer->Cine_Play(nNewState, bRelative);
			m_saveMinTween = m_pPlayer->m_applyAutoMinTween;
			m_pPlayer->m_applyAutoMinTween = m_applyAutoMinTween;
			break;
		}
	}
















	return nReturn;
}

void ICinematicsPlayer::Cine_Tick(float fElapsed)
{
	if (m_pPlayer && m_pPlayer->m_pCinematics == m_pCinematics && m_pPlayer->Cine_GetState() == CINESTATE_DIRECTOR_PLAYING)
		m_pPlayer->Cine_Tick(fElapsed);
	else
		IEntity::Cine_Tick(fElapsed);
}

void ICinematicsPlayer::GatherSequences(TSequenceUsageTracker* pSequences)
{
	IEntity::GatherSequences(pSequences);

	if (m_pCinematics && TGO::GetPlayer())
	{
		pSequences->Mesh_Begin((ICharacter*)TGO::GetPlayer());
		m_pCinematics->GatherSequences(pSequences);
		pSequences->Mesh_End();
	}
}

void ICinematicsPlayer::Prop_Serialize()
{
	IEntity::Prop_Serialize();

	__s_ICinematicsPlayerScriptDef.Prop_AddBool("Apply min anim tween?", m_applyAutoMinTween, 0);

	if (TGO::RunningEditor())
	{
		TString script;
		if (TGCoreInterface::GetGCoreInterface()->GetDefaultPlayerScript(script))
			m_animPreview.Prop_Serialize(&__s_ICinematicsPlayerScriptDef, script);
	}
}
