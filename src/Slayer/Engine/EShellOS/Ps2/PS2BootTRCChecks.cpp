// Boot warning text and presentation.
#include "PS2BootTRCChecks.h"
#include "ps2main.h"
// ClearText -- Release the previous text buffer before wrapping new text.
void TDefaultMultiLine::ClearText()
{
	delete m_text; // QUIRK: scalar delete follows array allocation.
	m_text = 0;
}

unsigned int controllerWarningHack;
bool IsNoSelected = true;
bool HasDisplayAutoSave;
// CheckCards -- Stop at the first port that fails a boot check.
inline void TPS2BootTRCCheck::CheckCards(TPS2MemCard::MemCardBootError& error, int& freeSpace)
{
	for (int i = 0; i < m_numCardsToCheck; i++)
	{
		error = TPS2MemCard::MemCardPortBootCheck(PS2BOOTPARAMS::memCardSaveSize, i, m_directoryRoot, freeSpace);
		if (error == TPS2MemCard::ERR_NOCARD || error == TPS2MemCard::ERR_UNFORMATTEDCARD)
			return;
		if (error == TPS2MemCard::ERR_NOFREESPACE)
			return;
	}
	error = TPS2MemCard::ERR_NONE;
}
// HasValidSave
inline bool TPS2BootTRCCheck::HasValidSave()
{
	for (int i = 0; i < m_numCardsToCheck; i++)
		if (TPS2MemCard::ValidSavesExists(i, m_directoryRoot))
			return true;

	return false;
}

// static localization::TText GetBootText(const char* id)
// {
// 	return IStandard->base.pIF->pStringTable->GetName(TIDStringLiteral(id), 0);
// }

// inline bool TPS2BootTRCCheck::IsControllerConnected()
// {
// 	unsigned int state;
// 	gI->pInput->GetControllerState(&state);
// 	if (state & 3)
// 		return true;

// 	localization::TText t = GetBootText("IDS_SHELL_CONTROLLER_CONNECT");
// 	m_text.Set(t.UnicodeString(), t.Length(), 400.0f, m_charWidth, m_textScale);
// 	return false;
// }

// static inline void FlushInput(bool& crossPressed, bool& circlePressed)
// {
// 	crossPressed = circlePressed = false;
// 	for (unsigned int i = 0; i < 8; i++)
// 		gI->pInput->Update(1);
// }

// TDefaultMultiLine::Set
void TDefaultMultiLine::Set(const unsigned char* pData, int textLength, float maxWidth, float charWidth, float scale) // NONMATCHING: bytes exact, allocation size and wrapping branches have different line rows
{
	m_nLines = 0;
	m_charWidth = charWidth;
	m_charScale = scale;


	ClearText();










	m_text = new unsigned char[++textLength];
	MemCpy(m_text, pData, textLength);

	float lineWidth = 0.0f;
	unsigned char* lastSpace = m_text;
	unsigned char* startChar = m_text;
	unsigned char* currChar = m_text;


	bool done = false;
	float scaledCharWidth = m_charWidth * m_charScale;

	while (!done)
	{
		if (*currChar == ' ')
			lastSpace = currChar;



		lineWidth += scaledCharWidth;


		if (!*currChar)
		{
			m_dLines[m_nLines++] = startChar;
			done = true;
		}
		else if (*currChar == '\\' && currChar[1] == 'n')
		{
			*lastSpace = 0;
			m_dLines[m_nLines++] = startChar;
			startChar = lastSpace + 3;
			lineWidth = 0.0f;
			currChar = startChar;

		}
		else if (lineWidth > maxWidth)
		{



			*lastSpace = 0;
			m_dLines[m_nLines++] = startChar;
			startChar = lastSpace + 1;
			lineWidth = 0.0f;
			currChar = startChar;
		}

		currChar++;
	}
}














// TPS2BootTRCCheck::TPS2BootTRCCheck(unsigned char numCardsToCheck, const char* directoryRoot, bool haveAutosave) // NONMATCHING: needs TEInterface language, texture, renderer and resource members in EGInterface.h
// 	: m_numCardsToCheck(numCardsToCheck)
// {
// 	char textureFilename[128];

