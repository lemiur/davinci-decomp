#ifndef DAVINCICOMMONHUD_H
#define DAVINCICOMMONHUD_H

#include "ShellCommonScreenItems.h"
enum CombatHUDType { };
class TDaVinciCommonHUD : public TGuiScreen
{
public:
	GUI_XML_NAME("DaVinciCommonHUD")
	PROPERTY_RTTI(TDaVinciCommonHUD, TGuiScreen)
	virtual void Init();
	virtual void Tick(float elapsed);
	bool m_isShowing;
	bool m_fadeDown;
	bool m_showMove;
	bool m_isDifferentHudVisible;
	CombatHUDType m_combatType;
	TString m_guiString;
	TFadingScreenItem* m_spark;
	TFadingScreenItem* m_screen;
	TString GetHudType() { return m_guiString; }
	TFadingScreenItem* m_prevScreen;
	void Hide(bool fadeDown);
	void Show(const char* screen, bool showMove, CombatHUDType combatHudType);
	void ButtonPressed(int cmd);
	TDaVinciCommonHUD(TNewGui* gui, TNewScreenItem* parent);
};

class TDaVinciCommonHUDManager // size 0x8, defined in DaVinciCommonHUD.cpp
{
public:
	static TDaVinciCommonHUDManager* m_instance;
	static bool Initialize();
	TNewGui* m_gui;
	TDaVinciCommonHUD* m_hud;
};

#endif // DAVINCICOMMONHUD_H
