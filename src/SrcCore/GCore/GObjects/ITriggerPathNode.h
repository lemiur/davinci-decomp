#ifndef ITRIGGERPATHNODE_H
#define ITRIGGERPATHNODE_H
#include "IPathNode.h"








// ITriggerPathNode -- Switches a set of path nodes on and off when triggered.
class ITriggerPathNode : public IPathNodeBase
{
public:
	ENTITY_RTTI(ITriggerPathNode, IPathNodeBase)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	ITriggerPathNode();
	virtual ~ITriggerPathNode();
	virtual bool Init();
	virtual void Trigger();
	virtual void Prop_Serialize();

	TArray<int> m_dNodeIndex; // +0x1e0
	TArray<int> m_dCoverPointIndex;
	TArray<IPathNode*> m_dpNode;
	bool m_bActive; // +0x204
	TArray<int> m_dCoverPointMode;
};

#endif
