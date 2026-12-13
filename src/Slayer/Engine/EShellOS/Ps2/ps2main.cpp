// PS2 shell entry points. Stack arguments use -O0. AddParam is inlined for language options and called during parsing.
// flags: -O0 -inline auto,level=2
#include "ShellInclude.h"
#include "ps2main.h"
#include "ps2TTY_Text.h"
#include "ps2exceptions.h"
unsigned int g_staticSystemMemoryUsage;
TGameManager* gGameManager;
static TParameterList s_parameterList;
char* PS2BOOTPARAMS::diskPakFile = "PS2PAK";
char* PS2BOOTPARAMS::diskPakHashFile = "PS2PAK.HSH";
void* g_pPS2SessionBuffer;
unsigned int PS2BOOTPARAMS::iopSessionBufSize = 50 * 1024;
#include <sifdev.h>
#include "ps2reinit.h"
#include "ps2_iop.h"
#include "ps2Interrupt.h"
#include "PS2GlobalVSync.h"
#include "StdFileIOPS2.h"
#include "StdFileName.h"
#include <libmc.h>
#include <libscf.h>
#include <sifrpc.h>
#include <rad_iop.h>
#include "stdheap.h"
#include "StdFile.h"
#include "StdSimple.h"
#include <string.h>
void* g_pPS2VarsBuffer;
bool g_NewSoundSystemEnabled;
char PS2BOOTPARAMS::productID[13];
bool PS2BOOTPARAMS::TRCBootChecks = true;
unsigned int PS2BOOTPARAMS::memCardSaveSize = 112;

static void* largestPtr;
static void* largestPtrTop;
static void* largePtrEnd;

struct LocalisationStuff
{
	int m_ID;
	char* m_name;
	static int s_numLanguages;
};

int LocalisationStuff::s_numLanguages;
static LocalisationStuff s_pLangData[9];
// GetLanguageName
static inline char* GetLanguageName(int languageId)
{
	int count = LocalisationStuff::s_numLanguages;
	LocalisationStuff* data = s_pLangData;
	while (count--)
	{
		if (data->m_ID == languageId)
			return data->m_name;
		++data;
	}
	return 0;
}
// InitHeaps -- Split usable memory between the main and reserve heaps.
static inline void InitHeaps()
{
	Reinit::GetUsableMemory(largestPtr, largestPtrTop);
	largePtrEnd = largestPtrTop;
	largestPtrTop = reinterpret_cast<void*>(0x01fec000);
	if (largePtrEnd < largestPtrTop)
		largestPtrTop = largePtrEnd;

	g_Heap.Init((unsigned int)largestPtr, (unsigned int)largestPtrTop, 32768, 0);
	unsigned int reserveBase = ((unsigned int)largestPtrTop & ~15U) + 16;
	g_ReserveHeap.Init(reserveBase, (unsigned int)largePtrEnd, 0, 0);
	g_staticSystemMemoryUsage = reinterpret_cast<unsigned int>(largestPtr);
}
// InitPersistentBuffers -- Allocate the session and variable buffers on the IOP.
static inline bool InitPersistentBuffers()
{
	if (!g_pPS2SessionBuffer)
	{
		unsigned int size = PS2BOOTPARAMS::iopSessionBufSize;
		g_pPS2SessionBuffer = IopMemory_Alloc(size);
		if (!g_pPS2SessionBuffer)
		{
			TTY_DebugText("Cannot allocate %d bytes of IOP memory for TSession\n", size);
			return false;
		}
	}
	if (!g_pPS2VarsBuffer)
	{
		unsigned int size = 16 * 1024;
		g_pPS2VarsBuffer = IopMemory_Alloc(size);
		if (!g_pPS2VarsBuffer)
		{
			TTY_DebugText("Cannot allocate %d bytes of IOP memory for variables buffer\n", size);
			return false;
		}
	}
	return true;
}
// AddLanguageParameters
static inline void AddLanguageParameters(char* langName)
{
	char param[64];
	strcpy(param, "language:");
	strcat(param, langName);
	s_parameterList.AddParam(param);

	strcpy(param, "languageText:");
	strcat(param, langName);
	s_parameterList.AddParam(param);

	strcpy(param, "languageAudio:");
	strcat(param, langName);
	s_parameterList.AddParam(param);
}







// TSPRMem belongs to Standard/ps2/ps2_sprmanager.h.
// static inline void ResetScratchpad(TSPRMem* mem)
// {
// 	mem->m_id = 0;
// 	mem->m_errorCheck = 0x4449525053325350UL;
// 	mem->m_pad[0] = 0;
// 	mem->m_pad[1] = 0;
// 	mem->m_pad[2] = 0;
// }