// 	for (unsigned int i = 0; i < 6; i++)
// 	{
// 		sprintf(textureFilename, "interfc\\front_end\\ps2_boot_message\\ps2_boot_%c.st2", 'a' + i);
// 		m_msgBackdrop[i] = static_cast<TETexture*>(gI->pRes->Lock(TFileName(textureFilename, CaseType(1)), 0, 0));
// 	}

// 	m_msgBackdrop[6] = static_cast<TETexture*>(gI->pRes->Lock(TFileName("interfc\\front_end\\ps2_boot_message\\ps2_boot_d2.st2", CaseType(1)), 0, 0));

// 	m_msgBackdrop[7] = static_cast<TETexture*>(gI->pRes->Lock(TFileName("interfc\\front_end\\ps2_boot_message\\ps2_boot_d3.st2", CaseType(1)), 0, 0));


















// 	TTextReaderParams textparams(" ", "", " ", "");
// 	TString textFileName("Interfc\\fonts\\font_arial");
// 	TString fontFileName("Interfc\\fonts\\font_arial");

// 	m_promptScale = 1.0f;
// 	m_textScale = 1.0f;
// 	m_charWidth = 9.0f;


// 	if (StrCmp(IStandard->base.pIF->pLanguageString_text, "_JPN") == 0)
// 	{
// 		textFileName = "Interfc\\fonts\\font_japanese";
// 		fontFileName = "Interfc\\fonts\\font_japanese";
// 		m_promptScale = 1.5f;
// 		m_charWidth = 16.0f;


// 		textFileName.Append("_ps2");
// 		fontFileName.Append("_ps2");

// 	}
// 	else if (StrCmp(IStandard->base.pIF->pLanguageString_text, "_KOR") == 0)
// 	{
// 		textFileName = "Interfc\\fonts\\font_korean";
// 		fontFileName = "Interfc\\fonts\\font_korean";
// 		m_promptScale = 1.5f;
// 		m_charWidth = 16.0f;


// 		textFileName.Append("_ps2");
// 		fontFileName.Append("_ps2");

// 	}
// 	else if (StrCmp(IStandard->base.pIF->pLanguageString_text, "_TCH") == 0)
// 	{
// 		textFileName = "Interfc\\fonts\\font_chinese";
// 		fontFileName = "Interfc\\fonts\\font_chinese";
// 		m_promptScale = 1.5f;
// 	}

// 	textFileName.Append(".txt");




// 	int textureWidth;
// 	int textureHeight;
// 	m_fontTexture = StdGetInterface()->base.pIF->pTexture->Load(TFileName(fontFileName, CaseType(1)), &textureWidth, &textureHeight, true, true, true);

// 	TTextReader* reader = new TTextReader(TFileName(textFileName, CaseType(1)), textparams);

// 	m_pFont = StdGetInterface()->base.pIF->pRenderExt->Font_CreateFromFile(m_fontTexture, reader, m_promptScale);




















// 	if (directoryRoot)
// 	{
// 		StrCpy(m_directoryRoot, directoryRoot);
// 	}

//
// 	m_haveAutosave = haveAutosave;
// }


// TPS2BootTRCCheck::~TPS2BootTRCCheck() // NONMATCHING: needs TEInterface texture, font and resource members in EGInterface.h
// {








// 	PS2BOOTPARAMS::TRCBootChecks = false;
// 	sceGsSyncPath(0, 0);

// 	for (unsigned int i = 0; i < 8; i++)
// 		gI->pRes->Unlock(m_msgBackdrop[i]);

// 	StdGetInterface()->base.pIF->pTexture->Release(m_fontTexture);
// 	m_fontTexture = 0;


// 	StdGetInterface()->base.pIF->pRenderExt->Font_Destroy(m_pFont);
// 	m_pFont = 0;
// }




