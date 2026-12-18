#include "IPointOfInterest.h"
#include "InstanceManager.h"



IMPLEMENT_OBJECT(IPointOfInterest, IEntity)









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

// UNWRITTEN: void IPointOfInterest::Ghost()
// {


// }

// UNWRITTEN: void IPointOfInterest::UnGhost()
// {


// }




























// UNWRITTEN: void IPointOfInterest::PostRender(const TGRenderParams&)
// {
//   TMatrix4 world;





// }
















// UNWRITTEN: unsigned char IPointOfInterest::CanTrack(ICharacter* pCharacter)
// {
//   float time;
//   TMatrix4 mCharacter;
//   TMatrix4 mTarget;
//   unsigned char validChar;
//   int n;
//   TVector delta;
//   float dist;
//   TVector fwd;
//   float cosa;
//   unsigned char result;



























































// }

// UNWRITTEN: void IPointOfInterest::StartTracking(ICharacter*)
// {
//   float time;
//   int n;
//   IObject* pTrigger;





















// }

// UNWRITTEN: void IPointOfInterest::StopTracking(ICharacter*)
// {
//   float time;
//   int n;
//   IObject* pTrigger;


























// }
