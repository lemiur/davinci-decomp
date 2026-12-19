#ifndef IBOUND_H
#define IBOUND_H
#include "IEntity.h"
class TDebugDrawOptions;
#include "IBrushPersistent.h"
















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




















// IStairBound -- a bound on a staircase: a character stepping in lets go of whatever it grapples, and runs its
// UnTouchingStairs script on the way out.
class IStairBound : public IBound
{
public:
	ENTITY_RTTI(IStairBound, IBound)
	virtual TScriptDef* GetScriptDef(); virtual unsigned int GetScriptSize(); virtual const char* GetScriptName() const;
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
};

// IBrushStairCollision -- an invisible brush laid over stairs, with the direction down them.
class IBrushStairCollision : public IInvisibleBrush
{
public:
	IBrushStairCollision();
	ENTITY_RTTI(IBrushStairCollision, IInvisibleBrush)
	virtual void Prop_Serialize(); virtual TScriptDef* GetScriptDef(); virtual unsigned int GetScriptSize(); virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual unsigned int GenerateCollisionClass();

	virtual bool SlayEd_TrivialCollision() const { return false; }
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>&);
	float m_stairAngle; // +0x560
	TVector m_stairDownDirection; // +0x570
};

#endif // IBOUND_H
