#ifndef IDAVINCIGAMESHELL_H
#define IDAVINCIGAMESHELL_H
class TFadingButtonPrompt;
#include "IDaVinciShell.h"
struct TRequestId
{
	TRequestId() { }
	TRequestId(int id) : m_id(id) { }
	int m_id;
};

struct TCombineItems
{
	TCombineItems()
	{
		m_destroyItem1OnCombine = true;
		m_destroyItem1OnCombine = true; // BUG: 001d9370 and 001d9378 both write item 1, leaving item 2 unset
	}
	TIDString m_item1;
	bool m_destroyItem1OnCombine;
	TIDString m_item2;
	bool m_destroyItem2OnCombine;
	TIDString m_resultItem;

	void XML_Serialize(TXMLPropertyFormatter& f);
};

struct TItemCombinations
{
	TArray<TCombineItems> m_combineItemList;
	void XML_Serialize(TXMLPropertyFormatter& f);
};

struct THealthScreenFX
{
	int m_lastPlayerHealth;
	bool m_steadyActive;
	bool m_burstActive;
	float m_steadyTime;
	float m_burstTime;
	float m_burstPeriod;
	float m_steadyPeriod;
	bool m_cinematicDisplay;

	void Tick(float elapsed);
};

class IDaVinciGameShell : public INewGuiManager
{
public:
	enum TGameHudState { STATE_None, STATE_Pushing, STATE_Popping };

	struct TGameHud
	{
		TGameHud() : m_request(STATE_None), m_gui(0), m_flags(0) { }

		TRequestId m_requestId;
		TGameHudState m_request;
		TNewGui* m_gui;
		unsigned int m_flags;
	};

	TRequestId OpenGameHud(TNewGui* gui, unsigned int flags);
	TRequestId OpenGameHud(const TIDString& guiName, unsigned int flags);
	TRequestId CloseGameHud(TNewGui* gui);
	TRequestId CloseGameHud(const TIDString& guiName);
	void SetGameHudState(unsigned int flags, bool close);
	void TickGameHuds(float elapsed);
	void PushGameHud(TNewGui* gui, unsigned int flags);
	void PopGameHud();
	bool IsGameHudActive(const TIDString& guiName) const;
	bool IsGameHudTransitioning() const;
	bool GetCombinationResult(TIDString& result, const TIDString& item1, bool& destroy1, const TIDString& item2, bool& destroy2);
	static IInstance* GetSingleton();
	IDaVinciGameShell();
	GUI_SCRIPT_RTTI(IDaVinciGameShell, INewGuiManager, false)
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~IDaVinciGameShell();
	virtual bool Init();
	virtual void Tick(const TGTickParams& params);
	virtual void PostRender(const TGRenderParams& params);
	virtual void InitInLevel();
	virtual void OnPopupMessageTerminated(TGuiPopupMessage* pPopupMessage);
	virtual const TRGBA& GetColor(int index) const;
	virtual TNewScreenItem* ConstructCustomScreenItems(TXMLPropertyFormatter& f, const char* name, TNewGui* pGui, TNewScreenItem* pParent);
	virtual void InitSounds();
	virtual void InitMusic();
	virtual void OnInGameReload();
	virtual void ScanInput();
	virtual bool InputAllowed(COMMAND, INPUT_STREAM inputStream);
	bool m_pauseScreenActive;
	TGameHud m_currentState;
	TArray<TGameHud> m_requestQueue;
	TArray<TGameHud> m_hudStack;
	localization::TTextModified m_controllerRemovedText;
	bool m_pauseDisabled;
	bool m_bLaunchingMap;
	bool m_bMapWasRestarted;
	bool m_bMapWasQuit;
	bool m_bInputScanDisabled;
	bool m_bForceInputScan;
	THealthScreenFX m_healthFX;
	float m_launchMapCountdown;
	TString m_mapToLaunch;
	TItemCombinations m_combinationTable;
	float m_cachedTimescale;
	int m_leftLimit;
	int m_rightLimit;
	TVector2 m_oldMousePos;
	static TFadingButtonPrompt* m_actionPrompt;
	static IDaVinciGameShell* m_instance;
	static IDaVinciGameShell* GetInstance() { return m_instance; }
	void RestartLevel();
	void QuitLevel();
};

#endif // IDAVINCIGAMESHELL_H
