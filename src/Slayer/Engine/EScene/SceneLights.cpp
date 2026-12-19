#include "SceneLights.h"
#include "SceneMeshPartialScene.h"
#include "StdDynArray.h"

bool TSceneLights::s_sorted;
static TArray<TPerPixelLightDescriptor*> s_dPerPixelLights;
void L_CreateModifyDynamicLight(TLightHandleDescriptor*& pLightHandle, TLightDescriptor* pDef, bool bCreate);


void TSceneLights::SceneLightsShutdown()
{
	s_dPerPixelLights.Reset();
	s_sorted = false;
}
















































void TSceneLights::EndFrame()
{ s_sorted = false; }

void TSceneLights::DeleteDynamicLight(TLightHandleDescriptor*& pLightHandle)
{
	if (pLightHandle)
	{

		TPerPixelLightDescriptor* pPPL = (TPerPixelLightDescriptor*)pLightHandle;
		int index = s_dPerPixelLights.Idx(pPPL); // not in the debug info, but the index must outlive the test
		if (index != -1)


			s_dPerPixelLights.Remove(index); }
}

// UNWRITTEN: void L_CreateModifyDynamicLight(TLightHandleDescriptor*& pLightHandle, TLightDescriptor* pDef, bool bCreate)
































void TSceneLights::CreateModifyLight(TLightHandleDescriptor*& pLightHandle, TLightDescriptor* pDef, bool bCreate)
{

	if (bCreate)
		pDef->bMoveable = true;

	bool bPerPixel;

	if (pLightHandle)
		bPerPixel = rtti_cast<TPerPixelLightDescriptor>(pLightHandle) != 0;
	else
		bPerPixel = true;


	if (bPerPixel)

		L_CreateModifyDynamicLight(pLightHandle, pDef, bCreate);
}
