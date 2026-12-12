#ifndef ITRIGGEROBJECTIVE_H
#define ITRIGGEROBJECTIVE_H
#include "ITrigger.h"
#include "StdIDString.h"
#include "StdGlobalLocalizedText.hpp"

class TObjective
{
public:
	TIDString m_key;
	localization::TText m_desc;
	bool m_validated;
	bool m_active;
	bool m_completed;
	bool m_freezesGameWhileRendering;
	float m_displayTime;
};









class ITriggerObjective : public ITrigger
{
public:
	ENTITY_RTTI(ITriggerObjective, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	int m_index; // +0x250
	float m_displayTime; // +0x254
	bool m_requiresTriggerToActivate; // +0x258
	bool m_freezesGameWhileRendering; // +0x259
	TIDString m_keyName; // +0x25c
	ITriggerObjective();
};





class IObjectiveManager : public IObject
{
public:
	INSTANCE_RTTI(IObjectiveManager, IObject)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IObjectiveManager();
	virtual bool Init();
	virtual void InitInLevel();
	virtual bool SerializeSaveGame(TArchive& archive);
	virtual void PostSerializeSaveGame();
	TArray<TObjective> m_dObjective; // +0x1d0
	IObjectiveManager();
	static IInstance* GetSingleton();
};

#endif
