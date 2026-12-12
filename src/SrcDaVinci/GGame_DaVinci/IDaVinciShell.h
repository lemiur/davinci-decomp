#ifndef IDAVINCISHELL_H
#define IDAVINCISHELL_H

#include "INewGuiManager.h"
extern TRGBA GUI_TEXT_COLORS[17];

#define CREATE_SCREEN_ITEM(Type) \
	if (StrICmp(name, Type::XML_GetName()) == 0) \
	{ \
		Type* item = new Type(pGui, pParent); \
		item->XML_Serialize(f); \
		return item; \
	}













































































class IDaVinciShell : public INewGuiManager
{
public:
	GUI_SCRIPT_RTTI(IDaVinciShell, INewGuiManager, false)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IDaVinciShell();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void OnSwitchedGui(TNewGui* pPreviousGui, TNewGui* pNextGui);
	virtual void BeginShellSession();
	virtual void EndShellSession();
	virtual const TRGBA& GetColor(int index) const;
	virtual TNewScreenItem* ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, TNewGui* pGui, TNewScreenItem* pParent);
	virtual void InitSounds();
	virtual void InitMusic();
	virtual void ScanInput();
	virtual bool InputAllowed(COMMAND command, INPUT_STREAM inputStream);
	static IInstance* GetSingleton();
	IDaVinciShell();
	unsigned char unk260[8]; // TTextModified m_controllerRemovedText
	TVector2 m_oldMousePos;
};

#endif // IDAVINCISHELL_H
