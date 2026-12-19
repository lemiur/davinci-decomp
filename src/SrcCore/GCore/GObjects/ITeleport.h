#ifndef ITELEPORT_H
#define ITELEPORT_H
#include "IEntity.h"

class ICharacter;













// ITeleportTarget -- Moves a character (the player when none is set) here when triggered.
class ITeleportTarget : public IEntity
{
public:
	virtual TScriptDef* GetScriptDef();
	ENTITY_RTTI(ITeleportTarget, IEntity)
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	ITeleportTarget();
	virtual ~ITeleportTarget();
	virtual bool Init();
	virtual void Trigger();
	virtual void Prop_Serialize();
	virtual void TeleportCharacter(ICharacter* pCharacter, bool bResetSequence);
	virtual ICharacter* GetCharacter() const;

	bool m_affectRotation; // +0x1e0
	bool m_teleportCamera;
	IObject* m_pCharacter;
	int m_triggeredCount;
	bool m_bSnapToGround;
	bool m_bResetSequence;
};

#endif
