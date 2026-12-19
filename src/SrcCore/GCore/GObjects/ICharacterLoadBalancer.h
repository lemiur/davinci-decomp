#ifndef ICHARACTERLOADBALANCER_H
#define ICHARACTERLOADBALANCER_H

#include "StdMathVector.h"

class ICharacter;

// TLoadBalancer -- Decides how often a character ticks, updates and draws. In this build every
// query answers yes.
class TLoadBalancer
{
public:
	TLoadBalancer(ICharacter* pCharacter);
	bool Player();
	bool ForceShadowsOn();
	bool TickStatus(const TVector&, float);
	bool Should_TickHierarchy();
	bool Should_DrawShadows();
	bool Should_CapsuleUpdate();
	bool Should_Physics(TVector&);
	float GetShutdownPercent();

	ICharacter* m_character;
	bool m_player;
	bool m_noncombat;
	bool m_forceShadows;
	bool m_cinematic;
	TVector m_pos;
	float m_elapseHierSinceUpdate;
	float m_elapseCapSinceUpdate;
	float m_elapseSincePhysics;
	float m_distanceFromCamera;
	TVector m_accumMovement;
	float m_mustElapse;
	float m_myPercent;
};

#endif