// static inline void InitTemporaryScratchpad()
// {
// 	if (!g_pSPRTmpMem)
// 		g_pSPRTmpMem = reinterpret_cast<TSPRMem*>(new unsigned char[8192]);
// 	g_pSPRMem = g_pSPRTmpMem;
// 	ResetScratchpad(g_pSPRMem);
// }

// static inline void InitScratchpad()
// {
// 	g_pSPRMem = reinterpret_cast<TSPRMem*>(0x70000000);
// 	ResetScratchpad(g_pSPRMem);
// }


void ShellLog(const char*);
void ShellWarning(TWarningCategory, const char*);






























































































































































































































































































































































// main
int main(int argc, char** argv) // NONMATCHING: needs StdAssert.h, EGInterface.h, input.h and ps2_sprmanager.h
{

	Reinit::ZeroMainApplicationData(argc, argv);



	for (int i = 1; i < argc; ++i)
	{
		if (!strcasecmp(argv[i], "sound:2"))
		{
			g_NewSoundSystemEnabled = true;
			break;
		}
	}






















	mwInit();




	IOP_Setup();









	int languageId = sceScfGetLanguage();














































	if (languageId != 1 && languageId != 2 && languageId != 3)
	{


		languageId = 1;
	}







	strcpy(PS2BOOTPARAMS::productID, "BASLUS-21443");

	char* langName = GetLanguageName(languageId);


















	if (!IOPLoadModules())
		return 0;



	static void* pBinkIOP = sceSifAllocIopHeap(RAD_IOPMemoryAmount(1));











	const char** pArray = const_cast<const char**>(argv);
	GameSpecificOverlayInit(argc, pArray);
	GameSpecificOverlaySelect(argc, pArray);
	GameSpecificInitializeOverlayData(argc, pArray, 1);




	InitDebugExceptionHandler(GetSP());













	InitHeaps();


	void* pointer;
	unsigned int code_size;


	Reinit::GetUnloadedOverlayMemory(pointer, code_size);


	FixMem();









	IopMemory_Init();

	Debug_InitBase(true);

	s_parameterList.Set(argc, argv);









































	AddLanguageParameters(langName);





	PS2VSyncMgr::Init();

	if (!InitPersistentBuffers())
	{
		IStandard->base.pAbort(*TString(static_cast<const char*>("Unable to initialize persistent IOP buffer")));
	}

	bool bExit = false;
	bool firstTimeLoad = true;

	sceMcInit();

	while (!bExit)
	{
		StdMoviePlayer::SetIOP(pBinkIOP);

		// InitTemporaryScratchpad();


		TThreadManager::InitMainThread();



















		if (!InitMultiStream())
		{
			IStandard->base.pAbort(*TString(static_cast<const char*>("Unable to initialize MultiStream IOP system")));
		}


		if (StdFileIO::Init(0) != StdFileIO::FILEIO_SUCCESS)
		{
			IStandard->base.pAbort(*TString(static_cast<const char*>("Couldn't start async file I/O services")));
		}






		TFileReadStream::SetMultiStreamFileIOSystem(false);



		ShutdownIDStringsDebugTable();



		InitDiskPakSystem();


		const char** pArray = const_cast<const char**>(s_parameterList.dParam);
		gGameManager = CreateGameManager(s_parameterList.nParam, pArray, 0);
		if (!gGameManager)
		{
			// QUIRK: Load still follows the failed creation path.

			bExit = true;
		}




		if (!gGameManager->Load(true, firstTimeLoad))
		{

			bExit = true;
		}

		firstTimeLoad = false;










		TFileReadStream::SetMultiStreamFileIOSystem(true);


		bool run = true;


		// InitScratchpad();

		while (run)
		{







			run = gGameManager->Frame();
























































		}



		// INPUT_DEVICE device;
		// unsigned char devID;
		// TCommandManager::GetSingleton()->GetStreamDeviceInfo(0, &device, &devID);

		// if (g_pGInterface->pInput)
		// {
		//     g_pGInterface->pInput->SetMotorSpeed(device, devID, 0.0f, 0.0f);
		// }








		gGameManager->Unload(true);







		delete gGameManager;

		StdMoviePlayer::ShutDownIOP();




		scePrintf("ReInitializing Overlays...\n");
		pArray = const_cast<const char**>(s_parameterList.dParam);
		GameSpecificOverlaySelect(s_parameterList.nParam, pArray);
		GameSpecificInitializeOverlayData(s_parameterList.nParam, pArray, 0);

		InitHeaps();
		Debug_InitBase(false);


		void* pointer;
		unsigned int code_size;

		Reinit::GetUnloadedOverlayMemory(pointer, code_size);





		InitDebugExceptionHandler(GetSP());


		PS2VSyncMgr::RemoveAllCallbacks();
		PS2VSyncMgr::Init();


	}

	sceMcEnd();




	mwExit();




	if (argc == 0x3e3e3e) // QUIRK: retail has this argument-count test before HackCharacters.
		HackCharacters(false);
	return 0;
}

