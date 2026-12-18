#ifndef IWALLAMBUSHPOINT_H
#define IWALLAMBUSHPOINT_H
#include "IEntity.h"
#include "GOTypes.h"
enum TAmbushDirection { AMBUSH_Left, AMBUSH_Right, AMBUSH_LeftAndRight };
class IWallAmbushPoint : public IEntity
{
public:
	ENTITY_RTTI(IWallAmbushPoint, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef(); virtual unsigned int GetScriptSize(); virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual float GetRadius() { return m_collisionPoint.m_radius; }
	virtual void PostRender(const TGRenderParams& params);
	virtual void Event_Touch(const TEventParams_Touch& params);
	virtual void Event_UnTouch(const TEventParams_UnTouch& params);
	TAmbushDirection m_ambushDirection; // +0x1e0
	TCollisionBound m_collisionPoint; // +0x1f0
	IWallAmbushPoint();
};

#endif // IWALLAMBUSHPOINT_H