// bool TPS2BootTRCCheck::DisplayAutoSaveMessage() // NONMATCHING: needs TEInterface::pInput and controller state in EGInterface.h and input.h
// {
// 	if (m_haveAutosave && !HasDisplayAutoSave)
// 	{
// 		bool crossPressed = false, circlePressed = false;

// 		unsigned int numFrame = 0;
// 		for (;;)
// 		{
// 			gI->pInput->Update(1);

// 			if (!IsControllerConnected())
// 			{
// 				RenderControllerWarning();
// 				continue;
// 			}


// 			RenderAutosaveNotice();


// 			if (numFrame > 30)
// 				PollInput(crossPressed, circlePressed);

// 			if (crossPressed)
// 			{




// 				HasDisplayAutoSave = true;
// 				break;
// 			}

// 			numFrame++;
// 		}
// 	}
// 	return true;
// }
















// bool TPS2BootTRCCheck::RunProcess(TPS2MemCard::MemCardBootError& error, int& freeSpace) // NONMATCHING: needs input updates and controller state from EGInterface.h and input.h
// {






// 	if (!PS2BOOTPARAMS::TRCBootChecks)
// 	{
// 		return true;
// 	}

// 	IsNoSelected = true;



// 	bool crossPressed = false, circlePressed = false;
// 	bool bExitBootMessage = false;

// 	gI->pInput->Update(1);
// 	while (!IsControllerConnected())
// 	{
// 		if (controllerWarningHack < 10)
// 		{
// 			controllerWarningHack++;
// 			gI->pInput->Update(1);
// 			continue;
// 		}

// 		RenderControllerWarning();
// 		gI->pInput->Update(1);
// 	}


// 	FlushInput(crossPressed, circlePressed);

// 	DisplayAutoSaveMessage();



// 	CheckCards(error, freeSpace);

// 	FlushInput(crossPressed, circlePressed);



// 	while (!bExitBootMessage)
// 	{
// 		switch (error)
// 		{
// 		case TPS2MemCard::ERR_NOCARD:
// 		{
// 			bool exitNoMemoryMenu = false;

// 			IsNoSelected = true;

// 			while (!exitNoMemoryMenu)
// 			{
// 				gI->pInput->Update(1);

// 				if (!IsControllerConnected())
// 				{
// 					RenderControllerWarning();
// 					continue;
// 				}


// 				FormatNoMemoryCardMsg();
// 				RenderMemCardWarning();


// 				unsigned int direction;
// 				direction = PollInput(crossPressed, circlePressed);

// 				if (direction)
// 				{
// 					if (IsNoSelected)
// 					{
// 						if (direction == 1)
// 							IsNoSelected = false;
// 					}
// 					else if (direction == 2)
// 						IsNoSelected = true;
// 				}


// 				if (crossPressed)
// 				{
// 					if (!IsNoSelected)
// 					{
// 						exitNoMemoryMenu = true;
// 						bExitBootMessage = true;
// 					}
// 					else
// 					{
// 						exitNoMemoryMenu = true;

// 						CheckCards(error, freeSpace);
// 					}
// 				}

// 			}

// 			IsNoSelected = true;

// 			break;
// 		}




// 		case TPS2MemCard::ERR_NONE:
// 		case TPS2MemCard::ERR_UNFORMATTEDCARD:
// 			bExitBootMessage = true;
// 			break;

// 		case TPS2MemCard::ERR_NOFREESPACE:
// 			if (!HasValidSave())
// 			{
// 				bool done = false;

// 				DisplayAutoSaveMessage();

// 				FlushInput(crossPressed, circlePressed);

// 				CheckCards(error, freeSpace);

// 				if (error != TPS2MemCard::ERR_NOFREESPACE)
// 				{
// 					bExitBootMessage = true;
// 					break;
// 				}


// 				if (HasValidSave())
// 				{
// 					bExitBootMessage = true;
// 					break;
// 				}



// 				IsNoSelected = true;

// 				while (!done)
// 				{


// 					gI->pInput->Update(1);

// 					if (!IsControllerConnected())
// 					{
// 						RenderControllerWarning();
// 						continue;
// 					}


