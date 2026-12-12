#ifndef PS2MAIN_H
#define PS2MAIN_H

extern void* g_pPS2SessionBuffer;
extern void* g_pPS2VarsBuffer;
extern bool g_NewSoundSystemEnabled;

extern "C"
{
	void mwInit();
	void mwExit();
	int strcasecmp(const char*, const char*);
	char* strcat(char*, const char*);
	int scePrintf(const char*, ...);
}

namespace StdMoviePlayer
{
	void SetIOP(void* pData);
	void ShutDownIOP();
}

class TGameManager;
TGameManager* CreateGameManager(int argc, const char** argv, const char* pForcedRoot);
void Debug_InitBase(bool);
void FixMem();
void InitDiskPakSystem();
void ShutdownIDStringsDebugTable();
bool InitMultiStream();
void HackCharacters(bool pass);

namespace PS2BOOTPARAMS
{
	extern char productID[13];
	extern bool TRCBootChecks;
	extern unsigned int memCardSaveSize;
	extern unsigned int iopSessionBufSize;
	extern char* diskPakFile;
	extern char* diskPakHashFile;
}

// StdHeap.cpp
unsigned int Heap_GetAllocated();
unsigned int Heap_GetAvailable();

#endif
