#ifndef TBREAKTRAIT_H
#define TBREAKTRAIT_H
#include "TBreakController.h"
#include "GMMeshSpec.h"
#include "StdColor.h"
#include "IParticleSynthEffect.h"










// TBreakVanishTrait -- The mesh simply disappears when it breaks.
class TBreakVanishTrait : public TBreakTrait, public TControllerItemInterface<TBreakVanishTrait>
{
public:
	PROPERTY_RTTI(TBreakVanishTrait, TBreakTrait)
	TBreakVanishTrait();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	bool m_bDummy;
	virtual bool CanBreak() const { return true; }
};










// TBreakChunkTrait -- The mesh breaks into chunks that fly apart, land and fade.
class TBreakChunkTrait : public TBreakTrait, public TControllerItemInterface<TBreakChunkTrait>
{
public:
	PROPERTY_RTTI(TBreakChunkTrait, TBreakTrait)
	TBreakChunkTrait();
	virtual void Prop_Serialize(TScriptDef* pScriptDef);
	virtual bool CanBreak() const { return true; }

	bool m_bDistributeChunksThroughoutVolume;
	bool m_bLandBeforeFade;
	bool m_bCollideWithScene;
	bool m_bUseOverrideColor;
	TGMMeshSpec m_aGMMeshSpec;
	int m_nChunks;
	TGMMeshSpec m_extraGMMeshSpec;
	int m_eChunks;
	float m_fLifespan;
	float m_fLifespanDeviation;
	float m_fRandomSpeed;
	TRGB m_aOverrideColor;
	TFXDataController m_fxDataController;
};

#endif
