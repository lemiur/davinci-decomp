#ifndef TLENSEFFECTTRAITCONTROLLER_H
#define TLENSEFFECTTRAITCONTROLLER_H

#include "TProperty.h"

class IObject;
class TScriptDef;



















class TLensEffectTrait : public TRTTI
{
public:
	PROPERTY_RTTI(TLensEffectTrait, TRTTI)

	IObject* m_pParentObject;



	virtual void PreCache(IObject* pObject) { m_pParentObject = pObject; }
};

class TLensEffectTraitController : public TControllerInterface<unsigned int, TLensEffectTrait>
{
public:
	TLensEffectTraitController();
	~TLensEffectTraitController();
	void Prop_Serialize(TScriptDef* pScriptDef);
};

#endif
