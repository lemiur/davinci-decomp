#ifndef IBRUSHMANAGER_H
#define IBRUSHMANAGER_H
#include "IEntity.h"
#include "GOTypes.h"
class TBrushInfo
{
public:
	unsigned char unk0[4]; // m_collidesWith, TBitField
	int m_id;
	int m_collisionClass;

	TBrushInfo();
	void Prop_Serialize(TScriptDef* pDef);
};









































class IBrushManager : public IObject
{
public:
	INSTANCE_RTTI(IBrushManager, IObject)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IBrushManager();
	virtual bool Init();
	virtual void Event_TakeDamage(TEventParams_TakeDamage& params);
	virtual void Event_Bump(const TEventParams_Bump&, TEventOutput_Bump&);
	int m_startHandle; // +0x1d0
	int m_countHandle; // +0x1d4
	TArray<TBrushInfo> m_dBrushInfo; // +0x1d8
	TArray<int> m_dRemovedId; // +0x1e4
	TArray<TCollisionInterface*> m_dCollision; // +0x1f0
	static IBrushManager* s_pGlobalInstance;
	IBrushManager();
};

#endif
