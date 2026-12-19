#ifndef IDIALOGCONDITION_H
#define IDIALOGCONDITION_H

#include "ITrigger.h"










// IDialogCondition -- A named flag the dialogue scripts test; triggering it toggles, sets or clears it.
class IDialogCondition : public ITrigger
{
public:
	ENTITY_RTTI(IDialogCondition, ITrigger)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	static TScriptDef* GetClassScriptDef();
	IDialogCondition();
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual bool SerializeSaveGame(TArchive& archive);
	virtual void Prop_Serialize();
	const char* Description() { return *m_description; }
	bool State() { return m_bState; }

	bool m_bState; // +0x250
	TString m_description;
	unsigned int m_triggerMode;
};

#endif
