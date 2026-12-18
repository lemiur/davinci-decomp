#ifndef ITRIGGERACTION_H
#define ITRIGGERACTION_H
#include "ITrigger.h"
class ICharacterDaVinci;
#include "GO.h"
class ITriggerAction : public ITrigger
{
public:
	ENTITY_RTTI(ITriggerAction, ITrigger)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	ICharacterDaVinci* m_character; // +0x250
	unsigned int m_characterID; // +0x254
	unsigned int m_actionType; // +0x258
	ITriggerAction();
	enum ActionType { DISTRACT = 0, BEGINDRAG = 1, KNOCKOUT = 2 };
	static void TriggerAll(ActionType actionType, int characterID);
	static ICharacterDaVinci* m_curCharacter;
	static unsigned int m_curActionType;
};

#endif
