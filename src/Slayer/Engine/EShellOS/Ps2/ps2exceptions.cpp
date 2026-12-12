// flags: -inline deferred
#include <kernel.h>
#include <libcdvd.h>
#include <libdev.h>
#include "TModulatorTable.h"
// The link places InitDebugExceptionHandler first and CONSOLE_ClearVRAM last.
#include "stdMemory.h"
bool PS2Read(int, void*, int, int&, sceCdRMode*);
enum { MAX_CANDIDATES = 10, SYMBOL_LENGTH = 50, CONSOLE_COLUMNS = 35 };
extern "C"
{
	void _start();
	void __data_start();
	void _corec_text_start();
	void _corec_text_end();
}
bool XMapOpen();
static int _consID;
static unsigned int stackTop;
static unsigned short nCandidate;
static unsigned int dCandidate[MAX_CANDIDATES];
static char dCandidateText[MAX_CANDIDATES][SYMBOL_LENGTH];
static char lastText[SYMBOL_LENGTH];
static char buildBuff[256];
static bool builtText;

static int xMap_file = -1;
static unsigned int xMap_size;
static unsigned int xMap_iBuff;
static unsigned int xMap_virtualFilePointer;
static char xMap_dBuff[2048];

void DebugExceptionHandler(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, u_long128*);

void BuildingDebugReportNotice();
#include <libdma.h>
#include <libgraph.h>
#include <libpkt.h>
#include <stdio.h>
#include <string.h>

#include "StdString.h"
static int currentY;
static int gReportHashMarks = 1;
static int gReportTicks;
// PrintLine
static inline void PrintLine(const char* text, int spacing)
{
	char line[256];
	if (*text)
	{
		strcpy(line, text);
		strcat(line, "\n");
		sceDevConsPrintf(_consID, line);
	}
	currentY += spacing;
}
// PrintWrapped -- Advance through the report in console-width chunks.
static inline void PrintWrapped(const char* text)
{
	unsigned int length = StrLen(text);
	while (length)
	{
		if (length > CONSOLE_COLUMNS)
			length = CONSOLE_COLUMNS;
		PrintLine(text, 1); // QUIRK: each call prints the remaining suffix.
		text += length;
		length = StrLen(text);
	}
	++currentY;
}













#include <sifdev.h>
void ShutDownLoadingScreenThread();
bool ShellGetMemory(int& allocated, int& available);
int ShellQueryBaseMemory();
int GetSP();

char* dbgFuncName;
int dbgFuncLine;

struct SimpleVideo
{
	unsigned long m_smode;
	unsigned long m_pmode;
	unsigned long m_display;
	unsigned long m_dispfb;
};

SimpleVideo simpleDisplay;

static char* exceptionNameText[14] =
{
	"0, Interrupt",
	"1, TLB modification exception",
	"2, TLB exception (load or instruction fetch)",
	"3, TLB exception (store)",
	"4, Address error exception (load or instruction fetch)",
	"5, Address error exception (store)",
	"6, Bus error exception (instruction fetch)",
	"7, Bus error exception (data reference: load or store)",
	"8, Syscall exception",
	"9, Breakpint exception",
	"10, Reserved instruction exception",
	"11, Coprocessor Unusable exception",
	"12, Arithmetic overflow exception",
	"13, Trap exception"
};





