// 					FormatInsufficientSpaceMsg();
// 					RenderMemCardWarning();


// 					unsigned int direction;
// 					direction = PollInput(crossPressed, circlePressed);

// 					if (direction)
// 					{
// 						if (IsNoSelected)
// 						{
// 							if (direction == 1)
// 								IsNoSelected = false;
// 						}
// 						else if (direction == 2)
// 							IsNoSelected = true;
// 					}



// 					if (crossPressed)
// 					{
// 						if (!IsNoSelected)
// 						{
// 							done = true;


// 							DisplayAutoSaveMessage();


// 							bExitBootMessage = true;
// 						}
// 						else
// 						{


// 							bool bExitRetry = false;

// 							while (!bExitRetry)
// 							{
// 								CheckCards(error, freeSpace);

// 								switch (error)
// 								{
// 								case TPS2MemCard::ERR_NOFREESPACE:



// 									if (HasValidSave())
// 									{
// 										done = true;
// 										DisplayAutoSaveMessage();
// 										bExitBootMessage = true;
// 									}

// 									bExitRetry = true;
// 									break;

// 								case TPS2MemCard::ERR_NOCARD:
// 								{
// 									bool exitNoMemoryMenu = false;

// 									IsNoSelected = true;

// 									while (!exitNoMemoryMenu)
// 									{
// 										gI->pInput->Update(1);

// 										if (!IsControllerConnected())
// 										{
// 											RenderControllerWarning();
// 											continue;
// 										}


// 										FormatNoMemoryCardMsg();
// 										RenderMemCardWarning();


// 										unsigned int direction;
// 										direction = PollInput(crossPressed, circlePressed);

// 										if (direction)
// 										{
// 											if (IsNoSelected)
// 											{
// 												if (direction == 1)
// 													IsNoSelected = false;
// 											}
// 											else if (direction == 2)
// 												IsNoSelected = true;
// 										}


// 										if (crossPressed)
// 										{
// 											if (!IsNoSelected)
// 											{
// 												exitNoMemoryMenu = true;
// 												done = true;
// 												bExitRetry = true;
// 											}
// 											else
// 											{
// 												exitNoMemoryMenu = true;
// 											}
// 										}


// 									}

// 									IsNoSelected = true;

// 									break;
// 								}

// 								case TPS2MemCard::ERR_NONE:
// 								case TPS2MemCard::ERR_UNFORMATTEDCARD:
// 									done = true;
// 									DisplayAutoSaveMessage();
// 									bExitBootMessage = true;
// 									bExitRetry = true;
// 									break;
// 								}


// 							}
// 						}
// 					}

// 				}
// 			}
// 			else
// 			{
// 				DisplayAutoSaveMessage();
// 				bExitBootMessage = true;
// 			}
// 			break;




// 		}
// 	}


// 	FlushInput(crossPressed, circlePressed);

// 	return true;
// }




























































// void TPS2BootTRCCheck::FormatInsufficientSpaceMsg() // NONMATCHING: needs TStringTable::GetName and localization::TText in StdGlobalIDStringTable.h
// {






































// 	unsigned char errorString[512];
// 	MemSet(errorString, 0, sizeof(errorString));

// 	unsigned char tmpBuff[512];
// 	MemSet(tmpBuff, 0, sizeof(tmpBuff));
// 	localization::TText t = GetBootText("IDS_SHELL_NOT_ENOUGH_SPACE");
// 	MemCpy(tmpBuff, t.UnicodeString(), t.Length() + 1);

// 	unsigned char* pReadChar = tmpBuff;
// 	unsigned char* pWriteChar = errorString;
// 	while (*pReadChar)
// 	{
// 		if (*pReadChar == '%')
// 		{
// 			unsigned char textNum[5];


// 			unsigned char* fmt = textNum + 5;



// 			for (unsigned int num = (unsigned char)PS2BOOTPARAMS::memCardSaveSize; num; num /= 10)
// 				*--fmt = (unsigned short)(num % 10) + '0';

