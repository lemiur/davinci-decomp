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

// UNWRITTEN: void IPointOfInterest::Prop_Serialize()
// {
//   TScriptDef* pScriptDef;














// }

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
