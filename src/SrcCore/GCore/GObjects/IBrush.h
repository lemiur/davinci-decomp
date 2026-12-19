#ifndef IBRUSH_H
#define IBRUSH_H

#include "ITextureObject.h"






















// IBrush -- A textured brush of level geometry.
class IBrush : public ITextureObject
{
public:
	ENTITY_RTTI(IBrush, ITextureObject)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	IBrush();
	virtual ~IBrush();
	virtual bool IsHierarchical() { return false; }
	virtual bool Cine_IsEventTypeSupported(int) { return false; }
};

#endif
