#ifndef IENTITY_H
#define IENTITY_H

#include "IObject.h"

#define ENTITY_RTTI(Type, Parent) \
	PROPERTY_RTTI(Type, Parent) \
	virtual bool IsEditorType() const { return true; }

class TDebugRender;










































class IEntity : public IObject
{
public:
	ENTITY_RTTI(IEntity, IObject)
	virtual class TAnimPreview* GetAnimPreview();
	TDebugRender* pDebugRender;
	IEntity();
	virtual ~IEntity();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
};

#endif
