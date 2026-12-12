#ifndef IENTITY_H
#define IENTITY_H

#include "IObject.h"

class TDebugRender;














































class IEntity : public IObject
{
public:
	PROPERTY_RTTI(IEntity, IObject)
	virtual class TAnimPreview* GetAnimPreview();
	TDebugRender* pDebugRender;
};

#endif