// CONSOLE_ClearVRAM
void CONSOLE_ClearVRAM(unsigned char r, unsigned char g, unsigned char b, unsigned char a, short)
{
	sceGifPacket gif_pkt;






	sceGifPkInit(&gif_pkt, reinterpret_cast<u_long128*>(0x70000000));
	sceGifPkReset(&gif_pkt);

	// Nine address/data pairs, one register per loop.
	sceGifPkAddGsData(&gif_pkt, (1UL << 60) | 0x8000 | 9);
	sceGifPkAddGsData(&gif_pkt, SCE_GIF_PACKED_AD);


	sceGifPkAddGsData(&gif_pkt, 1);
	sceGifPkAddGsData(&gif_pkt, SCE_GS_PRMODECONT);


	sceGifPkAddGsData(&gif_pkt, 16UL << 16);
	sceGifPkAddGsData(&gif_pkt, SCE_GS_FRAME_1);


	sceGifPkAddGsData(&gif_pkt, 0);
	sceGifPkAddGsData(&gif_pkt, SCE_GS_XYOFFSET_1);


	sceGifPkAddGsData(&gif_pkt, (1024UL << 16) | (1024UL << 48));
	sceGifPkAddGsData(&gif_pkt, SCE_GS_SCISSOR_1);


	sceGifPkAddGsData(&gif_pkt, 0);
	sceGifPkAddGsData(&gif_pkt, SCE_GS_TEST_1);


	sceGifPkAddGsData(&gif_pkt, SCE_GS_PRIM_SPRITE);
	sceGifPkAddGsData(&gif_pkt, SCE_GS_PRIM);


	sceGifPkAddGsData(&gif_pkt, SCE_GS_SET_RGBAQ(r, g, b, a, 0x3f800000));
	sceGifPkAddGsData(&gif_pkt, SCE_GS_RGBAQ);


	sceGifPkAddGsData(&gif_pkt, 0);
	sceGifPkAddGsData(&gif_pkt, SCE_GS_XYZF2);


	sceGifPkAddGsData(&gif_pkt, (1024 << 4) | (1024 << 20));
	sceGifPkAddGsData(&gif_pkt, SCE_GS_XYZF2);


	sceGifPkTerminate(&gif_pkt);






	sceDmaSendN(sceDmaGetChan(SCE_DMA_GIF), reinterpret_cast<void*>(reinterpret_cast<unsigned int>(gif_pkt.pBase) | 0x80000000), sceGifPkSize(&gif_pkt));

	sceGsSyncPath(0, 0);
}






























struct ConsoleAlphaPacket
{
	unsigned long tag;
	unsigned long registers;
	sceGsAlphaEnv env;
	int count;
};
// InitDebugConsole
static inline void InitDebugConsole()
{
	ShutDownLoadingScreenThread();
	sceDmaReset(1);
	sceDevVif1Reset();
	sceGsResetPath();
	sceGsResetGraph(0, 0, 2, 0);
	FlushCache(0);
	while (!sceGsSyncV(0))
		;

	CONSOLE_ClearVRAM(0, 0, 255, 0, 0);
	*D_PMODE = simpleDisplay.m_pmode;
	*D_DISPFB1 = simpleDisplay.m_dispfb;
	*D_DISPLAY1 = simpleDisplay.m_display;

	sceDevConsInit();
	_consID = sceDevConsOpen(0, 0, 79, 40);
	sceDevConsAttribute(_consID, 7);
	sceDevVif0Reset();
	sceDevVu0Reset();

	ConsoleAlphaPacket* packet = reinterpret_cast<ConsoleAlphaPacket*>(0x70000000);
	packet->count = sceGsSetDefAlphaEnv(&packet->env, 0);
	packet->registers = SCE_GIF_PACKED_AD;
	packet->tag = (1UL << 60) | 0x8000 | 4;
	sceDmaChan* channel = sceDmaGetChan(SCE_DMA_GIF);
	channel->chcr.TTE = 0;
	sceDmaSendN(channel, reinterpret_cast<void*>(0xf0000000), 5);
}


























// BuildCrashLog
static inline void BuildCrashLog()
{
	// Needs TEInterface::context, tickCrashArea, tickCrashId and TGO::GetObject.
	// if (gI->context.m_pCrashData)
	//    sprintf(buildBuff, "[%d, %s, 0x%08X]", gI->context.m_crashArea, gI->context.m_pCrashData, gI->context.m_crashId);
	// if (gI->tickCrashId)
	//    sprintf(buildBuff + StrLen(buildBuff), "TCK[%d, %s, 0x%08X]", gI->tickCrashArea,
	//        TGO::GetObject(gI->tickCrashId) ? TGO::GetObject(gI->tickCrashId)->GetName() : "?", gI->tickCrashId);
	if (!buildBuff[0])
		StrCpy(buildBuff, "[no game crash info]");
}






























































































































































// ReadBuffer
static inline bool ReadBuffer()
{
	unsigned int size = xMap_size - xMap_virtualFilePointer;
	size = size < sizeof(xMap_dBuff) ? size : sizeof(xMap_dBuff);
	int bytesRead;
	PS2Read(xMap_file, xMap_dBuff, size, bytesRead, 0);
	if (bytesRead != size)
		return false;
	xMap_iBuff = 0;
	++xMap_file;
	return true;
}
















