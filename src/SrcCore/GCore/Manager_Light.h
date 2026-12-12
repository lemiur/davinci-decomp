#ifndef MANAGER_LIGHT_H
#define MANAGER_LIGHT_H

#include "Manager_Base.h"

class TLightDescriptor;
class TDynLightParams;
class TDynamicDescriptorNode;

class TManager_Light : public TManager_Base
{
public:
	TManager_Light(TGameStatus* pStatus);
	TLightDescriptor* CreateDynamicLight(bool (*update)(TDynLightParams&), float lifeTime, const TLightDescriptor& createFrom, void* pAppData);
	void UpdateList(TArray<unsigned int>& dList, unsigned int mask, const TVector& center, float radius, unsigned int group, bool objectIsStatic, bool moveableLightsOnly, bool excludeDynamic);
	void RemoveLight(unsigned int handle);
	void AddLight(TLightDescriptor* pLight);
	bool DeleteDynamicLight(TLightDescriptor* pLight);

	TDynamicDescriptorNode* m_pDynamicDescriptor;
	// Members from m_pTree through m_processId are not declared yet.
};

#endif
