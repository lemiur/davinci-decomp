#ifndef IALLIEDNPCCONTROL_H
#define IALLIEDNPCCONTROL_H
#include "ITrigger.h"
class ICharacterDaVinci;








class IAlliedNPCControl : public ITrigger
{
public:
	ENTITY_RTTI(IAlliedNPCControl, ITrigger)
	virtual void SerializeProperties(TArchive& aArchive);
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual void Trigger();
	ICharacterDaVinci* m_pCharacter; // +0x250
	bool m_bAllowStayAbility; // +0x254
	bool m_bAllowFollowAbility; // +0x255
	bool m_bAllowCharacterSwitching; // +0x256
	IAlliedNPCControl();
};

#endif // IALLIEDNPCCONTROL_H
