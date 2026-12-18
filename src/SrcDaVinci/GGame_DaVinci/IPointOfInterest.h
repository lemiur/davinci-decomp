#ifndef IPOINTOFINTEREST_H
#define IPOINTOFINTEREST_H
#include "IEntity.h"
class ICharacter;


class IPointOfInterest : public IEntity
{
public:
	ENTITY_RTTI(IPointOfInterest, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Ghost();
	virtual void UnGhost();
	virtual void PostRender(const TGRenderParams& params);
	float m_radius; // +0x1e0
	int m_priority; // +0x1e4
	bool m_playerLooksAt; // +0x1e8
	TArray<ICharacter*> m_CharactersInterest; // +0x1ec DWARF: element type not recorded
	TArray<IObject*> m_lookTrigger; // +0x1f8 DWARF: element type not recorded
	TArray<IObject*> m_releaseTrigger; // +0x204 DWARF: element type not recorded
	float m_time; // +0x210
	float m_resetTime; // +0x214
	bool m_onTriggerOnce; // +0x218
	bool m_offTriggerOnce; // +0x219
	bool m_onTriggered; // +0x21a
	bool m_offTriggered; // +0x21b
	int m_state; // +0x21c
	float m_timer; // +0x220
	float m_resetTimer; // +0x224
	void StopTracking(ICharacter*);
	void StartTracking(ICharacter*);
	bool CanTrack(ICharacter* pCharacter);
	void ReleaseHeadTracking();
	IPointOfInterest();
	static TScriptDef* GetClassScriptDef();
};

#endif // IPOINTOFINTEREST_H
