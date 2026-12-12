#ifndef IPARTICLESYNTHEFFECT_H
#define IPARTICLESYNTHEFFECT_H

#include "TProperty.h"
#include "StdIDString.h"
#include "StdString.h"

class TScriptDef;

enum { FX_TRAIT_KEY, FX_TRAIT_FILE };














class TFXDataTrait : public TRTTI
{
public:
	PROPERTY_RTTI(TFXDataTrait, TRTTI)
	virtual void Prop_Serialize(TScriptDef* pScriptDef) = 0;
};



class TFXKeyTrait : public TFXDataTrait, public TControllerItemInterface<TFXKeyTrait>
{
public:
	PROPERTY_RTTI(TFXKeyTrait, TFXDataTrait)
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	TIDString m_data;
};




class TFXFileTrait : public TFXDataTrait, public TControllerItemInterface<TFXFileTrait>
{
public:
	PROPERTY_RTTI(TFXFileTrait, TFXDataTrait)
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	TString m_data;
};

class TFXDataController : public TControllerInterface<unsigned int, TFXDataTrait>
{
public:
	TFXDataController();
	~TFXDataController();
	void Prop_Serialize(TScriptDef* pScriptDef);
	void SetTrait(unsigned int trait);
};

// IParticleSynthEffect needs IFXGroup and its IGroupEntity base.
#endif
