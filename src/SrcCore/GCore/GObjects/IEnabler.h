#ifndef IENABLER_H
#define IENABLER_H
#include "IEntity.h"






class IEnabler : public IEntity
{
public:
	ENTITY_RTTI(IEnabler, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual bool SerializeSaveGame(TArchive& archive);
	virtual void PostSerializeSaveGame();
	TArray<IObject*> m_listeners; // +0x1e0
	IObject* m_triggerObject; // +0x1ec
	bool m_startEnabled; // +0x1f0
	bool m_triggerToggles; // +0x1f1
	bool m_enabled; // +0x1f2
	void RegisterListener(IObject* listener);
	IEnabler();
	void SetEnabled(bool enabled)
	{
		m_enabled = enabled;
		if (m_triggerObject)
			SendTrigger(m_triggerObject, !m_enabled);
	}
};




class IRenderDisabler : public IEntity
{
public:
	ENTITY_RTTI(IRenderDisabler, IEntity)
	virtual ~IRenderDisabler();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Trigger();
	virtual void UnTrigger();
	bool m_enabled;
	TArray<IObject*> m_objects;
	IRenderDisabler();
	virtual void SetEnabled(bool enabled);
};
#endif