// 			int length = textNum + 5 - fmt;
// 			MemCpy(pWriteChar, fmt, length);
// 			pWriteChar += length;
// 			pReadChar += 2;
// 		}

// 		*pWriteChar++ = *pReadChar++;
// 	}


// 	m_text.Set(errorString, pWriteChar - errorString, 400.0f, m_charWidth, m_textScale);
// }


// void TPS2BootTRCCheck::FormatNoMemoryCardMsg() // NONMATCHING: needs TStringTable::GetName and localization::TText in StdGlobalIDStringTable.h
// {






































// 	unsigned char errorString[512];
// 	MemSet(errorString, 0, sizeof(errorString));

// 	unsigned char tmpBuff[512];
// 	MemSet(tmpBuff, 0, sizeof(tmpBuff));
// 	localization::TText t = GetBootText("IDS_SHELL_NO_MEMORY_CARD_CHOICE");
// 	MemCpy(tmpBuff, t.UnicodeString(), t.Length() + 1);

// 	unsigned char* pReadChar = tmpBuff;
// 	unsigned char* pWriteChar = errorString;
// 	while (*pReadChar)
// 	{
// 		if (*pReadChar == '%')
// 		{
// 			unsigned char textNum[5];


// 			unsigned char* fmt = textNum + 5;



// 			for (unsigned int num = (unsigned char)PS2BOOTPARAMS::memCardSaveSize; num; num /= 10)
// 				*--fmt = (unsigned short)(num % 10) + '0';

// 			int length = textNum + 5 - fmt;
// 			MemCpy(pWriteChar, fmt, length);
// 			pWriteChar += length;
// 			pReadChar += 2;
// 		}

// 		*pWriteChar++ = *pReadChar++;
// 	}


// 	m_text.Set(errorString, pWriteChar - errorString, 400.0f, m_charWidth, m_textScale);
// }




// unsigned int TPS2BootTRCCheck::PollInput(bool& crossPressed, bool& circlePressed) // NONMATCHING: needs TEInterface::pInput in EGInterface.h and the controller accessor in input.h
// {
// 	unsigned int direction = 0;

// 	crossPressed = false;
// 	circlePressed = false;

// 	for (unsigned int i = 0; i < 2; i++)
// 	{
// 		TInputDevice* device = gI->pInput->GetDevice(i);

// 		if (device)
// 		{
// 			if (device->GetObjectState(INPUT_OBJECT(2), 14)->m_lOn)
// 			{
// 				crossPressed = true;
// 			}
// 			else if (device->GetObjectState(INPUT_OBJECT(2), 13)->m_lOn)
// 			{
// 				circlePressed = true;
// 			}

// 			if (device->GetObjectState(INPUT_OBJECT(2), 5)->m_lOn)
// 			{
// 				direction = 2;
// 			}
// 			else if (device->GetObjectState(INPUT_OBJECT(2), 7)->m_lOn)
// 			{
// 				direction = 1;
// 			}
// 		}
// 	}

// 	return direction;
// }



// void TPS2BootTRCCheck::DrawBackdropQuadrant(TETexture* pTexture, float xPos, float yPos, float width, float height) // NONMATCHING: needs TETexture and PS2IMM2DVertex in the renderer headers
// {
// 	TImmediate2DRenderer::SetMaterial(pTexture->mipmap, 768, 15);

// 	if (TImmediate2DRenderer::BeginRender(4, 2, false))
// 	{
// 		PS2IMM2DVertex::SetPosition(xPos, yPos, 10000000);
// 		PS2IMM2DVertex::SetColor(255, 255, 255, 255);
// 		PS2IMM2DVertex::SetUV(0.0f, 0.0f);
// 		PS2IMM2DVertex::NextVertex();

// 		PS2IMM2DVertex::SetPosition(xPos, yPos + height, 10000000);
// 		PS2IMM2DVertex::SetColor(255, 255, 255, 255);
// 		PS2IMM2DVertex::SetUV(0.0f, 1.0f);
// 		PS2IMM2DVertex::NextVertex();