// XMapReadLine
void XMapReadLine(char* dLineBuff, unsigned int maxChars)
{
	unsigned int iLineBuff = 0;
	bool lineEnd = false;


	while (!lineEnd && iLineBuff < maxChars - 2 && xMap_virtualFilePointer < xMap_size)
	{
		if (xMap_dBuff[xMap_iBuff] == '\n')
		{

			lineEnd = true;
		}
		else if (xMap_dBuff[xMap_iBuff] != '\r')
		{

			dLineBuff[iLineBuff] = xMap_dBuff[xMap_iBuff];
			++iLineBuff;
		}
		++xMap_virtualFilePointer;
		++xMap_iBuff;

		if (xMap_iBuff >= sizeof(xMap_dBuff))
		{
			ReadBuffer();
		}
	}


	dLineBuff[iLineBuff] = 0;


}









// XMapOpen -- Build the symbol map path for the running executable.
bool XMapOpen()
{
	sceCdlFILE cdFileInfo;






	TString filename("cdrom0:\\XMAP.TXT;1");
	char* pos = StrChr(filename.pData, ':');
	if (!pos)
		return false;
	filename.Remove(0, pos - filename.pData + 1);

	if (!sceCdSearchFile(&cdFileInfo, filename.pData))
	{





		return false;
	}

	xMap_file = cdFileInfo.lsn;
	xMap_size = cdFileInfo.size;

	xMap_virtualFilePointer = 0;
	ReadBuffer();






























	return true;
}






// DrawDebugConsole
static inline void DrawDebugConsole()
{
	CONSOLE_ClearVRAM(0, 0, 255, 0, 0);
	sceDevConsDraw(_consID);
	sceDevConsClear(_consID);
	sceGsSyncV(0);
	sceGsSyncPath(0, 0);
}















































// BuildingDebugReportNotice
void BuildingDebugReportNotice() // NONMATCHING: needs the gI->pRenderExt guard in EGInterface.h
{
	char textBuff[32];
	sceDevConsLocate(_consID, 2, 2);


	// if (!gI->pRenderExt)
	// 	return;

	++gReportTicks;
	if (gReportTicks % 5000 == 0)
	{
		++gReportHashMarks;
		gReportHashMarks %= 4;




		gReportTicks = 0;
		sprintf(textBuff, "Building debug report");
		char* pLastChar = textBuff + strlen(textBuff);

		for (int i = 0; i < gReportHashMarks; ++i)
		{
			*pLastChar++ = '.';
			*pLastChar = 0;
		}

		currentY = 2;




		PrintLine(textBuff, 2);

		DrawDebugConsole();
	}

}



// GetAddress
unsigned int GetAddress(char* line)
{
	unsigned int val = 0;
	unsigned int digitMul = 1;
	if (StrLen(line) >= 10)
	{
		for (unsigned int iDigit = 9; iDigit >= 2; --iDigit)
		{
			if (line[iDigit] >= '0' && line[iDigit] <= '9')
			{
				val += digitMul * (line[iDigit] - '0');
			}
			else if (line[iDigit] >= 'A' && line[iDigit] <= 'F')
			{
				val += digitMul * (line[iDigit] - 'A' + 10);
			}
			else
			{
				return 0;
			}
			digitMul *= 16;
		}
	}
	return val;
}







// A return address follows the call and its delay slot.
static inline bool IsCall(unsigned int instruction)
{
	bool call = false;
	if ((instruction & 0xfc000000) == 0x0c000000) // jal
		call = true;
	else if ((instruction & 0xfc1f07ff) == 9) // jalr
		call = true;
	else if ((instruction & 0xfc1c0000) == 0x04100000) // branch and link
		call = true;
	return call;
}





// IsTextEntry
static inline bool IsTextEntry(const char* line)
{
	return StrLen(line) >= 25 && StrNCmp(line + 20, ".text", 5) == 0;
}










// BuildCallstackCandidates -- Collect aligned return addresses following calls in either code image.
void BuildCallstackCandidates(unsigned int stackBottom, unsigned int skip)
{

	unsigned int textStart = reinterpret_cast<unsigned int>(_start);
	unsigned int textEnd = reinterpret_cast<unsigned int>(__data_start);
	unsigned int corecTextStart = reinterpret_cast<unsigned int>(_corec_text_start);
	unsigned int corecTextEnd = reinterpret_cast<unsigned int>(_corec_text_end);









	sceDevConsLocate(_consID, 2, 2);



	while (stackBottom < stackTop && nCandidate < MAX_CANDIDATES)
	{
		unsigned int* pStackSearch = reinterpret_cast<unsigned int*>(stackBottom);
		if ((*pStackSearch >= textStart && *pStackSearch < textEnd) ||
			(*pStackSearch >= corecTextStart && *pStackSearch < corecTextEnd))
		{

			if ((*pStackSearch & 3) == 0)
			{

				if (IsCall(reinterpret_cast<unsigned int*>(*pStackSearch)[-2]))
				{
					if (skip)
					{

						--skip;
					}

					else
					{
						dCandidate[nCandidate] = *pStackSearch;
						++nCandidate;
					}
				}
			}
		}

		stackBottom += sizeof(unsigned int);
		BuildingDebugReportNotice();
	}
}


