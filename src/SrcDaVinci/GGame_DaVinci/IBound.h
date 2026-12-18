#ifndef IBOUND_H
#define IBOUND_H
#include "IEntity.h"
class TDebugDrawOptions;

















class IBound : public IEntity
{
public:
	ENTITY_RTTI(IBound, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Event_Touch(const TEventParams_Touch&);
	virtual void Event_UnTouch(const TEventParams_UnTouch&);
	virtual void Render_Debug(const TGRenderParams&, const TDebugDrawOptions&);
	virtual bool InBound(TVector& point);
	virtual TVector GetRandomPointInBound();
	virtual TVector GetBottom();
	virtual TVector GetCenter();
	virtual TVector GetTop();
	virtual TVector GetLeft();
	virtual TVector GetRight();
	virtual TVector GetFront();
	virtual TVector GetBack();
	bool m_CreateCollision; // +0x1e0
	float m_BoundRadius; // +0x1e4
	float m_BoundWidth; // +0x1e8
	float m_BoundHeight; // +0x1ec
	float m_BoundDepth; // +0x1f0
	int m_BoundType; // +0x1f4
	void CreateCollision();
	IBound();
};

#endif // IBOUND_H
