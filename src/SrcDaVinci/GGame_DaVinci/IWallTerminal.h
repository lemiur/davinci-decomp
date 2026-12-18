#ifndef IWALLTERMINAL_H
#define IWALLTERMINAL_H
#include "IEntity.h"
#include "Types_Instance.h"
#include "KeyboardHUD.h"
class IPuzzleHint;










class IWallTerminal : public IEntity
{
public:
	ENTITY_RTTI(IWallTerminal, IEntity)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual bool Init();
	virtual void Trigger();
	virtual void UnTrigger();
	virtual void Tick(const TGTickParams& params);
	virtual void InitInLevel();
	bool m_isActive; // +0x1e0
	bool m_buttonThroughTextActive; // +0x1e1
	IObject* m_triggerWhenComplete; // +0x1e4
	IPuzzleHint* m_pPuzzleHint; // +0x1e8
	TString m_solution; // +0x1ec
	KeyboardMode m_keyboardMode; // +0x1f0
	bool m_keyboardShowing; // +0x1f4
	TSound m_soundKeyEnter; // +0x1f8
	TString ProcessText(TString text);
	IWallTerminal();
};

TString RemapPuzzleString(TString text);

#endif // IWALLTERMINAL_H