// 		PS2IMM2DVertex::SetPosition(xPos + width, yPos, 10000000);
// 		PS2IMM2DVertex::SetColor(255, 255, 255, 255);
// 		PS2IMM2DVertex::SetUV(1.0f, 0.0f);
// 		PS2IMM2DVertex::NextVertex();

// 		PS2IMM2DVertex::SetPosition(xPos + width, yPos + height, 10000000);
// 		PS2IMM2DVertex::SetColor(255, 255, 255, 255);
// 		PS2IMM2DVertex::SetUV(1.0f, 1.0f);
// 		PS2IMM2DVertex::NextVertex();

// 		TImmediate2DRenderer::EndRender();
// 	}
// }


// void TPS2BootTRCCheck::RenderControllerWarning() // NONMATCHING: needs render and font interfaces in EGInterface.h and PS2 renderer headers
// {
// 	gI->pRender->Buffer_FrameBegin(false);


// 	DrawBackdropQuadrant(m_msgBackdrop[0], 0, 0, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[1], 256, 0, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[2], 512, 0, 128, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[6], 0, 256, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[4], 256, 256, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[5], 512, 256, 128, 256);

// 	if (gI->pRenderExt)
// 	{



// 		gI->pRenderExt->Font_SetFont(m_pFont);
// 		int xAdjust, yAdjust;

// 		for (int i = 0; i < m_text.m_nLines; i++)
// 		{
// 			xAdjust = IStandard->base.pIF->pRenderExt->Font_GetStringWidth(m_pFont, m_text.m_dLines[i], m_text.m_charScale) / 2.0f;
// 			yAdjust = 35 * i;


// 			gI->pRenderExt->Font_DrawString(322 - xAdjust, 132 + yAdjust, m_text.m_dLines[i], TColor(0, 0, 0, 255), m_textScale, m_textScale, -1, 0.0f);
// 			gI->pRenderExt->Font_DrawString(320 - xAdjust, 130 + yAdjust, m_text.m_dLines[i], TColor(255, 255, 255, 255), m_textScale, m_textScale, -1, 0.0f);
// 		}


// 	}

// 	TIMMRenderManager::m_numImmVertsCount = 0;
// 	gI->pRender->Buffer_FrameEnd(0, false);

// 	g_HardwareDevice.LoadingScnPresent(false);

// }



// void TPS2BootTRCCheck::RenderMemCardWarning() // NONMATCHING: needs render and font interfaces in EGInterface.h and PS2 renderer headers
// {
// 	gI->pRender->Buffer_FrameBegin(false);








// 	DrawBackdropQuadrant(m_msgBackdrop[0], 0, 0, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[1], 256, 0, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[2], 512, 0, 128, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[7], 0, 256, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[4], 256, 256, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[5], 512, 256, 128, 256);


// 	if (gI->pRenderExt)
// 	{



// 		gI->pRenderExt->Font_SetFont(m_pFont);
// 		int xAdjust, yAdjust;

// 		for (int i = 0; i < m_text.m_nLines; i++)
// 		{
// 			xAdjust = IStandard->base.pIF->pRenderExt->Font_GetStringWidth(m_pFont, m_text.m_dLines[i], m_text.m_charScale) / 2.0f;
// 			yAdjust = 35 * i;

// 			gI->pRenderExt->Font_DrawString(322 - xAdjust, 132 + yAdjust, m_text.m_dLines[i], TColor(0, 0, 0, 255), m_textScale, m_textScale, -1, 0.0f);
// 			gI->pRenderExt->Font_DrawString(320 - xAdjust, 130 + yAdjust, m_text.m_dLines[i], TColor(255, 255, 255, 255), m_textScale, m_textScale, -1, 0.0f);
// 		}


// 		unsigned char YesColor, NoColor;

// 		if (IsNoSelected)
// 		{
// 			YesColor = 128;
// 			NoColor = 255;
// 		}
// 		else
// 		{
// 			YesColor = 255;
// 			NoColor = 128;
// 		}
// 		unsigned int width = StdGetInterface()->base.pIF->pRenderExt->Font_GetStringWidth(m_pFont, GetBootText("IDS_SHELL_YES").UnicodeString(), 1.0f);



