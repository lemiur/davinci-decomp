#ifndef STRUGGLEHUD_H
#define STRUGGLEHUD_H

#include "ShellCommonScreenItems.h"

class TDaVinciHealthBar;

class TAttackButtonIcon : public TButtonIcon
{
public:
	GUI_XML_NAME("AttackButtonIcon")
	PROPERTY_RTTI(TAttackButtonIcon, TButtonIcon)
	virtual void Init();
	TTextureScreenItem* m_buttonGlow;
	TAttackButtonIcon(TNewGui* gui, TNewScreenItem* parent);
};



class TDefendButtonIcon : public TAttackButtonIcon
{
public:
	GUI_XML_NAME("DefendButtonIcon")
	PROPERTY_RTTI(TDefendButtonIcon, TAttackButtonIcon)
	TDefendButtonIcon(TNewGui* gui, TNewScreenItem* parent);
};

class TStruggleHUD : public TGuiScreen
{
public:
	GUI_XML_NAME("StruggleHUD")
	PROPERTY_RTTI(TStruggleHUD, TGuiScreen)
	enum TGrappleGUIMode { };
	struct TGrappleGUICmdString
	{
		TGrappleGUICmdString() : m_numCommands(0) {}
		int m_numCommands;
		int m_commands[5];
	};
	virtual void Init();
	virtual void Tick(float elapsed);
	bool m_isDirectorInteractive;
	TString m_foregroundGUI;
	bool m_active;
	bool m_displaySplash;
	bool m_paused;
	int m_currentResult;
	TGrappleGUIMode m_mode;
	float m_modeTime;
	int m_currentCmd;
	int m_currentDefenseButton;
	int m_defenseModeButtons;
	bool m_lastDefenseButtonHit;
	TGrappleGUICmdString m_cmdString;
	TNewScreenItem* m_modes;
	TNewScreenItem* m_attackButtonContainer;
	TNewScreenItem* m_shoveButtonContainer;
	TNewScreenItem* m_escapeButtonContainer;
	TNewScreenItem* m_defenseButtonContainer;
	TFadingScreenItem* m_hubInfo;
	TNewScreenItem* m_hubAttackInfo;
	TNewScreenItem* m_hubShoveInfo;
	TNewScreenItem* m_hubEscapeInfo;
	TNewScreenItem* m_defenseInfo;
	TFadingScreenItem* m_hubSpark;
	TFadingScreenItem* m_attackSpark;
	TFadingScreenItem* m_greenTallySpark;
	TFadingScreenItem* m_redTallySpark;
	TFadingScreenItem* m_buddySplash;
	TTextureScreenItem* m_buttonArrow;
	TTextureScreenItem* m_throwArrow;
	TAttackButtonIcon* m_attackButtons[5];
	TDefendButtonIcon* m_defendButton;
	TTextureScreenItem* m_defendTallyIcons[5];
	bool m_inputActive;
	float m_mouseSlopTime;
	bool m_lockOutControl;
	TDaVinciHealthBar* m_healthBar;
	int m_validCmd;
	float m_attackHudElapsed;
	float m_counterElapsed;
	float m_attackMoveTime;
	float m_lineScale;
	float m_prevScale;
	int m_bottomLineOffset;
	int m_maxArrowOffset;
	int m_dotCounter;
	int m_attackButtonCounter;
	int m_sizeOfAttackString;
	TTextureScreenItem* m_bottomLine;
	TTextureScreenItem* m_leftArrow;
	TTextureScreenItem* m_rightArrow;
	TArray<TTextureScreenItem*> m_dots;
	bool m_finishedAnimating;
	void LeaveMode();
	void DisplayDefendButton(float time, int cmd);
	void AnimateSmallBarHUD(float elapsed);
	void EnterDefendMode(int numberOfButtons);
	void EnterStealthMode(bool showText);
	void EnterEscapeMode();
	void EnterShoveMode();
	void AnimateAttackHUD(float elapsed);
	void EnterAttackMode(float time, const TGrappleGUICmdString& cmdString);
	void Close();
	void Open(bool);
	void Unpause();
	void Pause(bool lockOut, int validCmd);
	TStruggleHUD(TNewGui* gui, TNewScreenItem* parent);
};















class TStruggleHUDManager
{
public:
	TStruggleHUDManager() : m_gui(0), m_hud(0) {}
	static TStruggleHUDManager* m_instance;
	static bool Initialize();
	static void Tick(float);
	static TStruggleHUD* GetHUD() { return m_instance->m_hud; }
	TNewGui* m_gui;
	TStruggleHUD* m_hud;
};

#endif // STRUGGLEHUD_H
