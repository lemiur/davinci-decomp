#ifndef OBJECTLIGHTINGSTATE_H
#define OBJECTLIGHTINGSTATE_H

#include "StdLightTypes.h"
#include "StdDynArray.h"

class IObject;
class TRenderDataBoundSphere;





























// TObjectLightingState -- The lights that reach one object: their handles, gathered from the world, and the
// descriptors the renderer reads.
class TObjectLightingState
{
public:
	virtual TLightingDesc* UpdateLightState(const TRenderDataBoundSphere& boundSphere, float elapse) = 0;
	TObjectLightingState(IObject* pObject)
	{
		m_pObject = pObject; m_moveableLightsOnly = false;
		m_remainingElapse = 0; m_anyChange = true; m_mask = 1;
	}
	virtual ~TObjectLightingState() {}

	void UpdateState();




	virtual TArray<unsigned int>* GetLights() { return &m_dLights; }
	virtual void SetLights(const TArray<unsigned int>* pLights) { m_dLights = *pLights; }

	bool m_moveableLightsOnly;
	bool m_anyChange;
	TLightingDesc m_state;
	unsigned int m_mask;
	IObject* m_pObject;
	TArray<unsigned int> m_dLights;
	float m_remainingElapse;
};

// TDynamicObjectLightingState -- Lighting for an object that moves: it gathers again once the object has moved.
class TDynamicObjectLightingState : public TObjectLightingState
{
public:
	TDynamicObjectLightingState(IObject* pObject) : TObjectLightingState(pObject)
	{
		m_ignoreParallelLights = false;
		m_oldPosition.Set(0, 10000, 10000);
	}
	virtual TLightingDesc* UpdateLightState(const TRenderDataBoundSphere& boundSphere, float elapse);

	bool m_ignoreParallelLights;
	TVector m_oldPosition;
};
















// TStaticObjectLightingState -- Lighting for an object that stays put.
class TStaticObjectLightingState : public TObjectLightingState
{
public:
	virtual TLightingDesc* UpdateLightState(const TRenderDataBoundSphere& boundSphere, float elapse);
	TStaticObjectLightingState(IObject* pObject) : TObjectLightingState(pObject) { m_needsInit = true; m_execCount = 0; }

	virtual ~TStaticObjectLightingState() {}

	bool m_needsInit;
	int m_execCount;
};

// TStaticLocalLightObjectLightingState -- Lighting set once from outside; it never gathers.
class TStaticLocalLightObjectLightingState : public TObjectLightingState
{
public:
	TStaticLocalLightObjectLightingState(IObject* pObj);
	virtual ~TStaticLocalLightObjectLightingState();
	virtual TLightingDesc* UpdateLightState(const TRenderDataBoundSphere& boundSphere, float elapse);
};

#endif
