#ifndef IPORTAL_H
#define IPORTAL_H
#include "ITextureObject.h"













// IPortal -- a visibility portal between scene sectors; a brush can block it.
class IPortal : public ITextureObject
{
public:
	ENTITY_RTTI(IPortal, ITextureObject)
	IPortal();
	virtual ~IPortal();
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	float opacity; // +0x1e0
	bool forceWholePortal; // +0x1e4
};

#endif
