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

// The shell's menu sounds and music: one line per item, each in its own block (InitSounds and InitMusic of
// IDaVinciShell and IDaVinciGameShell record all of an item's statements on one line, with a local per item).
#define ADD_GUI_SOUND(name) \
	{ \
		TAudioItemManaged* sound = new TAudioItemManaged; \
		sound->m_layerType = TAudioItemManaged::ALT_SFX; \
		sound->m_triggerType = ATT_EVENT_TRIGGERED; \
		sound->m_params.m_b3D = false; \
		sound->Init(name, 0); \
		m_dGuiSounds.Add(sound); \
	}

#define ADD_GUI_MUSIC(name) \
	{ \
		TAudioItemManaged* music = new TAudioItemManaged; \
		music->m_layerType = TAudioItemManaged::ALT_MUSIC; \
		music->m_triggerType = ATT_EVENT_TRIGGERED; \
		music->m_params.m_minVolume = 80.0f; \
		music->m_params.m_maxVolume = 80.0f; \
		music->m_params.m_b3D = false; \
		music->Init(name, 0); \
		m_dGuiMusic.Add(music); \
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
	localization::TTextModified m_controllerRemovedText;
	TVector2 m_oldMousePos;
};

#endif // IDAVINCISHELL_H
