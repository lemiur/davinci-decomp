#ifndef SCENELIGHTS_H
#define SCENELIGHTS_H

class TLightHandleDescriptor;
class TLightDescriptor;

// TSceneLights -- The scene's dynamic lights.
class TSceneLights
{
public:
	static void SceneLightsShutdown();
	static void EndFrame();
	static void DeleteDynamicLight(TLightHandleDescriptor*& pLightHandle);
	static void CreateModifyLight(TLightHandleDescriptor*& pLightHandle, TLightDescriptor* pDef, bool bCreate);

	static bool s_sorted;
};

#endif
