#ifndef MANAGER_LIGHT_H
#define MANAGER_LIGHT_H

#include "Manager_Base.h"

class TLightDescriptor;
class TDynamicDescriptorNode;

class TManager_Light : public TManager_Base
{
public:
	TManager_Light(TGameStatus* pStatus);
	bool DeleteDynamicLight(TLightDescriptor* pLight);

	TDynamicDescriptorNode* m_pDynamicDescriptor;
	// Members from m_pTree through m_processId are not declared yet.
};

#endif
