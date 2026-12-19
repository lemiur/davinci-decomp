#ifndef IINFOBOUND_H
#define IINFOBOUND_H
#include "ITrigger.h"
#include "IBrushPersistent.h"
// The descriptions of the info bound types, indexed by IInfoBound::m_type.
extern char* g_dInfoBoundDesc[];
// The number of info bound types (SHH's name; DVC has one more type than SHH).
#define INFOBOUND_TYPE_COUNT 35
// The hide bound's type, its entry in g_dInfoBoundDesc.
#define INFOBOUND_HIDE 6

class TScriptDef;

// IInfoBound -- a trigger bound that marks an area with a type (g_dInfoBoundDesc) that other code asks about.
class IInfoBound : public ITriggerBound
{
public:
	ENTITY_RTTI(IInfoBound, ITriggerBound)
	IInfoBound();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static bool IsInInfoBound(const IObject* pObject, unsigned int type);
	unsigned int m_type; // +0x290
};













// THideBound -- where a character can hide, and how far it can be seen or heard from there.
class THideBound
{
public:
	THideBound(IObject* pOwner) : m_owner(pOwner) { m_sightRange = 100.0f; m_noiseRange = 125.0f; m_requiredAIDistance = 125.0f; }
	void Prop_Serialize(TScriptDef* scriptDef);
	float m_requiredAIDistance; // +0x0
	float m_sightRange; // +0x4
	float m_noiseRange; // +0x8
	IObject* m_owner; // +0xc
	TArray<IObject*> m_searchTriggers; // +0x10
	TArray<IObject*> m_hidePoints; // +0x1c
};








// IHideBound -- an info bound a character hides in; it tells each character that enters or leaves.
class IHideBound : public IInfoBound
{
public:
	ENTITY_RTTI(IHideBound, IInfoBound)
	IHideBound();
	static TScriptDef* GetClassScriptDef();
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	THideBound m_hideBound; // +0x2a0
};
// IHideVolume -- an invisible brush volume a character hides in; it tells each character that enters or leaves.
class IHideVolume : public IInvisibleBrush
{
public:
	ENTITY_RTTI(IHideVolume, IInvisibleBrush)
	IHideVolume();
	static TScriptDef* GetClassScriptDef();
	virtual void Prop_Serialize(); virtual TScriptDef* GetScriptDef(); virtual unsigned int GetScriptSize(); virtual const char* GetScriptName() const;
	virtual bool Init(); virtual void Event_Touch(const TEventParams_Touch& params); virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	virtual unsigned int GenerateCollisionClass(); virtual unsigned int GetCollisionPhysClasses();
	virtual bool SlayEd_TrivialCollision() const { return false; }
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	THideBound m_hideBound; // +0x560
};
#endif
