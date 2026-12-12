#ifndef SHELLCRYPTOPUZZLE_H
#define SHELLCRYPTOPUZZLE_H

#include "ShellCommonScreenItems.h"








class ICryptoPuzzleTrigger : public IEntity
{
public:
	GUI_SCRIPT_RTTI(ICryptoPuzzleTrigger, IEntity, true)
	virtual void Prop_Serialize();
	virtual TScriptDef* GetScriptDef();
	virtual unsigned int GetScriptSize();
	virtual const char* GetScriptName() const;
	virtual ~ICryptoPuzzleTrigger();
	virtual bool Init();
	virtual void Trigger();
	virtual void SlayEd_QueryDrawInfo(TArray<TInstRenderData*>& dList);
	ICryptoPuzzleTrigger();
	TIDString m_cryptoText;
	IObject* m_pObjectToTriggerWhenComplete;
	IObject* m_pTriggerOnExit;
	IPuzzleHint* m_pPuzzleHint;
	bool m_canExitPuzzle;
};














class TShellCryptoBase : public TNewScreenItem
{
public:
	PROPERTY_RTTI(TShellCryptoBase, TNewScreenItem)
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnScreenSetFocus();
	virtual void OnScreenRemoveFocus();
	virtual int FindCharacter(TVector2& pos);
	TShellCryptoBase(TNewGui* pGui, TNewScreenItem* pParent);
	void SetCryptoText(const TString& cryptoText);

	virtual void* RemapLetter(char) { return 0; }
	virtual TRGBA& GetTextureColor(int index);
	static void CacheSymbols();
	static void CacheLetters();
	int GetIndexFromLetter(char letter);
	void* RemapLetterFromSymbol(int index);
	void* RemapLetterFromAlphabet(int index);
	void* m_cryptoLetterFrame;
	void* m_cryptoLetterSelected;
	void* m_cryptoTopLetterGlow;
	void* m_cryptoLetterGlow;
	void* m_cryptoUsedGlow;
	bool m_renderCryptoBox;
	unsigned char unk78[96]; // TSound m_soundMove
	unsigned char unkD8[96]; // TSound m_soundSelect
	int m_charSize;
	bool m_useCharOffset;
	int m_vertOffset;
	bool m_bWordWrap;
	bool m_bUseAlternateAlphabet;
	float m_pulseElapsed;
	TString m_cryptoText;
	int m_currentIndex;
	int m_lineIndex;
	int m_maxWidth;
	int m_lineWidth[10];
	int m_lineIndices[10];
	TRGBA m_normalLetterColor;
	TRGBA m_selectedLetterColor;
	TVector2 m_minCoord;
	TVector2 m_maxCoord;
	TVector2 m_mousePos;
	int m_mousePressed;
	bool m_canExitPuzzle;
	bool m_alphabetMoveMode;
};

class TLetterRemap
{
public:
	TLetterRemap() : m_bMapToSymbol(true), m_letterRemap(0) {}
	bool m_bMapToSymbol;
	int m_letterRemap;
};
























class TShellCryptoPuzzle : public TShellCryptoBase
{
public:
	GUI_XML_NAME("CryptoPuzzle")
	PROPERTY_RTTI(TShellCryptoPuzzle, TShellCryptoBase)
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void* RemapLetter(char letter);
	TShellCryptoPuzzle(TNewGui* pGui, TNewScreenItem* pParent);
	static TString ProcessText(TString text);
	void Trigger(const TString& cryptoText, IObject* pObjectToTriggerWhenComplete, IObject* pTriggerOnExit, IPuzzleHint* pPuzzleHint, bool puzzleExit);
	bool m_active;
	TLetterRemap m_dLetterRemap[27];
	IObject* m_pObjectToTriggerOnExit;
	IObject* m_pObjectToTriggerWhenComplete;
	IPuzzleHint* m_pPuzzleHint;
	bool m_bSolved;
};
















class TShellCryptoAlphabet : public TShellCryptoBase
{
public:
	GUI_XML_NAME("CryptoAlphabet")
	PROPERTY_RTTI(TShellCryptoAlphabet, TShellCryptoBase)
	virtual void Init();
	virtual void Render();
	virtual void Tick(float elapsed);
	virtual bool ProcessInput(COMMAND command, INPUT_STREAM inputStream);
	virtual void OnSetFocus();
	virtual int FindCharacter(TVector2& pos);
	virtual void* RemapLetter(char letter);
	virtual TRGBA& GetTextureColor(int index);
	TShellCryptoAlphabet(TNewGui* pGui, TNewScreenItem* pParent);
	TShellCryptoPuzzle* m_pPuzzle;
	TArray<TVector2> m_letterPos;
	TRGBA m_usedLetterColor;
	TRGBA m_usedSelectedLetterColor;
};

#endif // SHELLCRYPTOPUZZLE_H