// BuildCallstackCandidateText -- Resolve the candidate addresses against the link map.
void BuildCallstackCandidateText()
{
	bool listStarted = false;
	unsigned int lastAddr = 0;


	for (unsigned short iCandidate = 0; iCandidate < nCandidate; ++iCandidate)
	{
		dCandidateText[iCandidate][0] = 0;
	}
	lastText[0] = 0;



	sceDevConsLocate(_consID, 2, 2);


	if (XMapOpen())
	{
		while (xMap_virtualFilePointer < xMap_size)
		{
			XMapReadLine(buildBuff, sizeof(buildBuff));

			if (!listStarted)
			{

				listStarted = StrLen(buildBuff) >= 7 && StrNCmp(buildBuff, "# .main", 7) == 0;
			}
			else if (IsTextEntry(buildBuff))
			{


				unsigned int addr = GetAddress(buildBuff);


				for (unsigned short iCandidate = 0; iCandidate < nCandidate; ++iCandidate)
				{
					if (dCandidate[iCandidate] >= lastAddr && dCandidate[iCandidate] < addr)
					{


						StrNCpy(dCandidateText[iCandidate], lastText, SYMBOL_LENGTH - 1);
						dCandidateText[iCandidate][SYMBOL_LENGTH - 1] = 0;
						builtText = true;
					}
				}


				StrNCpy(lastText, buildBuff + 28, SYMBOL_LENGTH - 1);
				lastText[SYMBOL_LENGTH - 1] = 0;
				lastAddr = addr;
			}

			BuildingDebugReportNotice();
		}
	}


}
// DrawCallStackCandidates
void DrawCallStackCandidates()
{
	PrintLine("Callstack:", 2);
	for (unsigned short iCandidate = 0; iCandidate < nCandidate; ++iCandidate)
	{
		if (builtText)
		{
			sprintf(buildBuff, "%s", dCandidateText[iCandidate]);
		}
		else
		{
			sprintf(buildBuff, "%08x", dCandidate[iCandidate]);
		}
		PrintWrapped(buildBuff);
	}
}
// DrawGeneralErrorText
void DrawGeneralErrorText() // NONMATCHING: needs TEInterface crash data in EGInterface.h and TGO::GetObject
{
	BuildCrashLog();
	PrintWrapped(buildBuff);
	DrawCallStackCandidates();


	if (dbgFuncName)
	{
		sprintf(buildBuff, "FUNC: %s (%d)", dbgFuncName, dbgFuncLine);

		PrintLine(buildBuff, 2);
	}
}





































































// DebugLogWindows
void DebugLogWindows(const char* msg, unsigned int num) // NONMATCHING: needs gI->pRenderExt in EGInterface.h
{
	InitDebugConsole();

	int allocated, available;
	char string[128];
	char temp[32];

	ShellGetMemory(allocated, available);








	sprintf(string, msg, num);

	DrawDebugConsole();


	sceDevConsLocate(_consID, 2, 2);

	for (;;)
	{
		// if (!gI->pRenderExt)
		// 	continue;

		currentY = 2;




		PrintWrapped(string);

		sprintf(temp, "base mem: %d", ShellQueryBaseMemory());
		PrintWrapped(temp);

		sprintf(temp, "shell avail mem: %d", available);
		PrintWrapped(temp);

		sprintf(temp, "alloc mem: %d", allocated);
		PrintWrapped(temp);

		DrawDebugConsole();
	}
}

// DebugAbortHandler
void DebugAbortHandler(const char* msg) // NONMATCHING: needs gI->pRenderExt in EGInterface.h
{
	InitDebugConsole();





	for (unsigned int i = 0; i < 2; ++i)
	{



		DrawDebugConsole();
	}


	BuildCallstackCandidates(GetSP(), 3);
	BuildCallstackCandidateText();


	sceDevConsLocate(_consID, 2, 2);

	for (;;)
	{
		// if (!gI->pRenderExt)
		// 	continue;

		currentY = 2;




		PrintWrapped(msg);
		DrawGeneralErrorText();

		DrawDebugConsole();
	}
}


