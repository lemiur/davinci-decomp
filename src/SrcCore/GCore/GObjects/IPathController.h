#ifndef IPATHCONTROLLER_H
#define IPATHCONTROLLER_H
#include "IPathNode.h"
class IBrushPersistent;













class IPathController : public IPathNodeBase
{
public:
	ENTITY_RTTI(IPathController, IPathNodeBase)
	virtual void Serialize(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void Event_Delete();
	virtual void MarkNodes();

	virtual IBrushPersistent* GetParent() { return m_pParent; }
	TArray<IPathNode*> m_dpNode; // +0x1e0
	TArray<int> m_dNodeIndex; // +0x1ec
	TArray<TVector> m_dNodeOffset; // +0x1f8
	TArray<TVector> m_dNodeVelocity; // +0x204
	IBrushPersistent* m_pParent; // +0x210
	void CalculateOffsets();
	static TVector GetNodeFuturePosition(int nodeIndex, float futureTime);
	static TVector* GetNodeVelocity(int nodeIndex);
	IPathController();
};

#endif
