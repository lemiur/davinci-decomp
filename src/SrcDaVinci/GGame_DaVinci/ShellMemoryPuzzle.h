#ifndef SHELLMEMORYPUZZLE_H
#define SHELLMEMORYPUZZLE_H

#include "ShellCryptoPuzzle.h"
class TShellMemoryPuzzleUnscrambledText;

// Defined in IWallTerminal.cpp, whose header does not declare it yet.
TString RemapPuzzleString(TString text);



class IMemoryPuzzleTrigger : public IEntity
{
public:
	GUI_SCRIPT_RTTI(IMemoryPuzzleTrigger, IEntity, true)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;

	virtual bool Init();
	virtual void Trigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	IMemoryPuzzleTrigger();
	TIDString m_scrambledText;
	TIDString m_unscrambledText;
	bool m_canPuzzleExit;
	IObject* m_pObjectToTriggerWhenComplete;
	IPuzzleHint* m_pPuzzleHint;
};


class TShellMemoryPuzzleScrambledText : public TShellCryptoBase
{
public:
	GUI_XML_NAME("ScrambledText")
	PROPERTY_RTTI(TShellMemoryPuzzleScrambledText, TShellCryptoBase)
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void* RemapLetter(char letter);
	virtual TRGBA& GetTextureColor(int index);
	TShellMemoryPuzzleScrambledText(TNewGui* pGui, TNewScreenItem* pParent);
	TString ProcessText(TString text);
	void Trigger(const TString& scrambledText, const TString& completeText, IObject* pTriggerWhenComplete, IPuzzleHint* pPuzzleHint, bool puzzleExit);
	int m_lettersUsed;
	TRGBA m_usedColor;
	TRGBA m_usedSelectedColor;
	TString m_unscrambledString;
	TString m_scrambledString;
	TString m_clueString;
	unsigned char m_dLettersUsed[100];
	int m_numOfSpaces;
	IObject* m_pTriggerWhenComplete;
	IPuzzleHint* m_pPuzzleHint;
	TShellMemoryPuzzleUnscrambledText* m_pUnscrambledText;
	TTextScreenItem* m_pPuzzleSolvedText;
	float m_clueCountdown;
	unsigned short m_currentClueIndex;
	unsigned short m_timesPressedClueButton;
	unsigned short m_trueClueIndex;
	bool m_bClueRendering;
	bool m_bSolved;
	TButtonPrompt* m_actionText;
	TButtonPrompt* m_deleteButton;
	void* m_letterFrameBottom;
	void* m_letterFrameTop;
	void* m_letterCellFrame;
	void* m_letterCellFrameBottom;
	void* m_letterGlow;
	void* m_letterGlowBottom;
	void SelectLetter(unsigned char letter) // name not recorded
	{
		for (int i = 0; i < m_cryptoText.Length(); i++)
			if (letter == m_cryptoText[i])
				m_currentIndex = i;
	}
};

















class TShellMemoryPuzzleUnscrambledText : public TShellCryptoBase
{
public:
	GUI_XML_NAME("UnscrambledText")
	PROPERTY_RTTI(TShellMemoryPuzzleUnscrambledText, TShellCryptoBase)
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void* RemapLetter(char letter);
	virtual TRGBA& GetTextureColor(int index);
	TShellMemoryPuzzleUnscrambledText(TNewGui* pGui, TNewScreenItem* pParent);
	TString ProcessText(TString text);
	void Reset();
	void Delete();
	TString m_currentString;
	TString m_unscrambledString;
	int m_dLetterRemap[100];
	TShellMemoryPuzzleScrambledText* m_pScrambledText;
	char m_currentLetter;
	int m_activeIndex;
	TButtonPrompt* m_actionText;
	TButtonPrompt* m_deleteButton;
	void* m_letterFrameBottom;
	void* m_letterFrameTop;
	void* m_letterCellFrame;
	void* m_letterCellFrameBottom;
	void* m_letterGlow;
	void* m_letterGlowBottom;
};

#endif // SHELLMEMORYPUZZLE_H
