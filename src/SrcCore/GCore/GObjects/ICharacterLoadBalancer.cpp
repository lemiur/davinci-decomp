#include "ICharacterLoadBalancer.h"




































TLoadBalancer::TLoadBalancer(ICharacter* pCharacter) : m_character(pCharacter)
{
	m_player = false;
	m_noncombat = false;
	m_forceShadows = false;

	m_cinematic = false;
	m_elapseHierSinceUpdate = 0;
	m_elapseCapSinceUpdate = 0;
	m_elapseSincePhysics = 0;
	m_mustElapse = 0;
	m_distanceFromCamera = 0;
	m_accumMovement.Set(0.0f, 0.0f, 0.0f);
	m_myPercent = 1.0f;
}
bool TLoadBalancer::Player()
{
	m_player = true;
	return true;
}





bool TLoadBalancer::ForceShadowsOn()
{
	m_forceShadows = true;
	return true;
}















































bool TLoadBalancer::TickStatus(const TVector&, float) { return true; }


















bool TLoadBalancer::Should_TickHierarchy() { return true; }









bool TLoadBalancer::Should_DrawShadows() { return true; }














bool TLoadBalancer::Should_CapsuleUpdate() { return true; }


























bool TLoadBalancer::Should_Physics(TVector&) { return true; }



float TLoadBalancer::GetShutdownPercent() { return m_myPercent; }
