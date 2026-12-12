#ifndef ITEXTUREOBJECT_H
#define ITEXTUREOBJECT_H
#include "IEntity.h"
class TCSGLocalSolidProperties : public TControllerItemInterface<TCSGLocalSolidProperties>
{
public:
	unsigned int aCollideFlags;
};

class TCSGLocalTypeController : public TControllerInterface<unsigned int, TCSGLocalSolidProperties>
{
};

class TCSGLocalProperties : public TControllerItemInterface<TCSGLocalProperties>
{
public:
	TCSGLocalTypeController aLocalTypeController;
	TCSGLocalProperties();
	void Prop_Serialize(TScriptDef* pScriptDef);
};

class TCSGModeController : public TControllerInterface<unsigned int, TCSGLocalProperties>
{
public:
	TCSGModeController() { SetTrait(0); }
	~TCSGModeController() { SetTrait(-1); }
	void SetTrait(unsigned int nTrait);
};

























































































































class ITextureObject : public IObject
{
public:
	INSTANCE_RTTI(ITextureObject, IObject)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ITextureObject();
	TCSGModeController aCsgMode; // +0x1d0
	bool faceOptimize; // +0x1d8
	ITextureObject();
};

#endif
