#include "IPointOfInterest.h"
#include "InstanceManager.h"
#include "GO.h"
#include "ICharacter.h"
#include "ICharacterDaVinci.h"
IMPLEMENT_OBJECT(IPointOfInterest, IEntity)
inline void IPointOfInterest::ReleaseHeadTracking()
{
	if (m_playerLooksAt)
		rtti_cast<ICharacterDaVinci>(TGO::GetPlayer())->m_headTarget = 0;
	int id = GetID();
	for (int n = 0; n < m_CharactersInterest.Length(); n++)
		if (id == m_CharactersInterest[n]->m_headTarget)
			m_CharactersInterest[n]->ResetHeadTracking(0.1f);
}
IPointOfInterest::IPointOfInterest()
{




	m_radius = 1.0f;
	m_priority = 0;
	m_playerLooksAt = true;

	m_time = 0.0f;
	m_resetTime = 0.0f;
	m_timer = 0.0f;
	m_resetTimer = 0.0f;

	m_onTriggerOnce = false;
	m_offTriggerOnce = false;
	m_onTriggered = false;
	m_offTriggered = false;

	m_state = 0;
}

void IPointOfInterest::Prop_Serialize()
{
	TScriptDef* pScriptDef = &__s_IPointOfInterestScriptDef;
	IObject::Prop_Serialize();


	pScriptDef->Prop_AddFlt("Radius", m_radius, 0, 1.0f, 1.0e38f)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddInt("Priority", m_priority, 0, 0, 0x7fffffff);
	pScriptDef->Prop_AddBool("Player sees?", m_playerLooksAt, 0);
	pScriptDef->Prop_AddInstList<ICharacter>("Characters interested", m_CharactersInterest, 16, 0)->nSlayEdPropType = 2;

	pScriptDef->Prop_AddFlt("Time", m_timer, 0, -1.0e38f, 1.0e38f);
	pScriptDef->Prop_AddInstList<IObject>("Look Triggers", m_lookTrigger, 8, 0)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddBool("Look Trigger Once?", m_onTriggerOnce, 0);
	pScriptDef->Prop_AddInstList<IObject>("Release Triggers", m_releaseTrigger, 8, 0)->nSlayEdPropType = 2;
	pScriptDef->Prop_AddBool("Release Trigger Once?", m_offTriggerOnce, 0);
	pScriptDef->Prop_AddFlt("Reset Time", m_resetTimer, 0, -1.0e38f, 1.0e38f);
}

void IPointOfInterest::Ghost() // NONMATCHING: 55/56, the inlined ReleaseHeadTracking compares m_headTarget against the ID with its operands swapped (bne v1, s1)
{
	IObject::Ghost();
	ReleaseHeadTracking();
}

void IPointOfInterest::UnGhost() // NONMATCHING: 55/56, as Ghost: the inlined comparison has its operands swapped
{
	IObject::UnGhost();
	ReleaseHeadTracking();
}




























void IPointOfInterest::PostRender(const TGRenderParams&)
{



	TMatrix4 world(true);
	world.rl = Mtx_GetWorld().rl;
	TGORender::PrimSphere(world, 10.0f, TRGBA(1.0f, 0.5f, 0.5f, 1.0f), 10, 10, true, false);
}
















bool IPointOfInterest::CanTrack(ICharacter* pCharacter)
{

	float time = TGO::GetTotalElapsedGameTime();
	TMatrix4 mCharacter;
	TMatrix4 mTarget;
	if (Ghosted())
		return false;



	if (pCharacter->GetHeadTracking() == this && m_state == 1 && m_timer > 0.01f && time > m_time)
	{

		StopTracking(pCharacter);
		return false;
	}



	if (m_state == 2 && m_resetTimer > 0.01f && time > m_resetTime)
		m_state = 0;


	if (m_state == 2)
		return false;








	bool validChar = false;

	if (pCharacter == TGO::GetPlayer())
		validChar = m_playerLooksAt;


	else if (m_CharactersInterest.Length() > 0)
	{
		for (int n = 0; n < m_CharactersInterest.Length() && !validChar; n++)
			validChar = pCharacter == m_CharactersInterest[n];
	}
	else
		validChar = true;


	if (!validChar)
		return false;


	pCharacter->GetHeadBoneWorldMatrix(mCharacter);
	mTarget = Mtx_GetWorld();

	TVector delta = mTarget.rl - mCharacter.rl;
	float dist = delta.Length();

	if (m_radius > 0.01f && dist > m_radius)
		return false;

	delta /= dist;


	TVector fwd = pCharacter->Mtx_GetWorld().rz;
	float cosa = Dot(fwd, delta);

	bool result = cosa > 0.0f;

	return result;
}

void IPointOfInterest::StartTracking(ICharacter*)
{
	if (m_state != 0)
		return;



	if (m_onTriggerOnce && m_onTriggered)
		return;

	m_onTriggered = true;


	float time = TGO::GetTotalElapsedGameTime();
	m_time = time + m_timer;
	m_resetTime = m_time + m_resetTimer;


	for (int n = 0; n < m_lookTrigger.Length(); n++)
	{
		IObject* pTrigger = m_lookTrigger[n];
		if (pTrigger)
			SendTrigger(pTrigger, false);
	}

	m_state = 1;
}

void IPointOfInterest::StopTracking(ICharacter*)
{
	if (m_state != 1)
		return;



	if (m_offTriggerOnce && m_offTriggered)
		return;

	m_offTriggered = true;


	float time = TGO::GetTotalElapsedGameTime();


	if (time > m_time)
	{

		for (int n = 0; n < m_releaseTrigger.Length(); n++)
		{
			IObject* pTrigger = m_releaseTrigger[n];
			if (pTrigger)
				SendTrigger(pTrigger, false);
		}
	}

	if (m_timer > 0.01f)
		m_state = 2;
	else
		m_state = 0;
}