// ShellSetLaunchParameterList
void ShellSetLaunchParameterList(const TString& params) // NONMATCHING: needs the TEInterface crash context methods in EGInterface.h
{
	s_parameterList.Set(params);
}

// ShellQueryBaseMemory
int ShellQueryBaseMemory()
{
	return g_staticSystemMemoryUsage;
}







// ShellPasteToClipboard
bool ShellPasteToClipboard(const TString&)
{
	return false;
}














// ShellAddPanicCondition
void ShellAddPanicCondition(const TString&)
{

}


// ShellDisplayQueuedWarnings
void ShellDisplayQueuedWarnings() {}


// ShellSetFloatingPointState
void ShellSetFloatingPointState() {}




// ShellSetTitle
void ShellSetTitle(const TString&)
{



}
// ShellSetLogName
void ShellSetLogName(const TString&, bool, bool)
{
}
// ShellGetWindowRectangle
void ShellGetWindowRectangle(TRectangle&)
{
}


// ShellGetMemory -- Include static storage in the allocation total.
bool ShellGetMemory(int& allocated, int& available)
{
	allocated = g_staticSystemMemoryUsage + Heap_GetAllocated();
	available = Heap_GetAvailable();

	return true;
}
// GlobalMemory
void GlobalMemory(int* allocated, int* remaining)
{
	ShellGetMemory(*allocated, *remaining);
}
// ShellGetWindowHandle
void* ShellGetWindowHandle()
{
	return 0;
}
// ShellGetInstanceHandle
void* ShellGetInstanceHandle()
{
	return 0;
}

// void ShellLog(const char*) // NONMATCHING: needs TEInterface::pStaticParams in EGInterface.h
// {

// 	if (IStandard->base.pIF && IStandard->base.pIF->pStaticParams && IStandard->base.pIF->pStaticParams->noLog)
// 		return;



// }





// void ShellWarning(TWarningCategory category, const char* lpszBuf) // NONMATCHING: needs TEInterface::pStaticParams in EGInterface.h and WARNING_CATEGORY_NAMES in StdAssert.h
// {
// 	if (!IStandard->base.pIF || !IStandard->base.pIF->pStaticParams || !IStandard->base.pIF->pStaticParams->noLog)
// 	{

// 		TString str("<WARNING: %s> %s", WARNING_CATEGORY_NAMES[category], lpszBuf);


// 	}

// }








// ShellAbort
bool ShellAbort(const char* lpszBuf) // NONMATCHING: needs TCommandManager::GetStreamDeviceInfo and the input member of g_pGInterface
{
	IStandard->base.m_pMemoryPool = 0;











	scePrintf("ABORT %s\n", lpszBuf);



	// INPUT_DEVICE device;
	// unsigned char devID;
	// TCommandManager::GetSingleton()->GetStreamDeviceInfo(0, &device, &devID);
	// g_pGInterface->pInput->SetMotorSpeed(device, devID, 0.0f, 0.0f);


	DebugAbortHandler(lpszBuf);




	return false;
}















// ShellChangedResolution -- Reactivate the game after a display mode change.
void ShellChangedResolution()
{
	gGameManager->Activate(true);
}
// ShellSetWindowSize
void ShellSetWindowSize(int, int)
{
}


// ShellRestoreFocus
void ShellRestoreFocus() {}


// ShellQuit
void ShellQuit() {}





// ShellGetAttractModeMoviePath
char* ShellGetAttractModeMoviePath()
{
	return "cdrom0:\\ENGINE\\MOVIES\\INTRO.PSS;1";



}







// Debug_InitBase
void Debug_InitBase(bool) // NONMATCHING: needs the inline TIF_BaseGlobal constructor in StdSimple.h
{
	TIF_BaseGlobal bg;


	bg.pLog = ShellLog;
	bg.pWarning = ShellWarning;
	bg.pAbort = ShellAbort;








	StdInterfaceAssign(bg);
	StdInterfaceLock(true);
}