// 		gI->pRenderExt->Font_DrawString(102, 379, GetBootText("IDS_SHELL_YES").UnicodeString(), TColor(0, 0, 0, 255), m_promptScale, m_promptScale, -1, 0.0f);
// 		gI->pRenderExt->Font_DrawString(100, 377, GetBootText("IDS_SHELL_YES").UnicodeString(), TColor(YesColor, YesColor, YesColor, 255), m_promptScale, m_promptScale, -1, 0.0f);

// 		gI->pRenderExt->Font_DrawASCIIString(106 + width, 379, "/", TColor(0, 0, 0, 255), m_promptScale, m_promptScale, -1, 0.0f);
// 		gI->pRenderExt->Font_DrawASCIIString(104 + width, 377, "/", TColor(250, 250, 250, 255), m_promptScale, m_promptScale, -1, 0.0f);

// 		gI->pRenderExt->Font_DrawString(116 + width, 379, GetBootText("IDS_SHELL_NO").UnicodeString(), TColor(0, 0, 0, 255), m_promptScale, m_promptScale, -1, 0.0f);
// 		gI->pRenderExt->Font_DrawString(114 + width, 377, GetBootText("IDS_SHELL_NO").UnicodeString(), TColor(NoColor, NoColor, NoColor, 255), m_promptScale, m_promptScale, -1, 0.0f);


// 	}

// 	TIMMRenderManager::m_numImmVertsCount = 0;
// 	gI->pRender->Buffer_FrameEnd(0, false);

// 	g_HardwareDevice.LoadingScnPresent(false);
// }



// void TPS2BootTRCCheck::RenderAutosaveNotice() // NONMATCHING: needs render and font interfaces in EGInterface.h and PS2 renderer headers
// {
// 	gI->pRender->Buffer_FrameBegin(false);


// 	DrawBackdropQuadrant(m_msgBackdrop[0], 0, 0, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[1], 256, 0, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[2], 512, 0, 128, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[7], 0, 256, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[4], 256, 256, 256, 256);
// 	DrawBackdropQuadrant(m_msgBackdrop[5], 512, 256, 128, 256);

// 	if (gI->pRenderExt)
// 	{
// 		localization::TText msg = GetBootText("IDS_SHELL_AUTOSAVE_NOTICE");
// 		m_text.Set(msg.UnicodeString(), msg.Length(), 500.0f, m_charWidth, m_textScale);




// 		gI->pRenderExt->Font_SetFont(m_pFont);
// 		int xAdjust, yAdjust;

// 		for (int i = 0; i < m_text.m_nLines; i++)
// 		{
// 			xAdjust = IStandard->base.pIF->pRenderExt->Font_GetStringWidth(m_pFont, m_text.m_dLines[i], m_text.m_charScale) / 2.0f;
// 			yAdjust = 35 * i;

// 			gI->pRenderExt->Font_DrawString(322 - xAdjust, 132 + yAdjust, m_text.m_dLines[i], TColor(0, 0, 0, 255), m_textScale, m_textScale, -1, 0.0f);
// 			gI->pRenderExt->Font_DrawString(320 - xAdjust, 130 + yAdjust, m_text.m_dLines[i], TColor(255, 255, 255, 255), m_textScale, m_textScale, -1, 0.0f);
// 		}

// 		gI->pRenderExt->Font_DrawString(102, 379, GetBootText("IDS_OK").UnicodeString(), TColor(0, 0, 0, 255), m_promptScale, m_promptScale, -1, 0.0f);
// 		gI->pRenderExt->Font_DrawString(100, 377, GetBootText("IDS_OK").UnicodeString(), TColor(255, 255, 255, 255), m_promptScale, m_promptScale, -1, 0.0f);


// 	}

// 	TIMMRenderManager::m_numImmVertsCount = 0;
// 	gI->pRender->Buffer_FrameEnd(0, false);

// 	g_HardwareDevice.LoadingScnPresent(false);
// }
