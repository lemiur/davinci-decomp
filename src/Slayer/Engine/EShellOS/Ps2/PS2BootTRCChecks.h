#ifndef PS2BOOTTRCCHECKS_H
#define PS2BOOTTRCCHECKS_H

#include "ps2MemoryCard.h"
#include "stdMemory.h"

class TDefaultMultiLine
{
public:
	unsigned char* m_dLines[16];
	int m_nLines;
	unsigned char* m_text;
	float m_charWidth;
	float m_charScale;
	// TDefaultMultiLine
	TDefaultMultiLine() : m_nLines(0), m_text(0), m_charWidth(1.0f), m_charScale(1.0f) {}
	// ~TDefaultMultiLine
	~TDefaultMultiLine() { ClearText(); }
	void ClearText();
	void Set(const unsigned char* pData, int textLength, float maxWidth, float charWidth, float scale);
};

class TETexture;

class TPS2BootTRCCheck
{
public:
	TPS2BootTRCCheck(unsigned char numCardsToCheck, const char* directoryRoot, bool haveAutosave);
	~TPS2BootTRCCheck();
	bool DisplayAutoSaveMessage();
	bool RunProcess(TPS2MemCard::MemCardBootError& error, int& freeSpace);

private:
	void CheckCards(TPS2MemCard::MemCardBootError& error, int& freeSpace);
	bool HasValidSave();
	bool IsControllerConnected();
	void FormatInsufficientSpaceMsg();
	void FormatNoMemoryCardMsg();
	unsigned int PollInput(bool& crossPressed, bool& circlePressed);
	void DrawBackdropQuadrant(TETexture* pTexture, float xPos, float yPos, float width, float height);
	void RenderControllerWarning();
	void RenderMemCardWarning();
	void RenderAutosaveNotice();

	char m_directoryRoot[32];
	TETexture* m_msgBackdrop[8];
	unsigned char m_numCardsToCheck;
	bool m_haveAutosave;
	float m_charWidth;
	float m_textScale;
	float m_promptScale;
	TDefaultMultiLine m_text;
	void* m_pFont;
	TETexture* m_fontTexture;
};

#endif
