#ifndef PUZZLEHUD_H
#define PUZZLEHUD_H
#include "InstanceManager.h"
#include "INewGuiManager.h"
#include "ShellCommonScreenItems.h"
class TPuzzleHUD : public TGuiScreen
{
public:



	GUI_XML_NAME("PuzzleHUD")
	PROPERTY_RTTI(TPuzzleHUD, TGuiScreen)
	virtual void Init();
	virtual void Tick(float elapsed);
	virtual void TransitionTick(float elapsed);
	virtual void StartTransitionIn();
	virtual void OnTransitionInCompleted();
	virtual void OnTransitionOutCompleted();
	virtual void StartTransitionOut();
	TNewScreenItem* m_puzzleFrame;
	TNewScreenItem* m_sideBars;
	TNewScreenItem* m_pointersOn;
	TNewScreenItem* m_puzzleControls;
	bool m_isActive;
	TString m_currentPuzzle;
	bool m_cutSceneWasRunning;
	void Hide(bool modal);
	void Show(const char* puzzleName, bool modal, bool pauseGame, bool ignorePauseScan, bool disableControllerInput);
	TPuzzleHUD(TNewGui* gui, TNewScreenItem* parent);
};

class TPuzzleHUDManager
{
public:
	static bool Initialize();
	static TPuzzleHUDManager* m_instance;
	static TPuzzleHUD* GetHUD() { return m_instance->m_hud; }
	static TNewGui* GetGui() { return m_instance->m_gui; }
	TNewGui* m_gui;
	TPuzzleHUD* m_hud;
};

inline TProperty* Prop_AddPuzzleHint(TScriptDef& scriptDef, IPuzzleHint*& field) // reconstructed name: game-side wrapper; every Puzzle Hint Object registration inlines through one layer more than the other properties
{
	return scriptDef.Prop_AddInst<IPuzzleHint>("Puzzle Hint Object", field, 0);
}

#endif // PUZZLEHUD_H
