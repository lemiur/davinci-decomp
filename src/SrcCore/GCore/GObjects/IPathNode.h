#ifndef IPATHNODE_H
#define IPATHNODE_H
#include "IEntity.h"
#include "GotoPt.h"
class IPathController;


































class IPathNodeBase : public IEntity
{
public:
	INSTANCE_RTTI(IPathNodeBase, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IPathNodeBase();
	IPathNodeBase();
};





class IPathNode : public IPathNodeBase
{
public:
	ENTITY_RTTI(IPathNode, IPathNodeBase)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IPathNode();
	const char* m_pszSpriteName; // +0x1e0
	int sector; // +0x1e4
	TArray<IPathNode*> m_connectionList; // +0x1e8
	int myIndex; // +0x1f4
	int nPathNodeGroups; // +0x1f8
	bool m_bWalk; // +0x1fc
	bool m_bFloat; // +0x1fd
	bool m_bEnabled; // +0x1fe
	unsigned int m_wallHugMode; // +0x200
	IObject* m_pSpecialLink; // +0x204
	unsigned int m_specialLinkConnectionFlags; // +0x208
	bool m_bDynamicNode; // +0x20c
	IPathController* m_pPathController; // +0x210
	IPathNode();
};




















class IPatrolNode : public IPathNodeBase
{
public:
	ENTITY_RTTI(IPatrolNode, IPathNodeBase)
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IPatrolNode();
	virtual TString GetSequence();
	float m_minPauseTime; // +0x1e0
	float m_maxPauseTime; // +0x1e4
	bool m_kill; // +0x1e8
	TArray<IPatrolNode*> m_dNextNode; // +0x1ec
	bool m_bUseDirection; // +0x1f8
	IObject* m_pTriggerObject; // +0x1fc
	bool m_bTurnInPlace; // +0x200
	TSequenceController controller; // +0x204
	TArray<IPatrolNode*> m_dPrevNode; // +0x214
	IPatrolNode();
	static TScriptDef* GetClassScriptDef();
};

#endif
