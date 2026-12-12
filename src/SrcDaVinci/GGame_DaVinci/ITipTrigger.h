#ifndef ITIPTRIGGER_H
#define ITIPTRIGGER_H
#include "IEntity.h"


















class ITip : public IEntity
{
public:
	ENTITY_RTTI(ITip, IEntity)
	class TTipEventList
	{
	public:
		float m_TriggerTime;
		float m_UnTriggerTime;
		IObject* m_pTrigger;

		TTipEventList();
		void Prop_Serialize(TScriptDef* pScriptDef);
	};

	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	TString m_name; // +0x1e0
	TString m_text; // +0x1e4
	float m_time; // +0x1e8
	bool m_bFreezesGame; // +0x1ec
	bool m_bSkippable; // +0x1ed
	bool m_bYellowVersion; // +0x1ee
	bool m_allowWhenInDanger; // +0x1ef
	float m_EventTimer; // +0x1f0
	TArray<TTipEventList> m_dTipEventList; // +0x1f4
	ITip();
};

#endif
