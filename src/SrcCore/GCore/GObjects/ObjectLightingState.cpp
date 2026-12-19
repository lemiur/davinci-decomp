#include "ObjectLightingState.h"
#include "ILensFlare.h"
#include "GO.h"
#include "LightTypesDef.h"












void TObjectLightingState::UpdateState()
{
	m_anyChange = false;
	if (m_state.m_nLights != m_dLights.Length())
		m_anyChange = true;

	m_state.m_nLights = 0;


	for (int i = m_dLights.Length() - 1; i >= 0; i--)
	{
		TLightDescriptor* pLight = TGOLight::Light_Get(m_dLights[i]);
		if (pLight)
		{
			if (pLight->bMoveable)
				m_anyChange = true;

			if (pLight && m_state.m_nLights < 16) m_state.m_pLights[m_state.m_nLights++] = pLight;
			m_anyChange = true;
		}
		else
			m_anyChange = true;
	}
}

TLightingDesc* TDynamicObjectLightingState::UpdateLightState(const TRenderDataBoundSphere& boundSphere, float elapse) // NONMATCHING: retail also builds TVector(boundSphere.m_currentCenter) on lines 49 and 67, unused, just before UpdateState()
{
	float distanceSquared = (m_oldPosition - TVector(boundSphere.m_currentCenter)).LengthSquared();
	bool unmoved = distanceSquared < 225.0f;
	if ((m_remainingElapse -= elapse) > 0.0f && unmoved)
	{
		if (m_anyChange)
			UpdateState();
		return &m_state;
	}
	m_remainingElapse = 0.25f;
	m_oldPosition = boundSphere.m_currentCenter;


	TGOLight::Light_GatherInRange(m_dLights, m_mask, boundSphere.m_currentCenter, boundSphere.m_currentRadius, unmoved, m_moveableLightsOnly, false);
	if (m_ignoreParallelLights)
	{
		for (int i = m_dLights.Length() - 1; i >= 0; i--)
		{
			TLightDescriptor* pLight = TGOLight::Light_ForceGet(m_dLights[i]);
			if (pLight->type == LIGHT_PARALLEL)
				m_dLights.Remove(i);
		}
	}

	UpdateState();



























	return &m_state;
}

TLightingDesc* TStaticObjectLightingState::UpdateLightState(const TRenderDataBoundSphere& boundSphere, float elapse)
{
	if ((m_remainingElapse -= elapse) > 0.0f)
	{
		if (m_anyChange)
			UpdateState();
		return &m_state;
	}
	m_remainingElapse = 0.25f;




	if (m_needsInit)
	{
		m_needsInit = false;

		TGOLight::Light_GatherInRange(m_dLights, m_mask, boundSphere.m_currentCenter, boundSphere.m_currentRadius, false, m_moveableLightsOnly, false);
	}

	TGOLight::Light_GatherInRange(m_dLights, m_mask, boundSphere.m_currentCenter, boundSphere.m_currentRadius, true, m_moveableLightsOnly, false);
	UpdateState();
	return &m_state;
}















TStaticLocalLightObjectLightingState::TStaticLocalLightObjectLightingState(IObject* pObj) : TObjectLightingState(pObj)
{

}





TStaticLocalLightObjectLightingState::~TStaticLocalLightObjectLightingState()
{
}









TLightingDesc* TStaticLocalLightObjectLightingState::UpdateLightState(const TRenderDataBoundSphere&, float) { return &m_state; }