// DebugExceptionHandler
void DebugExceptionHandler(unsigned int stat, unsigned int cause, unsigned int epc, unsigned int bva, unsigned int bpa, u_long128* gpr) // NONMATCHING: needs TEInterface crash context in EGInterface.h
{
	char* exceptionName = exceptionNameText[(cause >> 2) & 15];

	scePrintf("*** EE Exception [%s] ***\n", exceptionName);

	scePrintf("stat=0x%08x cause=0x%08x epc=0x%08x bva=0x%08x bpa=0x%08x\n", stat, cause, epc, bva, bpa);
	scePrintf("at  =0x%08x     v0-1=0x%08x,0x%08x \n", gpr[1], gpr[2], gpr[3]);
	scePrintf("a0-3=0x%08x,0x%08x,0x%08x,0x%08x\n", gpr[4], gpr[5], gpr[6], gpr[7]);
	scePrintf("t0-7=0x%08x,0x%08x,0x%08x,0x%08x,\n", gpr[8], gpr[9], gpr[10], gpr[11]);
	scePrintf("     0x%08x,0x%08x,0x%08x,0x%08x\n", gpr[12], gpr[13], gpr[14], gpr[15]);
	scePrintf("s0-7=0x%08x,0x%08x,0x%08x,0x%08x,\n", gpr[16], gpr[17], gpr[18], gpr[19]);
	scePrintf("     0x%08x,0x%08x,0x%08x,0x%08x\n", gpr[20], gpr[21], gpr[22], gpr[23]);
	scePrintf("t8-9=0x%08x,0x%08x     ", gpr[24], gpr[25]);
	scePrintf("k0-1=0x%08x,0x%08x\n", gpr[26], gpr[27]);
	scePrintf("gp=0x%08x sp=0x%08x fp=0x%08x ra=0x%08x\n", gpr[28], gpr[29], gpr[30], gpr[31]);




	if (xMap_file >= 0)
	{
		scePrintf("DebugExceptionHandler caused a crash.\n");
		for (;;)
			;
	}
	InitDebugConsole();







	dCandidate[nCandidate] = epc;
	++nCandidate;


	if (IsCall(reinterpret_cast<unsigned int*>(static_cast<unsigned int>(gpr[31]))[-2]))
	{
		dCandidate[nCandidate] = static_cast<unsigned int>(gpr[31]);
		++nCandidate;
	}

	BuildCallstackCandidates(static_cast<unsigned int>(gpr[29]), 0);


	scePrintf("----- Callstack -----\n");
	for (unsigned short iCandidate = 0; iCandidate < nCandidate; ++iCandidate)
	{
		sprintf(buildBuff, "%08x\n", dCandidate[iCandidate]);
		scePrintf("%s", buildBuff);
	}


	BuildCallstackCandidateText();



	BuildCrashLog();
	scePrintf("Crash Log: %s\n", buildBuff);
	scePrintf("----- Callstack -----\n");
	for (unsigned short iCandidate = 0; iCandidate < nCandidate; ++iCandidate)
	{
		if (builtText)
			sprintf(buildBuff, "%s\n", dCandidateText[iCandidate]);
		else
			sprintf(buildBuff, "%08x\n", dCandidate[iCandidate]);

		scePrintf("%s", buildBuff);
	}


	DrawDebugConsole();


	sceDevConsLocate(_consID, 2, 2);







	for (;;)
	{
		currentY = 2;





		sprintf(buildBuff, "*** EE Exception [%s] ***", exceptionName);
		PrintLine(buildBuff, 2);
		sprintf(buildBuff, "PC %08x  Bad Addr %08x ", epc, bva);
		PrintLine(buildBuff, 2);
























		DrawGeneralErrorText();

		DrawDebugConsole();

	}
}

// InitDebugExceptionHandler
void InitDebugExceptionHandler(unsigned int setStackTop)
{
	stackTop = setStackTop;



	for (unsigned char iException = 1; iException <= 13; ++iException)
	{
		if (iException != 8 && iException != 9)
		{

			SetDebugHandler(iException, DebugExceptionHandler);
		}

	}
}
