#ifndef IMAPTRIGGER_H
#define IMAPTRIGGER_H
#include "IEntity.h"













class IMapIndexer : public IEntity
{
public:
	ENTITY_RTTI(IMapIndexer, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IMapIndexer();
	virtual void Trigger();
	virtual void Tick(const TGTickParams& params);
	virtual void TickFade(float fPercent);
	virtual void DoMapChange();
	virtual void TriggerForceComplete();
	float m_fFadeTime; // +0x1e0
	float m_fFadeTimeLeft; // +0x1e4
	bool m_readyToTransition; // +0x1e8
	float m_fHudAlphaSaved; // +0x1ec
	TString m_targetMap; // +0x1f0
	int m_targetSpawn; // +0x1f4
	bool m_bObjectivesMustBeDone; // +0x1f8
	int m_targetMapIndex; // +0x1fc
	bool m_ignoreSequencer; // +0x200
	static bool MapWasCompleted();
	IMapIndexer();
	static bool s_mapWasCompleted;
	static bool s_mapWasFailed;
	static bool s_bPauseMapChange;
};
#endif
